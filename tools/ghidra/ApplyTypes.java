// Build the WLIBS engine's debug types in category /moo2_dbg and apply the 816 routine signatures (return type,
// parameter names and types, __watcall) from work/flat/types.json (tools/export_types.py).
// Run: ... -preScript SetupMoo2.java ... -preScript ApplyLocals.java ... -preScript ApplyTypes.java <types.json>
import com.google.gson.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;

public class ApplyTypes extends GhidraScript {
    DataTypeManager dtm;
    CategoryPath cat = new CategoryPath("/moo2_dbg");
    JsonObject structs, enums, typedefs;
    Map<String, DataType> made = new HashMap<>();
    int problems = 0;

    DataType scalar(String c, int size) {
        if (c.equals("float")) return size == 4 ? FloatDataType.dataType : size == 8 ? DoubleDataType.dataType : LongDoubleDataType.dataType;
        boolean u = c.equals("uint");
        switch (size) {
            case 1: return u ? UnsignedCharDataType.dataType : CharDataType.dataType;
            case 2: return u ? UnsignedShortDataType.dataType : ShortDataType.dataType;
            case 4: return u ? UnsignedIntegerDataType.dataType : IntegerDataType.dataType;
            case 8: return u ? UnsignedLongLongDataType.dataType : LongLongDataType.dataType;
        }
        return Undefined.getUndefinedDataType(size);
    }

    DataType expr(JsonObject e) {
        String k = e.get("k").getAsString();
        switch (k) {
            case "void": return VoidDataType.dataType;
            case "scalar": return scalar(e.get("c").getAsString(), e.get("size").getAsInt());
            case "ptr": {
                DataType to = expr(e.getAsJsonObject("to"));
                return new PointerDataType(to instanceof VoidDataType ? VoidDataType.dataType : to, 4, dtm);
            }
            case "arr": {
                DataType of = expr(e.getAsJsonObject("of"));
                int n = Math.max(1, e.get("n").getAsInt());
                if (of instanceof VoidDataType || of.getLength() <= 0) of = Undefined1DataType.dataType;
                return new ArrayDataType(of, n, of.getLength(), dtm);
            }
            case "ref": return named(e.get("name").getAsString());
            case "func": {
                FunctionDefinitionDataType f = new FunctionDefinitionDataType(cat, "fn_" + made.size(), dtm);
                f.setReturnType(expr(e.getAsJsonObject("ret")));
                JsonArray ps = e.getAsJsonArray("params");
                ParameterDefinition[] pd = new ParameterDefinition[ps.size()];
                for (int i = 0; i < pd.length; i++) { DataType t = expr(ps.get(i).getAsJsonObject()); pd[i] = new ParameterDefinitionImpl("p" + (i + 1), t instanceof VoidDataType ? Undefined4DataType.dataType : t, null); }
                f.setArguments(pd);
                return f;
            }
        }
        return Undefined4DataType.dataType;
    }

    DataType named(String name) {
        if (made.containsKey(name)) return made.get(name);
        if (structs.has(name) && !structs.get(name).isJsonNull()) {
            JsonObject s = structs.getAsJsonObject(name);
            boolean union = s.get("union").getAsBoolean();
            Composite c = union ? new UnionDataType(cat, name, dtm) : new StructureDataType(cat, name, 0, dtm);
            DataType placed = dtm.addDataType(c, DataTypeConflictHandler.REPLACE_HANDLER);
            made.put(name, placed);                    // placeholder first: self-referencing structs
            Composite pc = (Composite) placed;
            int size = s.get("size").isJsonNull() ? -1 : s.get("size").getAsInt();
            if (!union && size > 0) ((Structure) pc).growStructure(size);
            for (JsonElement fe : s.getAsJsonArray("fields")) {
                JsonObject f = fe.getAsJsonObject();
                DataType ft = expr(f.getAsJsonObject("type"));
                String fn = f.get("name").getAsString();
                int off = f.get("off").getAsInt();
                try {
                    if (union) {
                        ((Union) pc).add(ft, ft.getLength(), fn, null);
                    } else if (f.has("bits")) {
                        ((Structure) pc).insertBitFieldAt(off, ft.getLength(), f.get("bit").getAsInt(), ft, f.get("bits").getAsInt(), fn, null);
                    } else if (ft.getLength() > 0) {
                        ((Structure) pc).replaceAtOffset(off, ft, ft.getLength(), fn, null);
                    }
                } catch (Exception ex) { problems++; println("  field " + name + "." + fn + ": " + ex.getMessage()); }
            }
            return placed;
        }
        if (enums.has(name)) {
            JsonObject en = enums.getAsJsonObject(name);
            EnumDataType ed = new EnumDataType(cat, name, Math.max(1, en.get("size").getAsInt()), dtm);
            for (JsonElement v : en.getAsJsonArray("values")) {
                JsonArray a = v.getAsJsonArray();
                try { ed.add(a.get(0).getAsString(), a.get(1).getAsLong()); } catch (Exception ex) { problems++; }
            }
            DataType placed = dtm.addDataType(ed, DataTypeConflictHandler.REPLACE_HANDLER);
            made.put(name, placed);
            return placed;
        }
        if (typedefs.has(name)) {
            made.put(name, Undefined4DataType.dataType);   // guard against loops
            DataType base = expr(typedefs.getAsJsonObject(name));
            DataType placed = dtm.addDataType(new TypedefDataType(cat, name, base, dtm), DataTypeConflictHandler.REPLACE_HANDLER);
            made.put(name, placed);
            return placed;
        }
        problems++;
        return Undefined4DataType.dataType;
    }

    @Override
    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        JsonObject root = JsonParser.parseReader(new InputStreamReader(new FileInputStream(getScriptArgs()[0]), StandardCharsets.UTF_8)).getAsJsonObject();
        structs = root.getAsJsonObject("structs");
        enums = root.getAsJsonObject("enums");
        typedefs = root.getAsJsonObject("typedefs");
        for (String n : structs.keySet()) named(n);
        for (String n : enums.keySet()) named(n);
        for (String n : typedefs.keySet()) named(n);
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        FunctionManager fm = currentProgram.getFunctionManager();
        int ok = 0, miss = 0;
        for (JsonElement se : root.getAsJsonArray("signatures")) {
            JsonObject s = se.getAsJsonObject();
            Function fn = fm.getFunctionAt(sp.getAddress(s.get("addr").getAsLong()));
            if (fn == null) { miss++; continue; }
            List<Variable> params = new ArrayList<>();
            for (JsonElement pe : s.getAsJsonArray("params")) {
                JsonObject p = pe.getAsJsonObject();
                DataType pt = expr(p.getAsJsonObject("type"));
                if (pt instanceof VoidDataType) pt = Undefined4DataType.dataType;
                params.add(new ParameterImpl(p.get("name").getAsString(), pt, currentProgram));
            }
            ReturnParameterImpl ret = new ReturnParameterImpl(expr(s.getAsJsonObject("ret")), currentProgram);
            try {
                fn.updateFunction("__watcall", ret, params, Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.IMPORTED);
                ok++;
            } catch (Exception ex) { problems++; println("  signature " + fn.getName() + ": " + ex.getMessage()); }
        }
        // __CHK: the stack-check helper keeps all registers and pops its argument
        int nchk = 0;
        for (ghidra.program.model.symbol.Symbol sym : currentProgram.getSymbolTable().getGlobalSymbols("__CHK")) {
            if (fm.getFunctionAt(sym.getAddress()) == null) { disassemble(sym.getAddress()); createFunction(sym.getAddress(), "__CHK"); }
        }
        for (Function f : fm.getFunctions(true)) {
            if (!f.getName().equals("__CHK")) continue;
            List<Variable> cp = new ArrayList<>();
            cp.add(new ParameterImpl("frame_size", IntegerDataType.dataType, currentProgram));
            f.updateFunction("__chkcall", new ReturnParameterImpl(VoidDataType.dataType, currentProgram), cp,
                    Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.IMPORTED);
            nchk++;
        }
        // stack locals with their debug names / types: frame offset = EBP offset - 4 * (registers pushed before
        // "mov ebp, esp"), the "push size; call __CHK" pair being stack-neutral
        int nloc = 0, nskip = 0;
        Listing lst = currentProgram.getListing();
        for (JsonElement se : root.getAsJsonArray("signatures")) {
            JsonObject s = se.getAsJsonObject();
            Function fn = fm.getFunctionAt(sp.getAddress(s.get("addr").getAsLong()));
            if (fn == null || !s.has("locals")) continue;
            Instruction ins = lst.getInstructionAt(fn.getEntryPoint());
            int pushes = 0;
            boolean framed = false;
            for (int n = 0; ins != null && n < 16; n++, ins = ins.getNext()) {
                String m = ins.getMnemonicString(), t = ins.toString();
                if (m.equals("PUSH") && ins.getNext() != null && ins.getNext().getMnemonicString().equals("CALL")
                        && ins.getOperandType(0) != ghidra.program.model.lang.OperandType.REGISTER) { ins = ins.getNext(); continue; }
                if (m.equals("PUSH") && ins.getOperandType(0) == ghidra.program.model.lang.OperandType.REGISTER) { pushes++; continue; }
                if (t.equals("MOV EBP,ESP")) { framed = true; break; }
                break;
            }
            if (!framed) { nskip++; continue; }
            Set<String> pnames = new HashSet<>();
            for (Parameter p : fn.getParameters()) pnames.add(p.getName());
            StackFrame fr = fn.getStackFrame();
            for (JsonElement le : s.getAsJsonArray("locals")) {
                JsonObject l = le.getAsJsonObject();
                String ln = l.get("name").getAsString();
                if (pnames.contains(ln)) continue;          // the stack copy of a register parameter
                int off = l.get("ebp").getAsInt() - 4 * pushes;
                DataType dt = expr(l.getAsJsonObject("type"));
                if (dt instanceof VoidDataType || dt.getLength() <= 0) dt = Undefined4DataType.dataType;
                try { fr.createVariable(ln, off, dt, SourceType.IMPORTED); nloc++; }
                catch (Exception ex) { problems++; }
            }
        }
        println("ApplyTypes: types " + made.size() + ", signatures " + ok + " (" + miss + " without a function), __CHK " + nchk
                + ", stack locals " + nloc + " (" + nskip + " routines without a standard frame), problems " + problems);
    }
}
