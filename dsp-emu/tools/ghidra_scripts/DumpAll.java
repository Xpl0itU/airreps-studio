// Dump all functions (entry, size, has-ret) to args[0]; dump L32R list to args[1].
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class DumpAll extends GhidraScript {
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter out = new PrintWriter(new FileWriter(args[0]));
        FunctionManager fm = currentProgram.getFunctionManager();
        FunctionIterator it = fm.getFunctions(true);
        int n = 0;
        while (it.hasNext()) { Function f = it.next(); n++;
            boolean hasRet = false;
            InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
            while (ii.hasNext()) { if (ii.next().getMnemonicString().toLowerCase().startsWith("ret")) { hasRet = true; break; } }
            out.printf("FUNC %s size=%d ret=%b%n", f.getEntryPoint(), f.getBody().getNumAddresses(), hasRet);
        }
        out.println("TOTAL " + n); out.close();
        if (args.length > 1) {
            PrintWriter o2 = new PrintWriter(new FileWriter(args[1]));
            Memory mem = currentProgram.getMemory();
            InstructionIterator i2 = currentProgram.getListing().getInstructions(true);
            while (i2.hasNext()) { Instruction ins = i2.next();
                if (!ins.getMnemonicString().equalsIgnoreCase("l32r")) continue;
                for (Reference r : ins.getReferencesFrom()) {
                    try { int v = mem.getInt(r.getToAddress()); o2.printf("L32R at=%x pool=%x value=%08x%n", ins.getAddress().getOffset(), r.getToAddress().getOffset(), v & 0xffffffffL); } catch (Exception e) {}
                }
            }
            o2.close();
        }
    }
}
