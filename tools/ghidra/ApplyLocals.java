// Apply the LOCAL-symbol class of the Watcom debug info (work/flat/locals.tsv from tools/wlocals.py) - the WLIBS
// engine modules: every routine (statics included) gets a function at its debug start address with its original
// name and a plate comment with the original C declaration, register parameters and locals; module variables get
// labels. A function the auto-analysis started inside a routine (off by a few bytes) is replaced.
// Run: ... -preScript SetupMoo2.java ... -preScript ApplyLocals.java <locals.tsv>
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

public class ApplyLocals extends GhidraScript {
    @Override
    public void run() throws Exception {
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        FunctionManager fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        int nf = 0, nnew = 0, nrep = 0, nv = 0;
        List<String> lines = Files.readAllLines(Paths.get(getScriptArgs()[0]), StandardCharsets.UTF_8);
        for (String line : lines.subList(1, lines.size())) {
            String[] f = line.split("\t", -1);
            Address a = sp.getAddress(Long.parseLong(f[1], 16));
            String name = f[3];
            if (f[0].equals("var")) {
                if (st.getGlobalSymbol(name, a) == null) st.createLabel(a, name, SourceType.IMPORTED);
                nv++;
                continue;
            }
            Function fn = fm.getFunctionAt(a);
            if (fn == null) {
                Function inside = fm.getFunctionContaining(a);
                if (inside != null) { fm.removeFunction(inside.getEntryPoint()); nrep++; }
                long size = Long.parseLong(f[2]);
                for (Function g : fm.getFunctions(new AddressSet(a, a.add(Math.max(size - 1, 0))), true)) {
                    if (!g.getEntryPoint().equals(a) && g.getName().startsWith("FUN_")) { fm.removeFunction(g.getEntryPoint()); nrep++; }
                }
                disassemble(a);
                fn = createFunction(a, name);
                nnew++;
            }
            if (fn == null) { println("ApplyLocals: no function at " + a + " " + name); continue; }
            fn.setName(name, SourceType.IMPORTED);
            fn.setCallingConvention("__watcall");
            StringBuilder c = new StringBuilder();
            c.append(f[4]);
            if (!f[5].isEmpty()) c.append("\nregister parameters: ").append(f[5]);
            if (!f[6].isEmpty()) c.append("\nlocals: ").append(f[6].replace(" | ", "\n        "));
            String old = getPlateComment(a);
            setPlateComment(a, old == null ? c.toString() : old + "\n" + c);
            nf++;
        }
        println("ApplyLocals: routines " + nf + " (" + nnew + " new, " + nrep + " auto functions replaced), variables " + nv);
    }
}
