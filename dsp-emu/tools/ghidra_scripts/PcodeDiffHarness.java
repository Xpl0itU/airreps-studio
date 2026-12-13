// PcodeDiffHarness — Ghidra P-code differential harness for Xtensa (DSP0).
//
// Runs ONE function of the currently-open program's language under
// ghidra.pcode.emu.PcodeEmulator (concrete bytes), starting just before its
// ENTRY instruction, simulated as if reached by a windowed CALLn from a
// virtual caller, and stops when control returns to a sentinel address.
// External callees can be stubbed: when the PC reaches a stub address the
// harness records the (caller-window) argument registers, writes a canned
// return value into the register the callee's RETW would have rotated it
// into, and resumes at the return address taken from the call's return
// register. Final logical registers a0-a15, selected SRs and selected
// memory ranges are written as JSON.
//
// Window-userop handling (the key question for Xtensa): the SLEIGH spec
// declares swap4/8/12, restore4/8/12, rotateRegWindow and restoreRegWindow
// as CALLOTHER pcodeops with NO p-code body; the cspec only gives the
// decompiler callotherfixup p-code for swap*/restore*, none for the
// rotate/restore pair. Ghidra ships implementations in
// ghidra.program.emulation.XtensaEmulateInstructionStateModifier (wired
// via the pspec property emulateInstructionStateModifierClass), written
// for the OLD ghidra.pcode.emulate.Emulate CALLOTHER convention, where
// evaluate() receives the full input array INCLUDING the userop-id
// constant at index 0: RotateRegWindow requires inputs.length == 2
// ([id, callinc]) and RestoreRegWindow requires inputs.length == 1
// ([id]). The NEW PcodeEmulator framework strips input 0 before
// dispatch (PcodeUseropDefinition.execute default method:
// subList(1, numInputs)), and ModifiedPcodeThread's glue passes the
// stripped list straight to evaluate(). Net effect in Ghidra 11.4.2:
// PcodeEmulator CANNOT execute an Xtensa ENTRY — the first test run of
// this harness died with "PcodeExecutionException: rotateRegWindow:
// missing required CALLINC input" at step 0 (and RETW would die with
// "restoreRegWindow: unexpected input varnodes"). Shadowing the
// modifier's definitions is also impossible: PcodeUseropLibrary.compose
// throws on duplicate userop names. This harness therefore bypasses
// ModifiedPcodeThread entirely: it builds an AbstractPcodeMachine whose
// threads are plain DefaultPcodeThread, and supplies its own userop
// library (XtensaWindowLibrary below) implementing rotateRegWindow /
// restoreRegWindow with the modifier's exact semantics (stash caller
// a0..a(4*inc-1); rotate a(4*inc)..a15 down on ENTRY; on RETW rotate
// back up and restore the stash; CALLINC taken from the ENTRY input /
// from a0's top two bits respectively), swap*/restore* as NOPs (their
// effect is modelled by the rotate pair, exactly as in the modifier),
// and the barrier/cache userops as NOPs.
//
// Register convention (documented, caller-window / physical-at-entry):
//   The spec's reg.* values and caller_sp are the register values in the
//   CALLER's window, i.e. the state immediately before the function's
//   ENTRY executes. With callinc = n (2 for the usual CALLX8):
//     - argument k (callee a2+k) is supplied in caller a(2 + 4n + k)
//       (for CALLX8: a10, a11, a12, ...),
//     - caller_sp is supplied in a1 (Ghidra's ENTRY p-code captures a1
//       before rotateRegWindow and sets callee a1 = a1 - frame size),
//     - the harness writes the return-address register a(4n) itself:
//       (sentinel & 0x0fffffff) | (n << 30), exactly as CALLn's RetN
//       operand encodes it, and sets PS.CALLINC (PS bits 12..13) = n
//       plus PS.WOE (bit 14). RETW therefore returns to `sentinel`,
//       where the harness stops before executing anything.
//   Stubbed callees are intercepted BEFORE their (nonexistent) ENTRY
//   could rotate the window, so at a stub hit the argument registers are
//   read in the caller's window (a(2+4n).., n from the return register's
//   top two bits) and the canned return value is written to a(2+4n) —
//   the register RETW's restoreRegWindow would have placed callee a2
//   into. No stash is pushed for a stub, matching the fact that no
//   ENTRY ran.
//
// Spec file (args[0]): line-based key=value, '#' comments.
//   image=<path to flat binary loaded at ram base 0>
//   function=0x2B0D8
//   callinc=2                (default 2)
//   sentinel=0x0BADF00D      (default)
//   caller_sp=0x84300000     (sets a1)
//   reg.a10=0x3              (any a0..a15, caller window; applied before
//                             the harness forces a1/return-reg/PS)
//   reg.PS=...               (other named registers may also be set)
//   mem.0x8428F26C=0x1       (32-bit LE store; mem8./mem16./mem64. too)
//   membytes.0x9000=deadbeef (raw bytes, hex)
//   stub.0x0806DBF8=0x12345678   (address = canned return value)
//   dump=0x8428F200:64,0x84300000:32   (address:length pairs)
//   max_steps=100000
// Output JSON is written to args[1].
import ghidra.app.script.GhidraScript;
import ghidra.pcode.emu.AbstractPcodeMachine;
import ghidra.pcode.emu.DefaultPcodeThread;
import ghidra.pcode.emu.PcodeThread;
import ghidra.pcode.exec.*;
import ghidra.pcode.exec.PcodeExecutorStatePiece.Reason;
import ghidra.pcode.utils.Utils;
import ghidra.program.model.address.*;
import ghidra.program.model.lang.*;
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class PcodeDiffHarness extends GhidraScript {

    /** A concrete-bytes machine with plain (unmodified) threads, so the
     *  broken Xtensa state-modifier glue is never composed in. Mirrors
     *  PcodeEmulator's factories except for the thread class. */
    public static class HarnessMachine extends AbstractPcodeMachine<byte[]> {
        private XtensaWindowLibrary lib;
        public HarnessMachine(Language lang) { super(lang); }
        @Override protected PcodeArithmetic<byte[]> createArithmetic() {
            return BytesPcodeArithmetic.forLanguage(getLanguage());
        }
        @Override protected PcodeUseropLibrary<byte[]> createUseropLibrary() {
            // Lazily built: AbstractPcodeMachine's constructor calls this
            // before any subclass field initialisers have run.
            if (lib == null) lib = new XtensaWindowLibrary(getLanguage());
            return lib;
        }
        @Override protected PcodeExecutorState<byte[]> createSharedState() {
            return new BytesPcodeExecutorState(getLanguage());
        }
        @Override protected PcodeExecutorState<byte[]> createLocalState(PcodeThread<byte[]> thread) {
            return new BytesPcodeExecutorState(getLanguage());
        }
        @Override protected DefaultPcodeThread<byte[]> createThread(String name) {
            return new DefaultPcodeThread<>(name, this);
        }
    }

    /** Xtensa userop implementations for the P-code emulator.
     *  rotateRegWindow / restoreRegWindow port the semantics of
     *  XtensaEmulateInstructionStateModifier to the new framework's
     *  stripped-input convention; swap/restore (CALLn side) and the
     *  barrier/cache ops are NOPs. */
    public static class XtensaWindowLibrary extends AnnotatedPcodeUseropLibrary<byte[]> {
        private final boolean be;
        private final AddressSpace regSpace;
        private final long aBase;
        private final Deque<long[]> stash = new ArrayDeque<>();
        private final Deque<Integer> stashInc = new ArrayDeque<>();

        public XtensaWindowLibrary(Language lang) {
            this.be = lang.isBigEndian();
            Register a0 = lang.getRegister("a0");
            this.regSpace = a0.getAddress().getAddressSpace();
            this.aBase = a0.getAddress().getOffset();
        }
        private long getA(PcodeExecutorState<byte[]> st, int i) {
            return Utils.bytesToLong(st.getVar(regSpace, aBase + 4L * i, 4, true, Reason.INSPECT), 4, be);
        }
        private void setA(PcodeExecutorState<byte[]> st, int i, long v) {
            st.setVar(regSpace, aBase + 4L * i, 4, true, Utils.longToBytes(v, 4, be));
        }

        @PcodeUserop public void rotateRegWindow(@OpState PcodeExecutorState<byte[]> st, byte[] callincBytes) {
            int callinc = (int) Utils.bytesToLong(callincBytes, callincBytes.length, be);
            if (callinc == 0) return;
            if (callinc < 0 || callinc > 3)
                throw new IllegalStateException("rotateRegWindow: invalid CALLINC " + callinc);
            int count = callinc << 2;
            long[] saved = new long[count];
            for (int i = 0; i < count; i++) saved[i] = getA(st, i);
            stash.push(saved); stashInc.push(callinc);
            for (int i = 0; i < 16 - count; i++) setA(st, i, getA(st, i + count));
        }

        @PcodeUserop public void restoreRegWindow(@OpState PcodeExecutorState<byte[]> st) {
            int callinc = (int) (getA(st, 0) >>> 30) & 0x3;
            if (callinc == 0) return;
            if (stash.isEmpty())
                throw new IllegalStateException("restoreRegWindow: window stash is empty");
            if (stashInc.peek() != callinc)
                throw new IllegalStateException("restoreRegWindow: a0 CALLINC (" + callinc
                    + ") != last ENTRY CALLINC (" + stashInc.peek() + ")");
            int count = callinc << 2;
            for (int i = 0; i < 16 - count; i++) setA(st, i + count, getA(st, i));
            long[] saved = stash.pop(); stashInc.pop();
            for (int i = 0; i < saved.length; i++) setA(st, i, saved[i]);
        }

        @PcodeUserop public void swap4() { }
        @PcodeUserop public void swap8() { }
        @PcodeUserop public void swap12() { }
        @PcodeUserop public void restore4() { }
        @PcodeUserop public void restore8() { }
        @PcodeUserop public void restore12() { }
        @PcodeUserop public void memw() { }
        @PcodeUserop public void dsync() { }
        @PcodeUserop public void esync() { }
        @PcodeUserop public void rsync() { }
        @PcodeUserop public void isync() { }
        @PcodeUserop public void extw() { }
        @PcodeUserop public void waiti(byte[] level) { }
        @PcodeUserop public void dhi(byte[] addr) { }
        @PcodeUserop public void dhu(byte[] addr) { }
        @PcodeUserop public void dhwb(byte[] addr) { }
        @PcodeUserop public void dhwbi(byte[] addr) { }
        @PcodeUserop public void dii(byte[] addr) { }
        @PcodeUserop public void diu(byte[] addr) { }
        @PcodeUserop public void diwb(byte[] addr) { }
        @PcodeUserop public void diwbi(byte[] addr) { }
        @PcodeUserop public void dpfl(byte[] addr) { }
        @PcodeUserop public void dpfr(byte[] addr) { }
        @PcodeUserop public void dpfro(byte[] addr) { }
        @PcodeUserop public void dpfw(byte[] addr) { }
        @PcodeUserop public void dpfwo(byte[] addr) { }
        @PcodeUserop public void ihi(byte[] addr) { }
        @PcodeUserop public void ihu(byte[] addr) { }
        @PcodeUserop public void iii(byte[] addr) { }
        @PcodeUserop public void iiu(byte[] addr) { }
        @PcodeUserop public void ill(byte[] addr) { }
        @PcodeUserop public void ipf(byte[] addr) { }
        @PcodeUserop public void ipfl(byte[] addr) { }
        @PcodeUserop public void lict(byte[] addr) { }
        @PcodeUserop public void licw(byte[] addr) { }
        @PcodeUserop public void ldct(byte[] addr) { }
        @PcodeUserop public void sict(byte[] addr) { }
        @PcodeUserop public void sicw(byte[] addr) { }
        @PcodeUserop public void sdct(byte[] addr) { }
        @PcodeUserop public void excw() { }
        @PcodeUserop public void simcall(byte[] n) { }
    }

    static long parseNum(String s) {
        s = s.trim();
        if (s.startsWith("0x") || s.startsWith("0X")) return Long.parseUnsignedLong(s.substring(2), 16);
        return Long.parseLong(s);
    }

    static String hex(long v) { return String.format("0x%08x", v & 0xffffffffL); }

    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) throw new IllegalArgumentException("usage: PcodeDiffHarness <spec> <out.json>");
        Map<String, String> spec = new LinkedHashMap<>();
        List<String[]> memWrites = new ArrayList<>();   // kind, addr, value/hexbytes
        Map<Long, Long> stubs = new LinkedHashMap<>();
        Map<String, Long> initRegs = new LinkedHashMap<>();
        for (String line : Files.readAllLines(Path.of(args[0]))) {
            line = line.trim();
            if (line.isEmpty() || line.startsWith("#")) continue;
            int eq = line.indexOf('=');
            String k = line.substring(0, eq).trim(), v = line.substring(eq + 1).trim();
            if (k.startsWith("reg.")) initRegs.put(k.substring(4), parseNum(v));
            else if (k.startsWith("stub.")) stubs.put(parseNum(k.substring(5)), parseNum(v));
            else if (k.startsWith("mem.") || k.startsWith("mem8.") || k.startsWith("mem16.")
                    || k.startsWith("mem64.") || k.startsWith("membytes."))
                memWrites.add(new String[]{k.substring(0, k.indexOf('.')),
                    k.substring(k.indexOf('.') + 1), v});
            else spec.put(k, v);
        }
        long funcAddr = parseNum(spec.get("function"));
        int callinc = (int) parseNum(spec.getOrDefault("callinc", "2"));
        long sentinel = parseNum(spec.getOrDefault("sentinel", "0x0BADF00D"));
        long maxSteps = parseNum(spec.getOrDefault("max_steps", "100000"));

        Language lang = currentProgram.getLanguage();
        boolean be = lang.isBigEndian();
        AddressSpace ram = lang.getDefaultSpace();
        Address entry = ram.getAddress(funcAddr);
        Address sentinelAddr = ram.getAddress(sentinel);

        HarnessMachine emu = new HarnessMachine(lang);
        // Load the flat image at ram base 0 into shared (memory) state.
        byte[] image = Files.readAllBytes(Path.of(spec.get("image")));
        PcodeExecutorState<byte[]> shared = emu.getSharedState();
        for (int off = 0; off < image.length; off += 8192) {
            int n = Math.min(8192, image.length - off);
            shared.setVar(ram, off, n, true, Arrays.copyOfRange(image, off, off + n));
        }
        PcodeThread<byte[]> thread = emu.newThread();
        PcodeExecutorState<byte[]> state = thread.getState();

        // Initial memory writes (spec order, after image load).
        for (String[] w : memWrites) {
            long a = parseNum(w[1]);
            switch (w[0]) {
                case "mem" -> state.setVar(ram, a, 4, true, Utils.longToBytes(parseNum(w[2]), 4, be));
                case "mem8" -> state.setVar(ram, a, 1, true, Utils.longToBytes(parseNum(w[2]), 1, be));
                case "mem16" -> state.setVar(ram, a, 2, true, Utils.longToBytes(parseNum(w[2]), 2, be));
                case "mem64" -> state.setVar(ram, a, 8, true, Utils.longToBytes(parseNum(w[2]), 8, be));
                case "membytes" -> {
                    String h = w[2].replace(" ", "");
                    byte[] b = new byte[h.length() / 2];
                    for (int i = 0; i < b.length; i++)
                        b[i] = (byte) Integer.parseInt(h.substring(2 * i, 2 * i + 2), 16);
                    state.setVar(ram, a, b.length, true, b);
                }
                default -> throw new IllegalArgumentException("bad mem kind " + w[0]);
            }
        }
        // Caller-window registers from the spec.
        for (Map.Entry<String, Long> e : initRegs.entrySet()) {
            Register r = lang.getRegister(e.getKey());
            if (r == null) throw new IllegalArgumentException("no register " + e.getKey());
            state.setVar(r, Utils.longToBytes(e.getValue(), r.getMinimumByteSize(), be));
        }
        if (spec.containsKey("caller_sp"))
            state.setVar(lang.getRegister("a1"),
                Utils.longToBytes(parseNum(spec.get("caller_sp")), 4, be));
        // Return-address register + PS.CALLINC, as a CALLn would leave them.
        String retRegName = "a" + (4 * callinc);
        long retRegVal = (sentinel & 0x0fffffffL) | ((long) callinc << 30);
        state.setVar(lang.getRegister(retRegName), Utils.longToBytes(retRegVal, 4, be));
        long ps = ((long) callinc << 12) | (1L << 14); // CALLINC + WOE
        if (initRegs.containsKey("PS")) ps = initRegs.get("PS");
        state.setVar(lang.getRegister("PS"), Utils.longToBytes(ps, 4, be));
        state.setVar(lang.getRegister("pc"), Utils.longToBytes(funcAddr, 4, be));
        thread.overrideContextWithDefault();
        thread.reInitialize();

        // Run: step instruction by instruction, intercepting stubs and
        // the sentinel before executing anything at those addresses.
        List<String> stubHits = new ArrayList<>();
        List<String> trace = new ArrayList<>();
        String termination = "step_limit";
        String error = null;
        long steps = 0;
        try {
            while (steps < maxSteps) {
                Address pc = thread.getCounter();
                long pcv = pc.getOffset();
                if (pcv == sentinel) { termination = "sentinel"; break; }
                if (stubs.containsKey(pcv)) {
                    Register a0reg = lang.getRegister("a0");
                    long base = a0reg.getAddress().getOffset();
                    AddressSpace regSpace = a0reg.getAddress().getAddressSpace();
                    // Return register for this call: a(4*inc), inc from its top bits.
                    // We do not know inc yet; find it from a8 first (callx8 is the
                    // norm in this image), then generalise via any a(4k).
                    long retVal = 0; int inc = -1;
                    for (int k = 1; k <= 3; k++) {
                        long v = Utils.bytesToLong(state.getVar(regSpace,
                            base + 16L * k, 4, true, Reason.INSPECT), 4, be);
                        if ((int) (v >>> 30) == k) { retVal = v; inc = k; break; }
                    }
                    if (inc < 0) throw new IllegalStateException(
                        "stub hit at " + hex(pcv) + " but no a4/a8/a12 holds a CALLn return address");
                    int argBase = 2 + 4 * inc;
                    long arg0 = Utils.bytesToLong(state.getVar(regSpace, base + 4L * argBase, 4, true, Reason.INSPECT), 4, be);
                    long arg1 = Utils.bytesToLong(state.getVar(regSpace, base + 4L * (argBase + 1), 4, true, Reason.INSPECT), 4, be);
                    long canned = stubs.get(pcv);
                    state.setVar(regSpace, base + 4L * argBase, 4, true, Utils.longToBytes(canned, 4, be));
                    long retAddr = (retVal & 0x3fffffffL) | (pcv & 0xc0000000L);
                    stubHits.add(String.format(
                        "{\"target\": \"%s\", \"callinc\": %d, \"arg0_a%d\": \"%s\", \"arg1_a%d\": \"%s\", \"return_value\": \"%s\", \"return_to\": \"%s\"}",
                        hex(pcv), inc, argBase, hex(arg0), argBase + 1, hex(arg1), hex(canned), hex(retAddr)));
                    // overrideCounter also syncs the pc register.
                    thread.overrideCounter(ram.getAddress(retAddr));
                    continue;
                }
                if (trace.size() < 100000) trace.add(hex(pcv));
                thread.stepInstruction();
                steps++;
            }
        } catch (Throwable t) {
            termination = "exception";
            error = t.getClass().getName() + ": " + t.getMessage();
        }

        // Dump final state as JSON.
        StringBuilder sb = new StringBuilder();
        sb.append("{\n");
        sb.append("  \"function\": \"").append(hex(funcAddr)).append("\",\n");
        sb.append("  \"callinc\": ").append(callinc).append(",\n");
        sb.append("  \"termination\": \"").append(termination).append("\",\n");
        if (error != null) sb.append("  \"error\": \"").append(error.replace("\\", "\\\\").replace("\"", "\\\"")).append("\",\n");
        sb.append("  \"steps\": ").append(steps).append(",\n");
        sb.append("  \"final_pc\": \"").append(hex(thread.getCounter().getOffset())).append("\",\n");
        sb.append("  \"stub_hits\": [").append(String.join(", ", stubHits)).append("],\n");
        sb.append("  \"registers\": {");
        List<String> regs = new ArrayList<>();
        for (int i = 0; i < 16; i++) {
            Register r = lang.getRegister("a" + i);
            long v = Utils.bytesToLong(state.getVar(r, Reason.INSPECT), 4, be);
            regs.add("\"a" + i + "\": \"" + hex(v) + "\"");
        }
        sb.append(String.join(", ", regs)).append("},\n");
        sb.append("  \"srs\": {");
        List<String> srs = new ArrayList<>();
        for (String name : new String[]{"SAR", "LBEG", "LEND", "LCOUNT", "PS", "WindowBase", "WindowStart"}) {
            Register r = lang.getRegister(name);
            if (r == null) { srs.add("\"" + name + "\": null"); continue; }
            long v = Utils.bytesToLong(state.getVar(r, Reason.INSPECT), r.getMinimumByteSize(), be);
            srs.add("\"" + name + "\": \"" + hex(v) + "\"");
        }
        sb.append(String.join(", ", srs)).append("},\n");
        sb.append("  \"memory\": [");
        List<String> dumps = new ArrayList<>();
        if (spec.containsKey("dump")) {
            for (String part : spec.get("dump").split(",")) {
                String[] av = part.trim().split(":");
                long a = parseNum(av[0]); int n = (int) parseNum(av[1]);
                byte[] b = state.getVar(ram, a, n, true, Reason.INSPECT);
                StringBuilder hb = new StringBuilder();
                for (byte x : b) hb.append(String.format("%02x", x));
                dumps.add("{\"addr\": \"" + hex(a) + "\", \"length\": " + n + ", \"bytes\": \"" + hb + "\"}");
            }
        }
        sb.append(String.join(", ", dumps)).append("],\n");
        sb.append("  \"trace\": [");
        List<String> tq = new ArrayList<>();
        for (String t : trace) tq.add("\"" + t + "\"");
        sb.append(String.join(", ", tq)).append("]\n}\n");
        Files.writeString(Path.of(args[1]), sb.toString());
        println("PCODE-DIFF function=" + hex(funcAddr) + " termination=" + termination
            + " steps=" + steps + " stubHits=" + stubHits.size()
            + (error != null ? " error=" + error : ""));
    }
}
