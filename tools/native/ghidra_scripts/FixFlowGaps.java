// Fills gaps in function bodies before the P-code export (ExportPcode.java).
// Ghidra sometimes ends a function early: an instruction falls through, or a
// branch jumps, to code it never disassembled or never added to any function
// (found 2026-10-22: 00434d70 stopped at 00434e40, 00428ba0 at 00428f53, and
// 004618c0 branched to an undisassembled 00461efe). The recompiler then has no
// code for that address and the game crashes the first time it gets there.
// This disassembles each such target, grows the function to include it, and
// repeats until nothing changes. Fall-through follows Ghidra's own flow
// (getFallThrough), so calls to functions that never return add nothing.
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.util.*;

public class FixFlowGaps extends GhidraScript {
    @Override
    public void run() throws Exception {
        Listing listing = currentProgram.getListing();
        FunctionManager fm = currentProgram.getFunctionManager();
        ghidra.program.model.mem.MemoryBlock tb = currentProgram.getMemory().getBlock(".text");
        AddressSetView text = new AddressSet(tb.getStart(), tb.getEnd());
        int fixed = 0;
        // switch cases from tools/switch_tables.py ("jump case" per line), when given
        Map<Address, List<Address>> cases = new HashMap<>();
        String[] args = getScriptArgs();
        if (args.length > 0 && new java.io.File(args[0]).exists())
            for (String line : java.nio.file.Files.readAllLines(java.nio.file.Paths.get(args[0]))) {
                String[] w = line.trim().split("\\s+");
                if (w.length != 2) continue;
                cases.computeIfAbsent(toAddr(Long.parseLong(w[0], 16)), k -> new ArrayList<>()).add(toAddr(Long.parseLong(w[1], 16)));
            }
        // tell Ghidra about the tables the way its own switch analysis does: a computed-jump
        // reference from the jump to each case, so a function's body grows to include them
        int refs = 0;
        for (Map.Entry<Address, List<Address>> e : cases.entrySet()) {
            Instruction j = listing.getInstructionAt(e.getKey());
            if (j == null) continue;
            for (Address t : e.getValue()) {
                j.addMnemonicReference(t, ghidra.program.model.symbol.RefType.COMPUTED_JUMP, ghidra.program.model.symbol.SourceType.ANALYSIS);
                refs++;
            }
        }
        println("FIXFLOWGAPS switch case references " + refs);
        for (int round = 0; round < 10; round++) {
            Map<Function, Set<Address>> gaps = new LinkedHashMap<>();
            for (Function f : fm.getFunctions(true)) {
                if (f.isExternal() || f.isThunk()) continue;
                InstructionIterator it = listing.getInstructions(f.getBody(), true);
                while (it.hasNext()) {
                    Instruction ins = it.next();
                    List<Address> targets = new ArrayList<>();
                    if (ins.getFallThrough() != null) targets.add(ins.getFallThrough());
                    if (ins.getFlowType().isJump() && !ins.getFlowType().isComputed())
                        for (Address a : ins.getFlows()) targets.add(a);
                    if (cases.containsKey(ins.getAddress())) targets.addAll(cases.get(ins.getAddress()));
                    for (Address a : targets) {
                        if (!text.contains(a)) continue;
                        // inside a function's range is enough only when there is an instruction there
                        boolean decoded = listing.getInstructionAt(a) != null;
                        if (decoded && (fm.getFunctionContaining(a) != null || fm.getFunctionAt(a) != null)) continue;
                        gaps.computeIfAbsent(f, k -> new TreeSet<>()).add(a);
                    }
                }
            }
            if (gaps.isEmpty()) break;
            for (Map.Entry<Function, Set<Address>> e : gaps.entrySet()) {
                Function f = e.getKey();
                for (Address a : e.getValue()) {
                    if (listing.getInstructionAt(a) == null) {
                        // Stray decodes that no function owns, made from the middle of
                        // the real instructions, block the disassembly: clear stray
                        // instructions just after the gap, and data only where it
                        // overlaps the instruction that starts at the gap (data
                        // further on, like a switch's jump table, stays).
                        int len = 1;
                        ghidra.app.util.PseudoDisassembler pd = new ghidra.app.util.PseudoDisassembler(currentProgram);
                        ghidra.app.util.PseudoInstruction pi = pd.disassemble(a);
                        if (pi != null) len = pi.getLength();
                        for (Address x = a; x.compareTo(a.add(32)) < 0; x = x.next()) {
                            CodeUnit cu = listing.getCodeUnitContaining(x);
                            if (cu == null || (cu instanceof Instruction && fm.getFunctionContaining(cu.getAddress()) != null)) continue;
                            boolean overlaps = cu.getAddress().compareTo(a.add(len)) < 0;
                            if (cu instanceof Data && (!((Data) cu).isDefined() || !overlaps)) continue;
                            println("  clearing stray " + cu.getAddress() + " " + cu);
                            listing.clearCodeUnits(cu.getAddress(), cu.getMaxAddress(), false);
                        }
                        DisassembleCommand d = new DisassembleCommand(a, null, true);
                        boolean ok = d.applyTo(currentProgram, monitor);
                        if (listing.getInstructionAt(a) == null) println("  disassembly failed at " + a + ": " + d.getStatusMsg());
                    }
                    println("GAP " + f.getEntryPoint() + " -> " + a + (listing.getInstructionAt(a) == null ? " (still no instruction)" : ""));
                    fixed++;
                }
                CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor);
            }
        }
        // targets that are decoded but that no function's body takes in (a case landing in
        // code Ghidra assigns elsewhere): give each a function of its own so it is exported;
        // the translation treats a jump to another function's start as a tail jump
        int orphans = 0;
        for (Function f : fm.getFunctions(true)) {
            if (f.isExternal() || f.isThunk()) continue;
            InstructionIterator it = listing.getInstructions(f.getBody(), true);
            while (it.hasNext()) {
                Instruction ins = it.next();
                List<Address> targets = new ArrayList<>();
                if (ins.getFallThrough() != null) targets.add(ins.getFallThrough());
                if (ins.getFlowType().isJump() && !ins.getFlowType().isComputed())
                    for (Address a : ins.getFlows()) targets.add(a);
                if (cases.containsKey(ins.getAddress())) targets.addAll(cases.get(ins.getAddress()));
                for (Address a : targets) {
                    if (!text.contains(a) || listing.getInstructionAt(a) == null) continue;
                    if (fm.getFunctionContaining(a) != null || fm.getFunctionAt(a) != null) continue;
                    if (createFunction(a, null) != null) { orphans++; println("ORPHAN " + f.getEntryPoint() + " -> " + a); }
                }
            }
        }
        println("FIXFLOWGAPS DONE gaps=" + fixed + " orphans=" + orphans);
    }
}
