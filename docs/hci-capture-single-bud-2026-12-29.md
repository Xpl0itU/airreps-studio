# HCI capture — single-bud repro of the double-connection bug (2026-12-29)

Structural analysis only. No link keys, passkeys or device addresses appear in
this note; peers are referred to by role (phone / bud / companion device). The
raw log was read in place and never copied into this repository.

Subject, per the maintainer's report: the **right bud, used alone** (partner
bud in the case), stock V310.1.865.8, following the repro recipe (both buds
cased, one bud out, wait through the drop and the reconnect). The maintainer
confirms the drop-and-reconnect **did** happen during this capture session.

## Capture shape

- BTSnoop v1, datalink 1002 (H4). The delivered file is **327,680 bytes
  exactly and ends mid-record**: 2,098 complete records spanning **35.160 s**
  of log, plus one partial record. The on-device log is longer; the tail
  (including the reconnect) never reached us. All times below are seconds
  relative to the first record (the phone's btsnoop wall clock is offset, so
  only relative times are used).
- The capture starts at Bluetooth power-on (host controller initialisation
  commands from t=0), so the whole session is in view from a clean state.
- Two ACL links appear:
  - A **companion device** link (connected t=2.136, phone in Peripheral role;
    SDP + RFCOMM channels only). It stays up for the entire delivered log and
    is not the bud.
  - The **bud** link, analysed below.

## The bud link

- t=3.230 — Connection Request from the bud; the phone accepts.
- t=3.390 — Role Change event: the phone takes the **Central** role.
- t=3.401 — Connection Complete (status 0). Link up.
- Profile setup completes normally and the link is stable for ~26 s:
  SDP (multiple sessions), RFCOMM (the Airoha SPP service), AVDTP signalling
  (discover / capabilities / set-configuration / open all accepted), AVCTP and
  AVCTP browsing. **No PSM 0x1001 (AACP) channel is opened on either link** —
  as in the first capture (NF), an Android host opens no AACP channel.
- t=33.660–33.733 — the **bud** initiates an orderly L2CAP teardown: an AVDTP
  CLOSE, then bud-initiated L2CAP Disconnect Requests for each of its
  channels, each answered by the phone.
- t=34.010 — **Disconnection Complete, reason 0x13 (Remote User Terminated
  Connection)**. Link lifetime: **30.609 s** (t=3.401 → 34.010).
- Initiator: **the bud**. There is no HCI Disconnect command (opcode 0x0406)
  anywhere in the 2,098 records — the host never ordered any disconnect in
  this capture — and the channel-by-channel teardown in the 0.35 s before the
  link drop is bud-initiated throughout. This is a deliberate bud-side
  teardown of a healthy link, not a link failure (no connection timeout
  0x08, no MIC failure 0x3D, no supervision event).

## The reconnect half — identified, but outside the delivered bytes

The maintainer confirms the pair completed (drop, then reconnect) during
this session. The delivered file ends 1.148 s after the Disconnection
Complete, cut mid-record at exactly 320 KiB, with no new Connection Complete
in between. The pair was therefore identified by its disconnect half
(record 1825, t=34.010, above); the reconnect, its timing and its role lie in
the untransmitted tail of the same log. The inter-connection gap is
**unmeasured** — bounded below only: the reconnect had not happened within
1.148 s of the drop in the delivered records.

## Role evidence

- Only two Role Change events exist in the whole capture, both at connection
  setup: the companion link (phone → Peripheral, t=2.096) and the bud link
  (phone → Central, t=3.390). **No Role Change event touches the bud link at
  any point before the drop**; the phone stayed Central on it throughout.
- The HCI role above is the phone↔bud link role. Whether the right bud is
  the pair's primary or secondary in the inter-bud (AWS) sense **cannot be
  established from this log** — AWS runs bud-to-bud and has no HCI-visible
  marker here — so no primary/secondary assumption is made. What the log
  does establish is that the drop was decided on the bud side, which is
  where any AWS role/partner resolution would also be decided.

## Timing discrepancy, stated plainly

The bug was originally described as "disconnect after ~1 s". This instance's
link lived **30.609 s**. Either the ~1 s figure describes other instances
(approximate, or a different trigger path), or the mechanism's timing in
single-bud use is not ~1 s. The measurement here is exact; the discrepancy
is part of the record, not smoothed over.

## Verdicts against NE's hypotheses

NE's mechanism chain and hypothesis set: `decomp/cwork/ne/INVESTIGATION-T1.md`.
(NL's parallel re-ranking/discrimination spec had not landed when this note
was written; these verdicts use the observables directly.)

- **H1 — AWS-triggered rollback on first role resolution: consistent,
  not proven.** A bud-side, orderly, full-stack teardown is exactly the
  HCI-visible signature a bud-internal release/rollback produces, and it
  happened in the single-bud condition NE's chain points at. Against
  proof: no HCI Role Change precedes the drop (an AWS handover is
  inter-bud and would not necessarily produce one, so this neither
  confirms nor refutes), the firmware log-ID sequence that is H1's real
  test (0x0603119A → 0x06030FE2 → 0x06040FA8 → 0x06041201) is not present
  in btsnoop, and the 30.609 s lifetime does not match a "~1 s after
  connect" resolution unless resolution was deferred in the single-bud
  state — which is itself undecided.
- **H2 — RHOS retry loop: weakened on timing for this instance.** The
  only ~1 s-capable in-image timer account does not fit a 30.609 s
  lifetime without stretching the retry count or the (unknown) timer
  unit by roughly an order of magnitude. Not killed: the unit is
  genuinely unknown (NE), so the loop cannot be excluded as the trigger
  of the eventual teardown — only its "~1 s" form is contradicted here.
- **H3 — partner-state flap: consistent, not proven.** Single bud,
  partner absent, the bud unilaterally tearing down a stable link after
  a quiescent interval is the shape H3 predicts. Nothing in the log
  separates H3 from H1 — at HCI level they share a signature; the
  discrimination has to come from firmware-side evidence.
- **H4 — LM dispatch mis-step: unaddressed.** Nothing at HCI level
  speaks to it. Noted only as inference: an orderly, sequenced L2CAP
  teardown is not the expected signature of a dispatch fault.
- **H5 — profile/L2CAP republication race: weakened for this instance.**
  The one visible connection's profile setup completed cleanly (SDP,
  RFCOMM, AVDTP through OPEN, AVCTP) and held stable for ~26 s before
  the teardown; there is no second visible connection to show a setup
  difference, and no AACP channel exists on this host to race.

## Scoring against NL's §6.4 discrimination spec

This capture was taken **before the §6.4 spec existed** (it follows the
earlier, simpler recipe), so it is scored where it applies and flagged
where the spec's setup was not met:

- **Item 1 (who ends it, reason): fully answered.** No host Disconnect
  command; orderly remote reason 0x13. The spec's "phone ended it"
  branch (which would kill all firmware hypotheses together) is
  excluded, as is the timeout/wedge branch (0x08/0x22 absent). The
  bud's stack closed the link deliberately — the spec's
  H1/H2/H6-state-reset shape.
- **Item 2 (drop latency): one repro only (n=1).** The single measured
  latency is **30.609 s** (Connection Complete t=3.401 → Disconnection
  Complete t=34.010), stated precisely because the spec asks for a
  **distribution across ≥3 repros, which remains open**. The single
  value also matches neither of the spec's predicted bands: not the
  tight ~1 s timer cluster (H2's form), and not the few-hundred-ms to
  ~2 s event-driven spread (H1/H6's form). One out-of-band point does
  not kill either family, but any surviving account must explain a
  ~30 s horizon in this instance.
- **Item 3 (Role Change): answered for the connect-to-drop window**
  (absent — see H6 above); only partially answered for
  drop-to-reconnect (1.148 s of delivered log, no event, reconnect
  itself unobserved).
- **Item 4 (inter-connection gap): unmeasured, one bound only.** The
  reconnect had not occurred within 1.148 s of the drop in the
  delivered records, so the spec's "sub-second, bud immediately
  connectable" branch is excluded for this instance; whether the gap
  is a few seconds (state reset) or longer (cold re-setup) is in the
  untransmitted tail.
- **Item 5 (bud identity): not yet run.** This capture is the right
  bud alone; the other-bud block (≥3 repros) and the dual-bud controls
  (item: setup) are still owed.
- **Setup caveat (spec condition not verifiable for this capture):**
  §6.4 requires the cased partner to be in another room, unable to
  form the AWS link. This capture predates the spec; the partner was
  in the closed case per the recipe, but its room placement is not on
  record, and HCI cannot show whether it woke — AWS is bud-to-bud and
  invisible in this log (no second bud link appears at the phone, which
  proves nothing about the inter-bud link). **If the cased partner did
  wake and participate silently, the single-bud condition this note
  assumes could be void.** The verdicts above are therefore conditioned
  on the maintainer's report that this was single-bud use; a spec-exact
  re-run is the way to remove the caveat.

## What remains undecided, and what would decide it
- **The reconnect**: its delay and whether its phone-link role differs —
  in the untransmitted tail of this same log. Re-sending the log without
  the 320 KiB cut (or in parts) settles the gap measurement.
- **H1 vs H3**: indistinguishable from the phone side. The deciding
  evidence is firmware-side: UART logs carrying NE's log-ID sequence in
  the seconds before a drop, or a controlled capture series.
- **Bud asymmetry**: a capture of the **left bud alone** under the same
  recipe. If the left bud does not drop, the asymmetry is itself strong
  evidence for a role/partner-state mechanism; if it drops identically,
  the mechanism is symmetric in single-bud use.
- **Control**: a both-buds capture under the same recipe (expected: no
  drop), confirming the single-bud condition is the trigger.
- **The 30.6 s vs ~1 s question**: repeat single-bud captures would show
  whether the lifetime is fixed (~30 s, suggesting a definite timer) or
  variable (suggesting a state race).
