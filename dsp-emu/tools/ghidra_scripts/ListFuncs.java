// Ghidra script: list functions with entry bytes, and optionally decompile
// functions that reference any address in a range given as script args:
//   args[0]=outFile args[1]=refLo (hex, optional) args[2]=refHi args[3]=decompOutDir
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class ListFuncs extends GhidraScript {
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter out = new PrintWriter(new FileWriter(args[0]));
        FunctionManager fm = currentProgram.getFunctionManager();
        out.println("program=" + currentProgram.getName() + " lang=" + currentProgram.getLanguageID() + " base=" + currentProgram.getImageBase());
        int n = 0;
        List<Function> funcs = new ArrayList<>();
        FunctionIterator it = fm.getFunctions(true);
        while (it.hasNext()) { Function f = it.next(); funcs.add(f); n++;
            byte[] b = new byte[4];
            try { currentProgram.getMemory().getBytes(f.getEntryPoint(), b); } catch (Exception e) {}
            out.printf("FUNC %s %s size=%d bytes=%02x%02x%02x%02x%n", f.getEntryPoint(), f.getName(), f.getBody().getNumAddresses(), b[0]&0xff,b[1]&0xff,b[2]&0xff,b[3]&0xff);
        }
        out.println("TOTAL_FUNCS " + n);
        // memory blocks
        for (ghidra.program.model.mem.MemoryBlock blk : currentProgram.getMemory().getBlocks())
            out.printf("BLOCK %s %s-%s size=%d exec=%b%n", blk.getName(), blk.getStart(), blk.getEnd(), blk.getSize(), blk.isExecute());
        out.close();
        if (args.length >= 4) {
            long lo = Long.parseLong(args[1].replace("0x",""), 16);
            long hi = Long.parseLong(args[2].replace("0x",""), 16);
            File dir = new File(args[3]); dir.mkdirs();
            DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
            ReferenceManager rm = currentProgram.getReferenceManager();
            Set<Function> hit = new TreeSet<>(Comparator.comparing(f -> f.getEntryPoint().getOffset()));
            AddressFactory af = currentProgram.getAddressFactory();
            for (long a = lo; a <= hi; a++) {
                Address addr = af.getDefaultAddressSpace().getAddress(a);
                ReferenceIterator ri = rm.getReferencesTo(addr);
                while (ri.hasNext()) { Reference r = ri.next(); Function f = fm.getFunctionContaining(r.getFromAddress()); if (f != null) hit.add(f); }
            }
            PrintWriter idx = new PrintWriter(new FileWriter(new File(dir, "index.txt")));
            for (Function f : hit) {
                idx.println("XREF_FUNC " + f.getEntryPoint() + " " + f.getName() + " size=" + f.getBody().getNumAddresses());
                try {
                    DecompileResults res = di.decompileFunction(f, 120, monitor);
                    PrintWriter dw = new PrintWriter(new FileWriter(new File(dir, "decomp_" + f.getEntryPoint() + ".c")));
                    if (res != null && res.getDecompiledFunction() != null) dw.println(res.getDecompiledFunction().getC()); else dw.println("// decompile failed");
                    dw.close();
                    // also disassembly listing
                    PrintWriter lw = new PrintWriter(new FileWriter(new File(dir, "dis_" + f.getEntryPoint() + ".txt")));
                    InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
                    while (ii.hasNext()) { Instruction ins = ii.next(); lw.println(ins.getAddress() + "  " + ins.toString()); }
                    lw.close();
                } catch (Exception e) { idx.println("  ERR " + e); }
            }
            idx.close(); di.dispose();
        }
    }
}
