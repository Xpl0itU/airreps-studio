// Seed functions at candidate ENTRY addresses (one hex address per line in
// args[0]), validate each (decodes as ENTRY, body contains a return), and
// write a census file to args[1].
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.lang.Register;
import java.io.*;
import java.util.*;

public class SeedMain extends GhidraScript {
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        List<Long> cands = new ArrayList<>();
        BufferedReader br = new BufferedReader(new FileReader(args[0]));
        String line; while ((line = br.readLine()) != null) { line = line.trim(); if (!line.isEmpty()) cands.add(Long.parseLong(line.replace("0x",""), 16)); }
        br.close();
        Collections.sort(cands);
        AddressFactory af = currentProgram.getAddressFactory();
        AddressSpace sp = af.getDefaultAddressSpace();
        Listing listing = currentProgram.getListing();
        FunctionManager fm = currentProgram.getFunctionManager();
        int created = 0, validRet = 0, entryOk = 0;
        PrintWriter out = new PrintWriter(new FileWriter(args[1]));
        for (long off : cands) {
            Address a = sp.getAddress(off);
            if (fm.getFunctionContaining(a) != null) continue;
            if (listing.getInstructionAt(a) == null) {
                DisassembleCommand cmd = new DisassembleCommand(a, null, true);
                cmd.applyTo(currentProgram, monitor);
            }
            Instruction ins = listing.getInstructionAt(a);
            if (ins == null) continue;
            if (!ins.getMnemonicString().equalsIgnoreCase("entry")) continue;
            entryOk++;
            Function f = null;
            try { f = createFunction(a, null); } catch (Exception e) {}
            if (f == null) continue;
            created++;
            boolean hasRet = false;
            InstructionIterator ii = listing.getInstructions(f.getBody(), true);
            while (ii.hasNext()) { String m = ii.next().getMnemonicString().toLowerCase(); if (m.startsWith("ret")) { hasRet = true; break; } }
            if (hasRet) validRet++;
            out.printf("SEEDED %s size=%d ret=%b%n", a, f.getBody().getNumAddresses(), hasRet);
        }
        out.println("CANDIDATES " + cands.size());
        out.println("ENTRY_OK " + entryOk);
        out.println("FUNCS_CREATED " + created);
        out.println("FUNCS_WITH_RET " + validRet);
        out.println("TOTAL_FUNCS_NOW " + fm.getFunctionCount());
        out.close();
    }
}
