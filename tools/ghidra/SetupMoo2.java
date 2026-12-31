// Pre-analysis setup of the flattened ORION2.EXE (tools/le_flat.py: raw image loaded at 0x10000):
//  1. split the image into the LE objects: code 0x10000 (r-x), data 0x170000 (rw-)
//  2. add the Watcom register calling convention __watcall as a program specification extension
//  3. apply the original names of the Watcom debug info (work/flat/names.tsv from tools/names_export.py):
//     functions at C-function / assembler code symbols, labels elsewhere; __watcall on every C function
//  4. plate comment with the source module at the start of every module range (work/flat/modules.tsv)
// Run: analyzeHeadless ... -import ORION2_FLAT.bin ... -preScript SetupMoo2.java <names.tsv> <modules.tsv>
import ghidra.app.script.GhidraScript;
import ghidra.program.database.SpecExtension;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

public class SetupMoo2 extends GhidraScript {
    // Watcom C/C++ 10.6 default 32-bit register convention: arguments in EAX, EDX, EBX, ECX, then the stack (callee
    // pops); result in EAX (ST0 for floating point; Watcom's EDX:EAX for 8 bytes is left out on purpose: with it
    // the decompiler took EDX left over from an argument for half of an 8-byte result in 763 functions, and the
    // game has almost no 64-bit values). The callee keeps every register it uses except those carrying arguments /
    // the result - so only ESI, EDI, EBP are always preserved.
    static final String WATCALL =
        "<prototype name=\"__watcall\" extrapop=\"unknown\" stackshift=\"4\">" +
        " <input>" +
        "  <pentry minsize=\"1\" maxsize=\"4\"><register name=\"EAX\"/></pentry>" +
        "  <pentry minsize=\"1\" maxsize=\"4\"><register name=\"EDX\"/></pentry>" +
        "  <pentry minsize=\"1\" maxsize=\"4\"><register name=\"EBX\"/></pentry>" +
        "  <pentry minsize=\"1\" maxsize=\"4\"><register name=\"ECX\"/></pentry>" +
        "  <pentry minsize=\"1\" maxsize=\"500\" align=\"4\"><addr offset=\"4\" space=\"stack\"/></pentry>" +
        " </input>" +
        " <output>" +
        "  <pentry minsize=\"4\" maxsize=\"10\" metatype=\"float\"><register name=\"ST0\"/></pentry>" +
        "  <pentry minsize=\"1\" maxsize=\"4\"><register name=\"EAX\"/></pentry>" +
        " </output>" +
        " <unaffected><register name=\"ESI\"/><register name=\"EDI\"/><register name=\"EBP\"/>" +
        "  <register name=\"ESP\"/><register name=\"DF\"/></unaffected>" +
        " <killedbycall><register name=\"EAX\"/></killedbycall>" +
        "</prototype>";
    // Watcom's stack check __CHK: called as "push frame_size; call __CHK", pops its argument (ret 4) and keeps
    // every register - the caller's register parameters are still live after it.
    static final String CHKCALL =
        "<prototype name=\"__chkcall\" extrapop=\"8\" stackshift=\"4\">" +
        " <input><pentry minsize=\"1\" maxsize=\"500\" align=\"4\"><addr offset=\"4\" space=\"stack\"/></pentry></input>" +
        " <output><pentry minsize=\"1\" maxsize=\"4\"><register name=\"EAX\"/></pentry></output>" +
        " <unaffected><register name=\"EAX\"/><register name=\"EBX\"/><register name=\"ECX\"/><register name=\"EDX\"/>" +
        "  <register name=\"ESI\"/><register name=\"EDI\"/><register name=\"EBP\"/><register name=\"ESP\"/>" +
        "  <register name=\"DF\"/></unaffected>" +
        "</prototype>";

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        // the discovered-non-returning analysis cleared the code after calls it wrongly took for non-returning,
        // deleting ~440 functions the debug info names (Phase 1 test, 2026-10-26)
        setAnalysisOption(currentProgram, "Non-Returning Functions - Discovered", "false");
        Memory mem = currentProgram.getMemory();
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        // 1. memory blocks
        MemoryBlock b = mem.getBlock(sp.getAddress(0x10000));
        if (b != null && b.contains(sp.getAddress(0x170000))) {
            mem.split(b, sp.getAddress(0x170000));
            MemoryBlock code = mem.getBlock(sp.getAddress(0x10000));
            MemoryBlock data = mem.getBlock(sp.getAddress(0x170000));
            code.setName("CODE"); code.setRead(true); code.setWrite(false); code.setExecute(true);
            data.setName("DATA"); data.setRead(true); data.setWrite(true); data.setExecute(false);
        }
        // 2. calling convention
        SpecExtension ext = new SpecExtension(currentProgram);
        boolean haveWat = false;
        for (String n : currentProgram.getFunctionManager().getCallingConventionNames())
            if (n.equals("__watcall")) haveWat = true;
        if (!haveWat) {
            ext.addReplaceCompilerSpecExtension(WATCALL, monitor);
            ext.addReplaceCompilerSpecExtension(CHKCALL, monitor);
        }
        // 3. names
        SymbolTable st = currentProgram.getSymbolTable();
        FunctionManager fm = currentProgram.getFunctionManager();
        int nf = 0, nl = 0;
        for (String line : Files.readAllLines(Paths.get(args[0]), StandardCharsets.UTF_8)) {
            String[] f = line.split("\t");
            Address a = sp.getAddress(Long.parseLong(f[0], 16));
            String name = f[1], kind = f[2], module = f[4], linker = f[5];
            boolean cfunc = kind.equals("code") && linker.endsWith("_");
            boolean asmfn = kind.equals("code") && !linker.startsWith("_") && module.toLowerCase().matches(".*\\.(asm|msm)$");
            if (cfunc || asmfn) {
                Function fn = fm.getFunctionAt(a);
                if (fn == null) {
                    disassemble(a);
                    fn = createFunction(a, name);
                }
                if (fn != null) {
                    fn.setName(name, SourceType.IMPORTED);
                    if (cfunc) fn.setCallingConvention("__watcall");
                    nf++;
                    continue;
                }
            }
            st.createLabel(a, name, SourceType.IMPORTED);
            nl++;
        }
        // 4. module plate comments
        int nm = 0;
        if (args.length > 1) {
            for (String line : Files.readAllLines(Paths.get(args[1]), StandardCharsets.UTF_8)) {
                String[] f = line.split("\t");
                Address a = sp.getAddress(Long.parseLong(f[0], 16));
                if (!mem.getBlock(a).isExecute()) continue;
                String old = getPlateComment(a);
                String c = "module " + f[2] + " (" + f[1] + " bytes)";
                setPlateComment(a, old == null ? c : c + "\n" + old);
                nm++;
            }
        }
        println("SetupMoo2: functions " + nf + ", labels " + nl + ", module comments " + nm);
    }
}
