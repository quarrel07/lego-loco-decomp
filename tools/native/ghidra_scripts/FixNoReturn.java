// Ghidra's non-returning-function analysis can mark ordinary functions as never returning (in
// one program it marked operator delete), and then never decodes the code after calls to them.
// Clears the mark on every function except those that really never return, decodes each call's
// fall-through, and re-computes the bodies of the functions that grew.
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class FixNoReturn extends GhidraScript {
    static final Set<String> NORETURN = new HashSet<>(Arrays.asList(
        "exit", "_exit", "abort", "_amsg_exit", "__amsg_exit", "ExitProcess", "_CxxThrowException", "__CxxThrowException@8",
        "RaiseException", "longjmp", "_longjmp", "__report_gsfailure", "___report_gsfailure", "_invoke_watson", "__invoke_watson",
        "terminate", "_purecall", "purecall", "FatalAppExitA", "ExitThread", "_endthread", "_endthreadex", "__security_error_handler",
        "_CxxThrowException@8", "__crtExitProcess", "_unexpected", "unexpected", "__NMSG_WRITE", "_inconsistency"));

    @Override
    public void run() throws Exception {
        Listing listing = currentProgram.getListing();
        List<Function> cleared = new ArrayList<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (!f.hasNoReturn()) continue;
            String n = f.getName();
            Function t = f.isThunk() ? f.getThunkedFunction(true) : null;
            if (NORETURN.contains(n) || (t != null && NORETURN.contains(t.getName()))) continue;
            f.setNoReturn(false);
            cleared.add(f);
        }
        for (Function f : currentProgram.getFunctionManager().getExternalFunctions()) {
            if (f.hasNoReturn() && !NORETURN.contains(f.getName())) { f.setNoReturn(false); cleared.add(f); }
        }
        Set<Function> grown = new HashSet<>();
        int calls = 0;
        for (Function f : cleared) {
            for (Reference r : getReferencesTo(f.getEntryPoint())) {
                if (!r.getReferenceType().isCall()) continue;
                Instruction ins = listing.getInstructionAt(r.getFromAddress());
                if (ins == null) continue;
                ins.clearFallThroughOverride();
                // Ghidra also marks such calls "call, then return", which keeps what follows out of the function
                if (ins.getFlowOverride() == ghidra.program.model.listing.FlowOverride.CALL_RETURN)
                    ins.setFlowOverride(ghidra.program.model.listing.FlowOverride.NONE);
                Address next = ins.getMaxAddress().next();
                if (next == null) continue;
                if (listing.getInstructionAt(next) == null) {
                    var cu = listing.getCodeUnitContaining(next);
                    if (cu instanceof Data && ((Data) cu).isDefined()) listing.clearCodeUnits(cu.getMinAddress(), cu.getMaxAddress(), false);
                    new DisassembleCommand(next, null, true).applyTo(currentProgram, monitor);
                    calls++;
                }
                Function owner = getFunctionContaining(ins.getAddress());
                if (owner != null) grown.add(owner);
            }
        }
        for (Function g : grown) CreateFunctionCmd.fixupFunctionBody(currentProgram, g, monitor);
        println("FIXNORETURN DONE cleared=" + cleared.size() + " decoded=" + calls + " regrown=" + grown.size());
    }
}
