"""dsp_emu - groundwork for emulating the Airoha AB157x DSP0 core.

DSP0 is a Cadence Tensilica Xtensa (HiFi Mini) core. This package currently
provides:

* ``loader``     - loads the extracted DSP0 firmware segment (FOTA mover
                   segment 0) and parses the evidence-backed parts of its
                   header (vector/header area + DSP-space address table).
* ``memory_map`` - the documented-hypothesis DSP address map, with every
                   region labelled by evidence level.
* ``core``       - ``XtensaHiFiCore``: a register/state model whose
                   ``step()`` is an explicit stub. Execution is NOT
                   implemented; see docs/dsp-firmware-map.md for exactly
                   what blocks it. No fake accuracy.

Nothing in this package executes firmware code, and nothing here talks to
real hardware. It is analysis tooling only.
"""

from .loader import DspImage, load_dsp_image
from .core import XtensaHiFiCore, UnimplementedExecution

__all__ = ["DspImage", "load_dsp_image", "XtensaHiFiCore", "UnimplementedExecution"]
