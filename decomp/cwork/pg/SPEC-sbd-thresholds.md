# SPEC-sbd-thresholds — DSP-resident numeric thresholds (Task PG PF-1, deliverable c)

Status: **BLOCKED — no values extracted.** This note records the state
honestly; it contains no threshold values because none were found by a
method that can support them.

## What is known

- The thresholds' names and roles are on the rkof property surface, as
  PA stated them (SPEC-bud-openlegs §b, SPEC-events): `kAANCStrength`,
  `kAANCAtten`, `kAANCCfg`, and the CA VAD/duck structure. The values
  are DSP/AOP-resident (sbd1/sbd2 segments).
- sbd1 (unpacked offset 0x229700, len 0x182400) is an IM4M component;
  its DGST now verifies against the plain bud segment (RESULTS-PG-PF1
  §1.2, 10/10 table). sbd2 is a genuinely empty segment (DGST =
  SHA-384 of the empty string).
- Inside CTAB, sbd1's payload form is stored under the same
  substring-deduplication packing as the rest of CTAB; that packing's
  token grammar is the minimized blocker in RESULTS-PG-PF1 §3.
- The plain sbd1 segment itself is a DSP image in a second encoding
  (header `a5 00 00 14`, long zero-padded head, no readable strings,
  no Ghidra load spec). PF's aligned float32 scan of it produced
  histogram-like artefacts of encoded data, not a constants table;
  quoting any value from it would be invention (SPEC-bud-openlegs §b).

## What would unblock it

1. The CTAB token grammar (RESULTS-PG-PF1 §3) — recovers sbd1's
   stored form from CTAB, though the plain bud sbd1 already gives the
   same bytes; the real gate is (2).
2. A decode of the sbd DSP image format itself (section structure
   under the `a5 00 00 14` header), after which named constants can
   be located against the rkof property surface.

## Programme bound (standing)

Any values eventually extracted are evidence, never proposed
settings. Standing caps for programme use: ANC trim −6…+3 dB,
PassThru −6…+6 dB.
