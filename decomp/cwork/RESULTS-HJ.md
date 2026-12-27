# RESULTS-HJ — #84 sound-hold state machine characterised (§17 remainder closed)

## Method

- Packages: S865 ULTRA v1.8.0 Test 6 → Test 7 and S705 Test 5 → Test 6,
  taken from the tree's bundled files, decrypted and SHA-verified with
  `scripts/unpack_tb.py` (header + per-segment SHAs asserted; S865 T7
  CM4 `cd584350…`, S705 T6 CM4 `5981760e…` — both match the `models.ts`
  pins).
- The #84 step isolated by segment diff on both models: exactly five
  sites each (cave block, two call sites, packet-dispatch call,
  session-object constructor size). The cave range is 1,000 B of 0xFF
  in the pre-#84 build on both models — the block is entirely new code.
- Full Thumb disassembly of the block (arm-none-eabi-objdump), all
  literal pools decoded, every called helper identified from its head
  in the pre-#84 image, and an image-wide xref scan for entries into
  the block (found: only the three replaced call sites, plus internal
  calls and the timer-post literals).
- Cross-model comparison: normalised instruction streams with literal
  pools masked, plus an immediate-multiset comparison.

## Constants — claimed vs verified

| Upstream claim | Code constants | Verdict |
|---|---|---|
| Hold up to 1.75 s | tick delay 250; weighted counter W exits > 6 at +1/tick → 7 ticks | 7 × 250 = 1,750 — exact iff the stock post delay is ms |
| Silence up to 10 s | tick counter N exits > 39 → 40 ticks; W grows +0 on address-matched packet ticks | 40 × 250 = 10,000 — exact on the same unit |
| Calls/assistants exempt | start gates on current-device +0x7C = 1 / +0x7D = 1 (gate) and +0x16 bit 31 (start-hook); persistence keyed on the global state byte = 0x40 (getter 0x08221B84) | mechanism verified; the stock encodings of those bytes were not named |
| Status `0D 42` per wait | report sends vendor status 0x42, 12-byte payload {1, outcome, N, W, packet counts, both +0x7C bytes, last packet field}, only in the 0x40 state | verified |

W growth per tick: +0 (held device produced address-matched type-10
packets that tick), +1 (current device +0x7C = 1), else +4 (hold ends
on the 2nd tick). Outcome codes at report's call sites: 0, 2, 3 from
the tick; 2 (same device) / 4 (pre-emption) from the gate. Odd
outcomes arm a bounded phase-2 watch (delay 50, release above 50
ticks); outcome 1 is computed in the tick but no path delivering it
to report was traced — stated as an open micro-item in §17.5.2, not
papered over.

## Cross-model verdict

Same machine, recompiled. Pools masked, the S705 block is
instruction-identical to S865: 357/357 code lines, zero differing
lines, identical immediates. Only placement (−0x6C), literal
addresses, and the per-model stock call targets differ. The
constructor patch (object size 460 → 488) is identical in shape.

## Interaction findings

- The machine's state is a 28-byte tail appended to the AACP session
  object (its constructor is the older cave's, the one reading NVKEY
  0xFC20); stock code, built for a 460-byte object, never touches the
  tail. The machine never touches the FC20 offsets.
- Only stock-visible write: bit 30 of the held device's +0x16 flags
  word (set at start, cleared at report). An image-wide set/clear scan
  for that mask finds no other new site in T7; nothing stock-side in
  the wrapped functions or their callers tests the bit.
- All three wrappers call through to the stock originals (verdict
  0x0822254C, event 0x08216720, dispatcher 0x081FD558) — no stock path
  removed or re-argued.
- Double-connection: no link, role, pairing or NVKEY state is read or
  written; the machine exists only in ULTRA T6/T7 while the symptom is
  reported on stock and 5.2 TB builds with no cave. No plausible
  interaction — the §17.2 "same ground" flag is retired in §17.5.5.

## Adoption recommendation

CATALOGUE-ONLY, unchanged (§17.4 line updated with the new reasons).
A port has nowhere to land — our tree has no stream-takeover
arbitration — and ULTRA's form of it requires growing our session
object by ULTRA's tail layout. §17.5.6 carries the build spec and the
harness test list if the feature is ever wanted as our own build,
plus the harness lead (timer post/cancel pair as the cave's timing
primitive, the observer-shaped packet hook, the 0x40 state byte, the
hold bit and the 0x42 payload as observation points).

## Deliverables

- `docs/ultra-delta-catalogue.md`: §17.5 (layout, machine, constants,
  cross-model verdict, interaction, disposition + harness lead);
  §17.2 pointer to §17.5; §17.4 #84 line updated; named remainder
  closed for #84.
- This file. No emulator or firmware code changed.
