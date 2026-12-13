# dsp-emu — AB157x DSP0 emulation groundwork + ANC test lab

Two parts:

1. **DSP firmware groundwork** (`dsp_emu/`, `docs/`, `tools/`) — the
   DSP0 (Cadence HiFi Mini) firmware of the AB157x has been identified
   and extracted: it is FOTA mover segment 0, previously mislabelled
   "bootloader". It contains a main Xtensa DSP image plus **eleven
   embedded ELF loadable modules** (audio libraries). A loader and an
   explicitly-stubbed core state model are provided. Full evidence:
   [docs/dsp-firmware-map.md](docs/dsp-firmware-map.md).

2. **Automated ANC test lab** (`anc_lab/`) — a runnable signal-chain
   test suite: 15 procedurally synthesised environments × 4 variants
   (baseline ANC-off, ANC model, two improvement variants), with
   per-octave-band and A-weighted metrics and automated assertions,
   including output-safety assertions. Latest run: **129/129 assertions
   passed**; outputs in `~/workspace/airreps/anc-test-output/`
   (`results.md`, `results.json`, before/after WAVs for street,
   airplane, café and train).

## Run the ANC lab (single command)

```sh
cd dsp-emu
python3 -m anc_lab.run_all            # writes to ~/workspace/airreps/anc-test-output
python3 -m anc_lab.run_all /some/dir  # or choose an output dir
```

Requires only numpy + scipy. Exit code is non-zero if any assertion
fails. The DSP scaffold self-test is `python3 -m dsp_emu.selftest`.

## Accuracy disclaimer — read before quoting any number

The ANC lab is a **magnitude-response signal-chain model**. It does
**not** execute the DSP0 firmware. (DSP execution itself has since
landed in the integrated emulator — the Route E Xtensa interpreter in
`emulator/xtensa.ts`; see
[docs/xtensa-execution.md](docs/xtensa-execution.md). The lab remains
a model: it is not driven by the interpreter.) The Python core in
`dsp_emu/core.py` is an honest stub; the firmware map doc lists what
originally blocked execution (unproven load map, unmodelled CM4↔DSP
CCNI/sysram IPC, undocumented audio peripheral MMIO, and the HiFi AE
instruction subset — the census later proved the AE subset is empty). It does not
model ANC phase/group delay, microphone/driver transfer functions, or
ear coupling. **No lab variant is driven by extracted firmware
coefficients**: the shipping ANC is adaptive (`anc_control.c` computes
FIR/IIR gains at runtime) and no static ANC coefficient table was
honestly extractable from the image — the one EQ table found (in a
voice-processing DSO) is call-audio data, not ANC data. All variants
are labelled models.

Swap-in design: a lab "variant" is just a frequency→dB curve plus
optional music-path EQ. When the DSP emulator executes, or if the
NVDM calibration payloads are decoded, a firmware-derived curve (or a
recorded per-environment transfer from the real DSP path) drops into
`anc_lab/model.py` without changing environments, metrics or
assertions.

## Safety — why the caps exist

All testing here is **signal-chain simulation on files**. Nothing runs
on, and nothing is flashed to, real buds — per the maintainer's
standing safety rule, hardware work additionally requires the full
verification chain (byte-diff audit against stock, recomputed
header/segment SHA-256, model/chip match, dual-bud integrity checks,
verified stock rollback package).

Output safety is a **tested dimension** of the lab, not an assumption,
because unbounded ANC/driver gains are a real hardware-damage vector:
excess boost can overdrive the driver (overexcursion, voice-coil
heating) and an ANC loop with gain in the wrong place can pump energy
instead of cancelling it. The lab therefore enforces, in
`anc_lab/model.py`:

* `MAX_BAND_BOOST_DB = +3 dB` — no variant may boost any band of any
  path beyond this; ANC curves are attenuation-only (≤ 0 dB) by
  construction, and the PEQ improvement preset is clamped to the cap.
* `OUTPUT_CEILING_DBFS = −0.3 dBFS` — every rendered mix is
  gain-staged (down only) so its peak cannot exceed the ceiling;
  sustained output above 0 dBFS is impossible after staging.
* Assertion **A3** verifies, for every environment × variant mix:
  peak ≤ ceiling, RMS ≤ 0 dBFS, and **zero clipped samples** in the
  int16 render. Assertions A4 verify the curve caps themselves; A2
  verifies ANC never amplifies any octave band by more than 1 dB.

Any future variant — model or firmware-derived — that cannot pass
A2/A3/A4 does not ship, in the lab or anywhere else.

## Layout

```
dsp-emu/
  README.md                  this file
  docs/dsp-firmware-map.md   DSP0 identification, layout, ELF DSO inventory, blockers
  tools/extract_dsp.py       extract segment 0 (the DSP0 image) from unpacked raws
  tools/extract_dsp_elfs.py  extract + inventory the 11 embedded ELF DSOs
  dsp_emu/                   loader, memory map (evidence-tagged), core stub, selftest
  anc_lab/                   environments.py (15 recipes), model.py (curves+caps),
                             run_all.py (suite runner + assertions)
```
