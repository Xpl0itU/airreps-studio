#!/usr/bin/env python3
"""itstate_fix — Task EA item 2: the Unicorn ITSTATE-residue
guard.

ROOT CAUSE (proven on 0x082f50a0 std case 0, RESULTS-EA):
this Unicorn/QEMU build leaves a residue in the
environment's ITSTATE (CPSR IT bits) after an IT block
completes — on the proven case the value 0x12 is still
readable at every hook visit after the `itt mi` block's
arms have executed. When the translation block then exits
(a conditional branch is the natural exit), the successor
block is looked up and translated with the phantom IT
state in its key, and its first instruction is translated
as an arm of a phantom IT block: on the proven case the
unconditional `ldrb r4, [r6]` at candidate+0x9E, the
fall-through successor of a not-taken `bmi`, is silently
predicated off — no code hook fires for it, it performs
no memory read, and the copy it belongs to loses one byte
per pass. Forced TB-cache flushes do not help (fresh
retranslation reproduces it, because the lookup key itself
carries the residue); an observer-only hook reproduces it
(the PC-writing callee abstraction is not involved).

THE GUARD: architecturally, ITSTATE is nonzero only while
the next instruction is an IT-block arm. So at any code-
hook visit to an instruction that is NOT an IT arm (per
the function's own decode), a nonzero ITSTATE in CPSR is
residue by construction, and clearing the IT bits (NZCV
and everything else preserved) restores the architectural
state. Proven on the case above: clearing at the `bmi`
visit makes the dropped load execute, the source byte is
read, and the case compares equal. IT-arm visits are
never touched, so legitimate in-block state is preserved
exactly.

The guard is wired into every Unicorn runner the tranche
adjudications use (ae2_probe._run_vma, verify_dn.dn_run,
verify_dp.dn_run_cap, verify_dp.trace_run). It is a
harness correctness fix, not a per-record compare rule:
it changes execution only where the residue would
otherwise corrupt a successor block's translation. The
DY-precedent regression sweep (promoted IT-bearing
records re-verified, no verdict may change) is recorded
in RESULTS-EA.
"""
import functools

IT_MASK = (0x3 << 25) | (0x3F << 10)


@functools.lru_cache(maxsize=512)
def it_arm_addresses(code: bytes, addr: int) -> frozenset:
    """Addresses of the IT-block arms in the span starting
    at `addr`, from gen_band's own decode (verify_dz's
    it_blocks iteration). Falls back to a capstone
    sequential skipdata decode, then to the empty set
    (guard inert) if neither decode works."""
    import gen_band
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    try:
        fn = gen_band.Func(addr, len(code), md)
        addrs = sorted(fn.insns)
        idx = {a: k for k, a in enumerate(addrs)}
        arms = set()
        for a in addrs:
            i = fn.insns[a]
            if i.mnemonic.replace(".w", "") in gen_band.IT_MNS:
                n = len(i.mnemonic.replace(".w", "")) - 1
                for k in range(1, n + 1):
                    if idx[a] + k < len(addrs):
                        arms.add(addrs[idx[a] + k])
        return frozenset(arms)
    except Exception:
        pass
    try:
        md2 = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
        md2.detail = True
        md2.skipdata = True
        insns = list(md2.disasm(code, addr))
        arms = set()
        for j, i in enumerate(insns):
            if i.mnemonic.replace(".w", "") in gen_band.IT_MNS:
                n = len(i.mnemonic.replace(".w", "")) - 1
                for k in range(1, n + 1):
                    if j + k < len(insns):
                        arms.add(insns[j + k].address)
        return frozenset(arms)
    except Exception:
        return frozenset()


class ArrivalTracker:
    """Task EG: callee-abstraction re-entry guard.

    The runners abstract an external call target (a
    "callee" address) by forcing PC <- LR whenever the
    hook visits it. That is sound for a genuine call
    arrival, but a callee address can also be reached by
    fall-through or by RETURN: when an abstracted call's
    return address is itself a callee entry (a compiled
    candidate whose `bl` to callee X happens to sit at
    callee Y's address minus 4 — the layout coincidence
    proven on 0x081e80fc, RESULTS-EG), the abstraction
    fires again with the same stale LR and PC <- LR
    loops forever: the candidate "never returns" and
    the verdict is a harness artefact, not a divergence.

    The tracker records the previously executed PC; an
    in-window callee visit is a call arrival only when
    the previous instruction was a call (bl / blx) whose
    target is the visited address. Any other in-window
    arrival at a callee address executes the window's
    own instruction there. Out-of-window arrivals keep
    the established semantics (always abstracted).
    """

    def __init__(self):
        self.prev = None
        self._md = None

    def note(self, address):
        self.prev = address

    def is_call_arrival(self, uc, address):
        if self.prev is None:
            return False
        if self._md is None:
            from capstone import Cs, CS_ARCH_ARM, \
                CS_MODE_THUMB, CS_MODE_MCLASS
            md = Cs(CS_ARCH_ARM, CS_MODE_THUMB |
                    CS_MODE_MCLASS)
            md.detail = True
            self._md = md
        try:
            raw = uc.mem_read(self.prev & ~1, 4)
            insn = next(self._md.disasm(bytes(raw),
                                        self.prev & ~1))
        except Exception:
            return True  # undecodable: old behaviour
        m = insn.mnemonic.replace(".w", "")
        if m == "bl":
            return bool(insn.operands) and \
                insn.operands[0].type == 2 and \
                (insn.operands[0].imm & ~1) == address
        if m == "blx":
            if insn.operands and insn.operands[0].type == 2:
                return (insn.operands[0].imm & ~1) == address
            # register-indirect: a taken call lands on the
            # register value; a not-taken predicated call
            # falls through to prev + size.
            return address != (self.prev & ~1) + insn.size
        return False


def make_guard(code: bytes, addr: int):
    """Return guard(uc, address) for a runner's code hook,
    or None if the span has no IT blocks (guard inert —
    residue cannot arise). The guard reads CPSR only at
    in-span non-arm visits; the runners already pay a
    Python hook per instruction."""
    arms = it_arm_addresses(code, addr)
    if not arms:
        return None
    from unicorn.arm_const import UC_ARM_REG_CPSR

    def guard(uc, address):
        if address in arms:
            return
        cpsr = uc.reg_read(UC_ARM_REG_CPSR)
        if cpsr & IT_MASK:
            uc.reg_write(UC_ARM_REG_CPSR, cpsr & ~IT_MASK)

    return guard
