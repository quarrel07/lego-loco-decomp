// Creates functions at code addresses that are only referenced from data
// (C++ vtables, callback tables, window procedures stored in structs).
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;

public class DataRefFuncs extends GhidraScript {
    // A value that merely looks like a code address is only trusted as a function
    // start if it is where the compiler puts functions: 16-byte aligned, or right
    // after padding (int3/nop) or a return. Otherwise decoding from the middle of
    // a real instruction would corrupt the surrounding code.
    boolean plausibleStart(Address t) throws Exception {
        if ((t.getOffset() & 0xf) == 0) return true;
        int prev = currentProgram.getMemory().getByte(t.subtract(1)) & 0xff;
        return prev == 0xcc || prev == 0x90 || prev == 0xc3 || prev == 0xc2;
    }

    @Override
    public void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        Listing listing = currentProgram.getListing();
        MemoryBlock text = mem.getBlock(".text");  // whole .text, MSVC runtime included
        long lo = text.getStart().getOffset(), hi = text.getEnd().getOffset() + 1;
        int made = 0;
        for (MemoryBlock b : mem.getBlocks()) {
            String n = b.getName();
            if (!n.equals(".rdata") && !n.equals(".data")) continue;
            Address a = b.getStart();
            while (a.compareTo(b.getEnd().subtract(3)) <= 0) {
                long v = mem.getInt(a) & 0xffffffffL;
                if (v >= lo && v < hi) {
                    Address t = toAddr(v);
                    Function f = getFunctionAt(t);
                    Function c = getFunctionContaining(t);
                    // only addresses that start a block of code: not inside an existing function's body
                    if (f == null && c == null && plausibleStart(t)) {
                        if (listing.getInstructionAt(t) == null) {
                            new DisassembleCommand(t, null, true).applyTo(currentProgram, monitor);
                        }
                        if (listing.getInstructionAt(t) != null && new CreateFunctionCmd(t).applyTo(currentProgram, monitor)) made++;
                    }
                }
                a = a.add(4);
            }
        }
        // code addresses used as instruction operands (callbacks pushed or stored)
        boolean again = true;
        while (again) {
            again = false;
            InstructionIterator it = listing.getInstructions(toAddr(lo), true);
            java.util.List<Address> todo = new java.util.ArrayList<>();
            while (it.hasNext()) {
                Instruction ins = it.next();
                if (ins.getAddress().getOffset() >= hi) break;
                if (ins.getFlowType().isCall() && !ins.getFlowType().isComputed()) {
                    // direct call targets of newly created functions were never analyzed
                    for (Address t : ins.getFlows()) {
                        long v = t.getOffset();
                        if (v >= lo && v < hi && getFunctionAt(t) == null) todo.add(t);
                    }
                    continue;
                }
                if (ins.getFlowType().isCall() || ins.getFlowType().isJump()) continue;
                for (int i = 0; i < ins.getNumOperands(); i++) {
                    ghidra.program.model.scalar.Scalar sc = ins.getScalar(i);
                    if (sc == null) continue;
                    long v = sc.getUnsignedValue();
                    if (v < lo || v >= hi) continue;
                    Address t = toAddr(v);
                    if (getFunctionAt(t) == null && getFunctionContaining(t) == null && plausibleStart(t)) todo.add(t);
                }
            }
            for (Address t : todo) {
                if (getFunctionAt(t) != null) continue;
                if (listing.getInstructionAt(t) == null) new DisassembleCommand(t, null, true).applyTo(currentProgram, monitor);
                if (listing.getInstructionAt(t) != null && new CreateFunctionCmd(t).applyTo(currentProgram, monitor)) { made++; again = true; }
            }
        }
        analyzeChanges(currentProgram);  // let Ghidra analyze the new functions (switch tables etc.)
        println("DATAREF DONE created=" + made);
    }
}
