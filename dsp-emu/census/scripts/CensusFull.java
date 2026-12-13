// Full-coverage seeded census for one Xtensa program (DSP0 main image
// or one DSO ELF). Args:
//   args[0] = seed file (one hex address per line, Ghidra address space)
//   args[1] = output instruction TSV
//   args[2] = output coverage-runs TSV
//   args[3] = region start (hex)
//   args[4] = region end (hex, exclusive)
//   args[5] = output summary file
//
// Method: disassemble at every seed not yet decoded; create functions
// at seeds that decode as ENTRY; then fixpoint-follow flow references
// (calls / jumps / conditional jumps) into still-undecoded addresses
// inside the region and disassemble there too. Finally dump every
// instruction in the region and classify every byte of the region as
// instruction / defined-data / undefined.
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.data.DataType;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class CensusFull extends GhidraScript {

    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        List<Long> seeds = new ArrayList<>();
        BufferedReader br = new BufferedReader(new FileReader(args[0]));
        String line;
        while ((line = br.readLine()) != null) {
            line = line.trim();
            if (!line.isEmpty()) seeds.add(Long.parseLong(line.replace("0x", ""), 16));
        }
        br.close();
        String instrPath = args[1], covPath = args[2];
        long regionLo = Long.parseLong(args[3].replace("0x", ""), 16);
        long regionHi = Long.parseLong(args[4].replace("0x", ""), 16);
        String summaryPath = args[5];

        AddressFactory af = currentProgram.getAddressFactory();
        AddressSpace sp = af.getDefaultAddressSpace();
        Listing listing = currentProgram.getListing();
        FunctionManager fm = currentProgram.getFunctionManager();
        ReferenceManager rm = currentProgram.getReferenceManager();

        Address lo = sp.getAddress(regionLo), hi = sp.getAddress(regionHi - 1);
        AddressSet region = new AddressSet(lo, hi);

        int seededOk = 0, seededFail = 0, funcsCreated = 0;
        for (long off : seeds) {
            if (off < regionLo || off >= regionHi) continue;
            Address a = sp.getAddress(off);
            if (listing.getInstructionAt(a) != null) { seededOk++; continue; }
            // Do not disassemble into the middle of an existing instruction.
            Instruction prev = listing.getInstructionBefore(a);
            if (prev != null && prev.getMaxAddress().compareTo(a) >= 0) continue;
            DisassembleCommand cmd = new DisassembleCommand(a, null, true);
            cmd.applyTo(currentProgram, monitor);
            Instruction ins = listing.getInstructionAt(a);
            if (ins == null) { seededFail++; continue; }
            seededOk++;
            if (ins.getMnemonicString().equalsIgnoreCase("entry")
                    && fm.getFunctionAt(a) == null
                    && fm.getFunctionContaining(a) == null) {
                try { if (createFunction(a, null) != null) funcsCreated++; }
                catch (Exception e) { /* overlapping body etc. */ }
            }
        }

        // Fixpoint: follow flow references into undecoded region bytes.
        int rounds = 0, totalNew = 0;
        while (rounds < 24) {
            Set<Long> targets = new TreeSet<>();
            InstructionIterator ii = listing.getInstructions(region, true);
            while (ii.hasNext()) {
                Instruction ins = ii.next();
                for (Address t : ins.getFlows()) {
                    long v = t.getOffset();
                    if (v >= regionLo && v < regionHi
                            && listing.getInstructionAt(t) == null) {
                        Instruction prev = listing.getInstructionBefore(t);
                        if (prev != null && prev.getMaxAddress().compareTo(t) >= 0) continue;
                        targets.add(v);
                    }
                }
                for (Reference r : rm.getReferencesFrom(ins.getAddress())) {
                    RefType rt = r.getReferenceType();
                    if (!rt.isCall() && !rt.isJump() && !rt.isConditional()) continue;
                    Address t = r.getToAddress();
                    long v = t.getOffset();
                    if (v >= regionLo && v < regionHi
                            && listing.getInstructionAt(t) == null) {
                        Instruction prev = listing.getInstructionBefore(t);
                        if (prev != null && prev.getMaxAddress().compareTo(t) >= 0) continue;
                        targets.add(v);
                    }
                }
            }
            if (targets.isEmpty()) break;
            int newThis = 0;
            for (long v : targets) {
                Address a = sp.getAddress(v);
                DisassembleCommand cmd = new DisassembleCommand(a, null, true);
                cmd.applyTo(currentProgram, monitor);
                Instruction ins = listing.getInstructionAt(a);
                if (ins != null) {
                    newThis++;
                    if (ins.getMnemonicString().equalsIgnoreCase("entry")
                            && fm.getFunctionAt(a) == null
                            && fm.getFunctionContaining(a) == null) {
                        try { if (createFunction(a, null) != null) funcsCreated++; }
                        catch (Exception e) { }
                    }
                }
            }
            totalNew += newThis;
            rounds++;
            if (newThis == 0) break;
        }

        // Dump instructions + byte classification.
        long[] cls = new long[3]; // 0 undefined, 1 instruction, 2 data
        PrintWriter out = new PrintWriter(new FileWriter(instrPath));
        out.println("addr\tsize\tmnemonic\tfunc");
        long insnCount = 0;
        InstructionIterator ii = listing.getInstructions(region, true);
        while (ii.hasNext()) {
            Instruction ins = ii.next();
            Function f = fm.getFunctionContaining(ins.getAddress());
            out.printf("%s\t%d\t%s\t%s%n", ins.getAddress(), ins.getLength(),
                ins.getMnemonicString().toLowerCase(),
                f == null ? "" : f.getEntryPoint().toString());
            insnCount++;
        }
        out.close();

        PrintWriter cov = new PrintWriter(new FileWriter(covPath));
        cov.println("start\tlen\tclass");
        CodeUnitIterator cui = listing.getCodeUnits(region, true);
        long curStart = -1; int curClass = -1; long curLen = 0;
        long expect = regionLo;
        // Walk code units; gaps between code units are undefined bytes.
        List<long[]> runs = new ArrayList<>();
        while (cui.hasNext()) {
            CodeUnit cu = cui.next();
            long s = cu.getAddress().getOffset();
            long e = cu.getMaxAddress().getOffset();
            if (s > expect) runs.add(new long[]{expect, s - expect, 0});
            int c = 0;
            if (cu instanceof Instruction) c = 1;
            else if (cu instanceof Data) {
                String tn = ((Data) cu).getDataType().getName();
                if (!tn.startsWith("undefined")) c = 2;
            }
            runs.add(new long[]{s, e - s + 1, c});
            expect = e + 1;
        }
        if (expect < regionHi) runs.add(new long[]{expect, regionHi - expect, 0});
        for (long[] r : runs) {
            cls[(int) r[2]] += r[1];
            cov.printf("0x%x\t%d\t%d%n", r[0], r[1], r[2]);
        }
        cov.close();

        long progInsns = 0;
        InstructionIterator pai = listing.getInstructions(true);
        while (pai.hasNext()) { pai.next(); progInsns++; }

        PrintWriter sum = new PrintWriter(new FileWriter(summaryPath));
        sum.printf("program=%s program_instructions=%d%n",
            currentProgram.getName(), progInsns);
        sum.printf("seeds=%d seeded_ok=%d seeded_fail=%d%n", seeds.size(), seededOk, seededFail);
        sum.printf("fixpoint_rounds=%d fixpoint_new=%d funcs_created=%d total_funcs=%d%n",
            rounds, totalNew, funcsCreated, fm.getFunctionCount());
        sum.printf("instructions=%d%n", insnCount);
        sum.printf("bytes_undefined=%d bytes_instruction=%d bytes_data=%d region=%d%n",
            cls[0], cls[1], cls[2], regionHi - regionLo);
        sum.close();
        println("CENSUS DONE insns=" + insnCount + " undef=" + cls[0]
            + " insnBytes=" + cls[1] + " dataBytes=" + cls[2]);
    }
}
