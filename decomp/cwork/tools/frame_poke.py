#!/usr/bin/env python3
"""frame_poke — Task EI: the frame-poke harness model.

Problem (Task EG, RESULTS-EG §2, record 0x0824e3c8): a
steering case forms state in the ORIGINAL's stack frame —
caller arguments above the entry SP and locals below it.
The runners apply a case's pokes at absolute addresses, so
the original sees the formed state. The candidate never
does: its render model (gen_band) maps every stack access
to a private C array `_frame` (2 * FRAME_PAD bytes) living
at an unrelated real-stack address, so an absolute stack
poke lands in dead window memory for the candidate. EG's
15 formed-local cases for 0x0824e3c8 were therefore
original-only evidence and were excluded from its bespoke
corpus.

Model (declared per case, like the other environment
models — call_model, env_advance, frame relativization):
a case may carry `frame_pokes`: {frame_offset: bytes},
byte offsets into the candidate's `_frame`. The offset
mapping is the render model's own: an original stack
address A corresponds to _frame offset
FRAME_PAD + (A - SP0), where SP0 is the harness entry SP
(VMA_STACK + 0x8000). `split_pokes` converts a case's
absolute stack-window pokes into this form; pokes outside
the stack window, and stack pokes whose translation falls
outside [0, 2*FRAME_PAD), keep their absolute form.

Application: for the ORIGINAL, frame_pokes are merged
back into its absolute pokes (it has no _frame). For the
CANDIDATE, they cannot be written before the run: the
candidate zeroes _frame[0, FRAME_PAD) at entry (Task CO),
which would erase them. FramePoker therefore watches the
candidate's stack writes, detects the entry zeroing — a
contiguous ascending run of FRAME_PAD zero bytes (probe
on 0x0824e3c8's candidate: 1,024 single-byte zero writes
starting at SP0 - 0x820, verified) — records the run's
base as the _frame base, and writes the pokes on the
first code hook after the run completes, i.e. before
the first body instruction executes. Offsets at or above
FRAME_PAD (caller memory, never zeroed) are written by
the same pass; the timing is uniform and harmless there.

The model is opt-in per case: runners translate only
cases that carry the `frame_pokes` key, and the directed
runners pass it to the candidate run only. A record's
adjudication entry declares its use (verify_ei.py's
FRAME_POKE_RECORDS registry lists the records whose
builders perform the conversion).
"""
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE

VMA_STACK = 0x20000000
STACK_SIZE = 0x10000
SP0 = VMA_STACK + 0x8000
FRAME_PAD = 1024
FRAME_SIZE = 2 * FRAME_PAD


def frame_offset(addr):
    """_frame offset for an original stack address, or
    None when the address is outside the modelled frame."""
    off = FRAME_PAD + (addr - SP0)
    return off if 0 <= off < FRAME_SIZE else None


def split_pokes(pokes):
    """Split absolute pokes into (frame_pokes, rest).
    Stack-window pokes fully inside the modelled frame
    become frame_pokes; everything else stays absolute."""
    frame_pokes, rest = {}, {}
    for addr, data in (pokes or {}).items():
        off = None
        if VMA_STACK <= addr < VMA_STACK + STACK_SIZE:
            off = frame_offset(addr)
            if off is not None and off + len(data) > FRAME_SIZE:
                off = None
        if off is None:
            rest[addr] = data
        else:
            frame_pokes[off] = data
    return frame_pokes, rest


def absolute_pokes(frame_pokes):
    """Inverse of split_pokes: _frame offsets back to the
    original's absolute stack addresses."""
    return {SP0 - FRAME_PAD + off: data
            for off, data in (frame_pokes or {}).items()}


class FramePoker:
    """Detects the candidate's entry zeroing of _frame
    and applies declared frame pokes immediately after
    it, before the first body instruction executes."""

    def __init__(self, frame_pokes):
        self.frame_pokes = dict(frame_pokes or {})
        self.base = None
        self.applied = False
        self._run_start = None
        self._run_next = None
        self._run_len = 0

    def install(self, uc):
        uc.hook_add(UC_HOOK_MEM_WRITE, self._on_write)
        uc.hook_add(UC_HOOK_CODE, self._on_code)

    def _on_write(self, uc, access, address, size, value, _):
        if self.base is not None or not self.frame_pokes:
            return
        if not (VMA_STACK <= address < VMA_STACK + STACK_SIZE):
            return
        if value == 0:
            if self._run_next is not None and \
                    address == self._run_next:
                self._run_next += size
                self._run_len += size
            else:
                self._run_start = address
                self._run_next = address + size
                self._run_len = size
            if self._run_len >= FRAME_PAD:
                self.base = self._run_start
        else:
            self._run_next = None
            self._run_len = 0

    def _on_code(self, uc, address, size, _):
        if self.base is None or self.applied:
            return
        for off, data in self.frame_pokes.items():
            uc.mem_write(self.base + off, data)
        self.applied = True
