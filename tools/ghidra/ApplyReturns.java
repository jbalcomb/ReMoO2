// Return types inferred for functions without debug types (work/flat/returns.tsv from tools/infer_returns.py:
// the decompiler showed a byte in AL / a short in AX, checked against the call sites): char / short.
// Runs AFTER analysis (-postScript): setting a return type freezes the signature, so the parameters the decompiler
// recovers are committed first. Functions with a debug signature (ApplyTypes) are left alone.
// Run: ... -postScript ApplyReturns.java <returns.tsv>
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.HighFunctionDBUtil;
import ghidra.program.model.symbol.SourceType;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

public class ApplyReturns extends GhidraScript {
    @Override
    public void run() throws Exception {
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        int n = 0, kept = 0, failed = 0;
        List<String> lines = Files.readAllLines(Paths.get(getScriptArgs()[0]), StandardCharsets.UTF_8);
        for (String line : lines.subList(1, lines.size())) {
            String[] f = line.split("\t");
            Function fn = fm.getFunctionAt(sp.getAddress(Long.parseLong(f[0], 16)));
            if (fn == null) continue;
            if (fn.getSignatureSource() == SourceType.IMPORTED) { kept++; continue; }   // debug signature wins
            DecompileResults r = di.decompileFunction(fn, 60, monitor);
            if (r == null || !r.decompileCompleted()) { failed++; continue; }
            HighFunctionDBUtil.commitParamsToDatabase(r.getHighFunction(), true,
                    HighFunctionDBUtil.ReturnCommitOption.NO_COMMIT, SourceType.ANALYSIS);
            fn.setReturnType(f[2].equals("short") ? ShortDataType.dataType : CharDataType.dataType, SourceType.ANALYSIS);
            n++;
        }
        di.dispose();
        println("ApplyReturns: " + n + " return types set, " + kept + " kept (debug signature), " + failed + " not decompiled");
    }
}
