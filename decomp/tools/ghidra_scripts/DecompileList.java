// DecompileList.java — Ghidra script (Java) for the S865 CM4 decomp track.
// Args: <address-list-file> <output-dir>
// Each line of the list is a hex flash address. For each address the
// script ensures a function exists there (creating one if analysis
// did not), decompiles it with the Ghidra decompiler, and writes
// <output-dir>/<addr>.c. An index.txt records per-address results.
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;

import java.io.File;
import java.io.FileWriter;
import java.nio.file.Files;
import java.util.List;

public class DecompileList extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        File listFile = new File(args[0]);
        File outDir = new File(args[1]);
        outDir.mkdirs();
        List<String> lines = Files.readAllLines(listFile.toPath());
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        FileWriter index = new FileWriter(new File(outDir, "index.txt"));
        int ok = 0, fail = 0;
        for (String line : lines) {
            line = line.trim();
            if (line.isEmpty()) continue;
            long off = Long.parseLong(line.replace("0x", ""), 16);
            Address addr = currentProgram.getAddressFactory()
                    .getDefaultAddressSpace().getAddress(off);
            Function fn = fm.getFunctionAt(addr);
            if (fn == null) fn = fm.getFunctionContaining(addr);
            if (fn == null) {
                try {
                    fn = createFunction(addr, null);
                } catch (Exception e) {
                    index.write(line + " CREATE-FAIL " + e.getMessage() + "\n");
                    fail++;
                    continue;
                }
            }
            if (fn == null) {
                index.write(line + " NO-FUNCTION\n");
                fail++;
                continue;
            }
            DecompileResults res = decomp.decompileFunction(fn, 60, monitor);
            File out = new File(outDir, String.format("%08x.c", off));
            if (res != null && res.decompileCompleted()) {
                FileWriter w = new FileWriter(out);
                w.write("/* Ghidra decompilation of flash 0x" +
                        String.format("%08X", off) + " (" + fn.getName() +
                        ") — S865 CM4 app segment.\n * Readable-C tier only: " +
                        "NOT byte-verified. Produced by tools/ghidra_decompile.py. */\n");
                w.write(res.getDecompiledFunction().getC());
                w.close();
                index.write(line + " OK " + fn.getName() + "\n");
                ok++;
            } else {
                index.write(line + " DECOMPILE-FAIL\n");
                fail++;
            }
        }
        index.close();
        decomp.dispose();
        println("DecompileList: " + ok + " ok, " + fail + " failed");
    }
}
