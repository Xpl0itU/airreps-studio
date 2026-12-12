// Decompile + dump disassembly for functions at addresses listed in args[0]
// (one hex per line), writing into directory args[1]. Also dumps callees.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;

public class DecompileList extends GhidraScript {
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        File dir = new File(args[1]); dir.mkdirs();
        DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
        FunctionManager fm = currentProgram.getFunctionManager();
        BufferedReader br = new BufferedReader(new FileReader(args[0])); String line;
        PrintWriter idx = new PrintWriter(new FileWriter(new File(dir, "index.txt")));
        while ((line = br.readLine()) != null) {
            line = line.trim(); if (line.isEmpty()) continue;
            Address a = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(Long.parseLong(line.replace("0x",""), 16));
            Function f = fm.getFunctionContaining(a);
            if (f == null) { idx.println(line + " NOFUNC"); continue; }
            idx.println("FUNC " + f.getEntryPoint() + " size=" + f.getBody().getNumAddresses());
            for (Function c : f.getCalledFunctions(monitor)) idx.println("  CALLS " + c.getEntryPoint());
            for (Function c : f.getCallingFunctions(monitor)) idx.println("  CALLEDBY " + c.getEntryPoint());
            try {
                DecompileResults res = di.decompileFunction(f, 120, monitor);
                PrintWriter dw = new PrintWriter(new FileWriter(new File(dir, "decomp_" + f.getEntryPoint() + ".c")));
                dw.println(res != null && res.getDecompiledFunction() != null ? res.getDecompiledFunction().getC() : "// decompile failed");
                dw.close();
                PrintWriter lw = new PrintWriter(new FileWriter(new File(dir, "dis_" + f.getEntryPoint() + ".txt")));
                InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
                while (ii.hasNext()) { Instruction ins = ii.next(); lw.println(ins.getAddress() + "  " + ins.toString()); }
                lw.close();
            } catch (Exception e) { idx.println("  ERR " + e); }
        }
        idx.close(); di.dispose();
    }
}
