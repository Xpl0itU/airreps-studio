"""Xtensa HiFi Mini (DSP0) core model - explicit execution stub.

The state model below reflects the documented Xtensa architecture that
the DSP0 firmware itself evidences (windowed register file: the image is
full of `entry`/`retw` windowed-ABI instructions; HiFi boolean/vector
registers: `andb b4, b5, b15` decodes in the image). It exists so that
loader/IPC work has a state container to attach to.

``step()`` raises :class:`UnimplementedExecution`. That is a deliberate,
honest stub, for the reasons documented in docs/dsp-firmware-map.md:

1. The DSP image's load map is not proven: the header section table's
   semantics are not yet decoded, so we cannot place code/data at the
   addresses the firmware expects.
2. DSP0 does not run standalone: the CM4 boots it, loads it (the header
   table is consumed by a loader we have not traced), and talks to it
   over CCNI mailboxes and shared sysram. None of that IPC surface is
   modelled yet.
3. The ANC/audio path needs peripheral models (codec, mic/speaker
   front-ends, timers) whose DSP-side MMIO is undocumented.
4. HiFi Mini DSP instructions (the `ee.*`/AE register file operations
   that do the actual ANC filtering) are a large, specialised subset;
   a partial interpreter that silently mis-executes them would be
   worse than no interpreter.

When these are addressed, execution lands here; the ANC test lab
(anc_lab) is designed to swap its magnitude-response model for this
core's real output at that point.

UPDATE (Route E, phase 1): execution has landed — in the integrated
emulator's TypeScript Xtensa interpreter (emulator/xtensa.ts), not
here. The census proved blocker 4 empty (zero AE instructions in the
firmware), and blockers 1–2 were resolved by the firmware-map and
CCNI boundary work. This Python stub is kept as the loader/state
reference; see dsp-emu/docs/xtensa-execution.md.
"""


class UnimplementedExecution(RuntimeError):
    pass


class XtensaHiFiCore:
    # Windowed register file: 64 physical AR registers, 16 visible.
    PHYS_AR = 64
    # HiFi AE (audio engine) register state is intentionally not sized:
    # its exact file organisation on this core variant is not proven
    # from the image. Placeholder only.
    AE_STATE_BYTES = 0

    def __init__(self, image=None):
        self.image = image
        self.ar = [0] * self.PHYS_AR      # physical register file
        self.window_base = 0              # WINDOWBASE
        self.window_start = 0b1           # WINDOWSTART
        self.pc = 0                       # set by reset() from image evidence
        self.ps = 0                       # processor state (WOE bit etc.)
        self.ccount = 0                   # cycle counter (not modelled)
        self.halted = True
        self.reset_vector = None          # unknown until header is decoded

    def reset(self):
        """Reset state. The reset PC cannot be filled in honestly yet:
        the DSP reset vector is selected by the CM4-side boot flow and
        the image header semantics are unproven, so this records None
        instead of guessing an address."""
        self.ar = [0] * self.PHYS_AR
        self.window_base = 0
        self.window_start = 0b1
        self.pc = 0
        self.halted = True
        self.reset_vector = None

    def step(self):
        raise UnimplementedExecution(
            "DSP0 execution is not implemented: load map unproven, "
            "CM4<->DSP CCNI/sysram IPC unmodelled, audio peripheral MMIO "
            "undocumented, HiFi AE instruction subset not implemented. "
            "See docs/dsp-firmware-map.md."
        )

    def run(self, cycles: int):
        self.step()
