// Dump L32R literal values and all instruction data references in the main
// region, plus sample disassembly of the first N seeded functions.
// args[0]=outFile
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class DumpL32R extends GhidraScript {
    @Override public void run() throws Exception {
        PrintWriter out = new PrintWriter(new FileWriter(getScriptArgs()[0]));
        Listing listing = currentProgram.getListing();
        Memory mem = currentProgram.getMemory();
        InstructionIterator it = listing.getInstructions(true);
        int l32r = 0;
        Map<Long,Integer> valHist = new TreeMap<>();
        while (it.hasNext()) {
            Instruction ins = it.next();
            long a = ins.getAddress().getOffset();
            if (a >= 0x5A80C) continue;
            String mn = ins.getMnemonicString().toLowerCase();
            if (mn.equals("l32r")) {
                l32r++;
                Reference[] refs = ins.getReferencesFrom();
                for (Reference r : refs) {
                    long to = r.getToAddress().getOffset();
                    try { int v = mem.getInt(r.getToAddress()); long uv = v & 0xffffffffL;
                        valHist.merge(uv >> 20, 1, Integer::sum);
                        out.printf("L32R at=%x pool=%x value=%08x%n", a, to, uv);
                    } catch (Exception e) {}
                }
            }
        }
        out.println("L32R_COUNT " + l32r);
        out.println("VALUE_TOP_BINS (value>>20 : count)");
        valHist.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(25).forEach(e -> out.printf("  %x : %d%n", e.getKey(), e.getValue()));
        out.close();
    }
}
