// Creates functions at addresses listed in a file (one hex address per line,
// '#' comments): code that is only reached through tables DataRefFuncs can't
// trust, such as the C runtime's floating-point dispatch tables and SEH
// filter/handler blocks.
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import java.io.*;
import java.nio.file.*;

public class ExtraFuncs extends GhidraScript {
    @Override
    public void run() throws Exception {
        int made = 0;
        for (String line : Files.readAllLines(Paths.get(getScriptArgs()[0]))) {
            line = line.replaceAll("#.*", "").trim();
            if (line.isEmpty()) continue;
            Address a = toAddr(Long.parseLong(line, 16));
            // never inside existing code: that would break the instruction it lands in
            var at = currentProgram.getListing().getCodeUnitContaining(a);
            if (at instanceof ghidra.program.model.listing.Instruction && !at.getMinAddress().equals(a)) {
                println("EXTRAFUNCS skipped " + a + ": inside the instruction at " + at.getMinAddress());
                continue;
            }
            if (getInstructionAt(a) == null) {
                // data Ghidra defined over the first bytes (bytes that look like an address) blocks the
                // disassembly: clear data units overlapping them, never instructions (an instruction there
                // belongs to the next function)
                var listing = currentProgram.getListing();
                for (Address x = a; x.compareTo(a.add(15)) <= 0; x = x.next()) {
                    var cu = listing.getCodeUnitContaining(x);
                    if (cu instanceof ghidra.program.model.listing.Instruction) break;
                    if (cu instanceof ghidra.program.model.listing.Data && ((ghidra.program.model.listing.Data) cu).isDefined())
                        listing.clearCodeUnits(cu.getMinAddress(), cu.getMaxAddress(), false);
                }
                new DisassembleCommand(a, null, true).applyTo(currentProgram, monitor);
                if (getInstructionAt(a) == null) println("EXTRAFUNCS could not disassemble " + a);
            }
            if (getFunctionAt(a) == null && createFunction(a, null) != null) made++;
        }
        println("EXTRAFUNCS DONE created=" + made);
    }
}
