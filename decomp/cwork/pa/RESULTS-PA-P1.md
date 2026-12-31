# RESULTS-PA-P1 — Phase 1 index: deep analysis with current tooling

Date: 2026-12-31. Coordinator PA. Local analysis only; Apple material never
left this box; specifications only — no Apple code, bytes, coefficients or
assets appear in any note.

## Method correction (both rkof workers, independently)

The first pass assumed `rkof` embeds Mach-O 32-bit images. Full scan: **no
valid Mach-O header exists in any Pro 3 FTAB segment** (the one MH32 magic
inside rkof disassembles as Thumb-2 code around it). `rkof` is one flat
Thumb-2 image with **VA ≡ file offset** (proven across 7,287 literal-pool
references: stored string pointers equal file offsets). The leg that ran
was the sanctioned fallback: strings + literal-pool xrefs + targeted
Capstone Thumb-2 disassembly. Ghidra 11.4.2 headless did import rkof
(BinaryLoader, base 0, ARM:LE:32:Cortex) and auto-analyse, but its
decompile post-script produced no output in ~25 min under host contention
and was terminated; **no claim in any note depends on Ghidra output**.
The Ghidra raw-import/decompile pass remains an open leg (named in the
specs). `sbd1` is **not Ghidra-loadable at all** ("No load spec found" —
Apple Kessel DSP, no processor module); format/structure analysis
substituted, claims labelled accordingly.

Evidence grades used in the notes: string/property-surface grade
(rkof claims, unless a call path was decoded), decoded-call-path grade
(where disassembly follows a function end to end), format grade (sbd1,
AUxx, L*).

## Notes

| Note | Subsystem | Headline |
|---|---|---|
| `SPEC-connection-pairing.md` | ULLA/BTS link machines, disconnect reasons, buddy watchdog, pairing NVM, Secure Pairing | BTS state table (rkof 0x24d93f): POST_CONNECT_BUSY and SETTING_ROLE are separate, late states — role adoption sits after the busy window and policy enforcement. ULLA (17 states, ~45 events) parks every peer action in a named WAIT_*_RESP state; a response-wait timeout logs the full state vector incl. isPrimary. 15 role-qualified disconnect reason codes. Pairing NVM temp→commit fully specified (typed flush gate, byte-sum checksum, dual 32-byte load checksums, per-entity temp slots, ClearTemp leaves committed intact). NR verdict: Apple **validates** NR's predicate and is stronger (gates on the current exchange, not a sticky byte); two unadopted extensions named. |
| `SPEC-power.md` | rkos/apmu power + scheduling | Global posture states (Awake/Busy/Polling/Panic), sleep/wake by registration, logged SLEEP transitions, scheduled wake, wake-cause recording (BT_WAKE). APMU internals not determinable from strings — stated. Six FreeRTOS/CM4 mapping ideas, each tied to an address. |
| `SPEC-volume.md` | volume_manager, loudness EQ, AVRCP coherence | `Set Stream Volume` is an internal audio-graph command only (handler 0x12dfe0; gain application = stream, dB, optional timestamp, ramp ms); **no AACP registration points at it — the LibrePods C2 rescope is confirmed from code evidence**. Single gain authority (property group 0x253aed); AVRCP dual role confirmed; conflict = last request wins, applied ramped + timestamped. Loudness EQ = step-indexed table (`kLoudnessEQGainStep` indexes `kLoudnessEQCoefficients`; DSP-side update). Adaptive Volume is Pro 3-only in 9B47, driven by raw + smoothed eardrum SPL. |
| `SPEC-events.md` | conversation awareness, in-ear/wear | CA = own-voice VAD score vs downlink signal → downlink duck (dB) + optional source pause; **no ANC-mode change**. Wear decision function 0xdf3d0 fully decoded: multi-channel gated (ch44/45/46 gate trust in ch47, fallback ch4c), committed **edge-triggered only**, read from one place — flagged as hypothesis (not finding) for TB's unproven insertion→teardown hop. |
| `SPEC-anc.md` | anc_manager, AutoANC, AUxx/L* parameterisation | AP↔DSP property dictionary is the contract; FF/FB split lives inside the DSP graph. Mode changes arbitrated against pending audio callbacks. AutoANC = two-scalar overlay (kAANCStrength/kAANCAtten) on ANC, not a peer mode; cadence = cancellable periodic task, **no numeric period in evidence, none invented**. Tuning addressed by (Type, Id, Len) triples, delivered whole, atomically replaced; AUxx 40-byte header fully parsed (7 of 9 common payloads byte-identical Pro 2↔Pro 3); L* sets = per-feature role-indexed packages pinned by the lpda SHA-256 manifest. Transfer map T1–T8, every item safety-cap-checked. |

Raw evidence (string dumps, xref tables, disassembly listings, scripts,
Ghidra log) lives with the worker shards under
`~/workspace/airreps/pa-scratch/p1a|p1b|p1c/` and is referenced from each
note.

## Open legs carried into Phase 2 (named, not hidden)

1. Ghidra decompile pass over rkof (import works; decompile output never
   landed under contention).
2. Watchdog period value + expiry consequence; wait-resp-timeout
   post-log flow (desynced by its literal pool).
3. CA / Adaptive Volume numeric thresholds and timing (DSP/AOP-resident,
   unreachable from the rkof surface).
4. APMU internals; sbd1 code-level behaviour (no loader exists).
5. Disconnect-reason persistence (log-only found; negative not proven).
