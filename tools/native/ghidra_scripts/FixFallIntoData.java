// Code that runs straight on into bytes Ghidra marked as data (or decoded starting at the wrong byte, as
// in one program at 0x60605f, where a stray reference made it decode from 0x606060): clears what is
// there and decodes from the address execution really reaches, then re-computes the owning functions.
// Repeats until nothing changes (at most 5 passes).
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.util.*;

public class FixFallIntoData extends GhidraScript {
    boolean isCalled(Function f) {
        for (var r : getReferencesTo(f.getEntryPoint())) if (r.getReferenceType().isCall()) return true;
        return false;
    }

    @Override
    public void run() throws Exception {
        Listing listing = currentProgram.getListing();
        // the VC++ runtime DLLs have hand-written code where this rule doesn't hold (and they needed no fix)
        if (currentProgram.getName().toLowerCase().endsWith(".dll")) { println("FIXFALLINTODATA DONE skipped (DLL)"); return; }
        int total = 0;
        for (int pass = 0; pass < 5; pass++) {
            List<Address> bad = new ArrayList<>();
            List<Function> owners = new ArrayList<>();
            for (Instruction ins : listing.getInstructions(true)) {
                Address ft = ins.getFallThrough();
                if (ft == null || listing.getInstructionAt(ft) != null) continue;
                // after a call the bytes may really be data (padding after a call that never returns);
                // any other instruction running into data is a decoding error
                if (ins.getFlowType().isCall()) continue;
                if (getMemoryBlock(ft) == null || !getMemoryBlock(ft).isExecute()) continue;
                // int3/nop padding between functions: the instruction before it doesn't really fall through
                byte b0 = getByte(ft);
                if (b0 == (byte) 0xCC || b0 == (byte) 0x90) continue;
                bad.add(ft);
                Function f = getFunctionContaining(ins.getAddress());
                if (f != null) owners.add(f);
            }
            if (bad.isEmpty()) break;
            for (Address a : bad) {
                if (listing.getInstructionAt(a) != null) continue;
                // clear up to 16 bytes, but never into the next function (its first instruction is real)
                Address end = a.add(15);
                // (a function start counts only when code calls it: 0x606060 was made from a stray data value)
                Function next = getFunctionAfter(a);
                while (next != null && next.getEntryPoint().compareTo(end) <= 0 && !isCalled(next)) next = getFunctionAfter(next.getEntryPoint());
                if (next != null && next.getEntryPoint().compareTo(end) <= 0) end = next.getEntryPoint().previous();
                if (getFunctionAt(a) != null || end.compareTo(a) < 0) continue;
                listing.clearCodeUnits(a, end, false);
                new DisassembleCommand(a, null, true).applyTo(currentProgram, monitor);
            }
            for (Function f : owners) CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor);
            total += bad.size();
            println("FIXFALLINTODATA pass " + pass + ": " + bad.size());
        }
        // a function Ghidra started at a wrongly decoded address (0x606060 here) now begins inside an instruction
        int removed = 0;
        if (total > 0) {
            List<Function> stale = new ArrayList<>();
            for (Function f : currentProgram.getFunctionManager().getFunctions(true))
                if (!f.isExternal() && listing.getInstructionAt(f.getEntryPoint()) == null) stale.add(f);
            for (Function f : stale) { currentProgram.getFunctionManager().removeFunction(f.getEntryPoint()); removed++; }
        }
        println("FIXFALLINTODATA DONE fixed=" + total + " stale functions removed=" + removed);
    }
}
