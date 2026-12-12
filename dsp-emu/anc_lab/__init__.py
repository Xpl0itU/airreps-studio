"""anc_lab - automated ANC test lab (signal-chain model).

This lab synthesises acoustic environments procedurally, mixes them under
a constant reference music signal, and runs the mix through ANC model
variants (baseline passthrough, an ANC magnitude-response model, and
improvement variants), measuring per-octave-band and A-weighted noise
reduction with automated pass/fail assertions - including output-safety
assertions (no clipping, no overdrive, hard gain caps).

ACCURACY DISCLAIMER: this is a magnitude-response signal-chain model.
It does not execute the DSP0 firmware (see ../docs/dsp-firmware-map.md
for what blocks that), it does not model ANC phase/group delay, mic and
driver transfer functions, or ear coupling, and no variant is driven by
extracted firmware coefficients (none were honestly extractable). The
variant interface is a plain frequency->dB curve, so when the DSP
emulator executes - or when NVDM calibration payloads are decoded - a
firmware-derived curve can replace the model curves without changing
the lab.

SAFETY: all testing is file-based simulation. Nothing runs on or is
flashed to real buds. Output safety is a tested dimension because
unbounded ANC/driver gains are a real hardware-damage vector (driver
overexcursion/heating): see SAFETY CAPS in model.py.
"""
