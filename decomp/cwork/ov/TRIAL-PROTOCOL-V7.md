# Hardware trial protocol: .CUSTOM v7 (Artefact A) on the maintainer's pair

## 1. Purpose and status

This document describes a single hardware trial of the v7 candidate on the
maintainer's own pair of Pro 3 V7 TB buds (chip AB1571AM, project S865). It is
a protocol only. It authorizes nothing. The maintainer runs every step himself,
and each phase needs his own go-ahead at the time, under the standing rule that
nothing flashes without his explicit per-step approval.

Candidate under trial (Artefact A only):

| Field | Value |
|---|---|
| Tag | V310.1.865.10.CUSTOM.v7 |
| File | `public/firmware/custom/V310.1.865.10_custom_fota.bin` (branch `jv4`) |
| SHA-256 | `ceb2786692f056dfa6b84ff805bac95475301c494d770c692ce9770e2652c471` |
| Size | 1,621,504 bytes |
| Placed records | 170 (116 in-span, 54 relocated), plus the MagicPairing module in Rust |
| Deliberate divergences from stock | One class only: the NR single-bud role-adoption fix (702 bytes). Nothing else diverges deliberately. |

Status of the candidate: verified in the emulator and on the shipped bytes
only. It has never run on real buds. The full acceptance suite passed on these
exact bytes, and the all-model build witness returned "check OK" on the `jv4`
branch. Neither fact says anything about real hardware. That gap is what this
trial is for.

The pair today runs stock V310.1.865.8 (confirmed by the 2026-12-29 parity
harvest: manifest, identity record 0xFC06 on both buds, and the settings backup
all read V310.1.865.8). The candidate is built on stock V310.1.865.10, so the
trial also moves the pair from .8 to a .10-based image. Section 2 states what
that costs before any step is taken.

Sources for this protocol: RESULTS-JV4.md (candidate identity and standing
residuals), RESULTS-NJ.md (the 2026-12-29 flash pre-flight), RESULTS-NR.md
(the NR fix), the NL section 6.4 discrimination spec as scored in
docs/hci-capture-single-bud-2026-12-29.md, docs/native-android-experience-evaluation.md
(FlyEQ test steps, Part A), RESULTS-NH.md and
docs/harvest-2026-12-29-stock8658.md (the pair runs .8; the ANC caveat), and
docs/hci-capture-2026-12-29.md (HCI snoop method).

## 2. Known costs and unknowns, before any step

Read this section first. Do not start section 3 unless every item here is
accepted.

1. Flashing resets the buds' name and settings to defaults. Pairing survives:
   the phone stays paired. Anything set in FlyEQ or elsewhere (EQ slots saved
   on the buds, toggles, the custom name) should be treated as gone after the
   flash. Section 3 records the current values first so they can be compared
   and, where possible, put back by hand.
2. The trial lands the pair on a .10-based image. There is no path back to .8:
   no .8 package exists anywhere in the corpus. Rollback (section 6) restores
   stock .10, never .8.
3. If a bud fails to boot after the commit step, the fallback is UNKNOWN. NJ's
   pre-flight could not establish one. This is the largest open risk in the
   trial and it is not softened anywhere in this document.
4. Seller warning: never update the buds' firmware through the vendor app. A
   vendor app update removes the popup and the serial menu. All firmware
   movement in this trial goes through the flasher named in section 3, and
   nowhere else.
5. The .8 to .10 step itself is the vendor-sanctioned FOTA path (NJ). The risk
   in this trial is the custom content of the v7 image, not the version step.
6. Nothing about this trial has been hardware-tested before. Emulator results
   are not hardware results.

## 3. Pre-flash checklist

Work through this section in order, on stock .8, before the flasher is opened.
Each step lists its expected result. If a step fails, stop and record why.

### 3.1 Rollback package in hand

1. Locate the rollback package in the firmware corpus at
   `~/workspace/airreps/firmware/V310.1.865.10_fota.bin`.
   Expected: the file exists.
2. Compute its SHA-256 and compare it against the corpus value
   `47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615`.
   Expected: exact match. If the hash differs, stop. Do not flash anything
   until a rollback package with the correct hash is in hand.
3. Keep the rollback package on the machine that will run the flasher, in a
   place that survives the trial session.
   Expected: the file is present next to the candidate before section 4 starts.

### 3.2 Candidate identity check

4. Compute the SHA-256 of the candidate file
   `V310.1.865.10_custom_fota.bin`.
   Expected: `ceb2786692f056dfa6b84ff805bac95475301c494d770c692ce9770e2652c471`,
   size 1,621,504 bytes. Any other value means the wrong file. Stop.

### 3.3 Flasher path dry check

5. Open the AirReps Studio flasher (the Studio/FlyCC FOTA route NJ's
   pre-flight established) without starting a transfer. Confirm the buds are
   visible to it and that it offers the local package file from steps 2 and 4.
   Expected: both buds visible, both package files selectable. Do not start
   any transfer in this step.

### 3.4 Charge and case state

6. Charge both buds and the case before starting. NJ's procedure estimate for
   the pair is about 5 to 11 minutes of transfer and commit time, and a bud
   that sleeps or dies mid-commit is an avoidable failure.
   Expected: both buds and the case at a comfortable charge level (aim for
   above 80 percent), buds in the case, case open or as the flasher requires.

### 3.5 HCI snoop logging on, before the flash

The flash session itself must be captured, so logging goes on before section 4,
not after.

7. On the phone: Developer options, Bluetooth HCI snoop log, set to Enabled
   (full). Then toggle Bluetooth off and on so the setting takes effect (the
   method used for the 2026-12-29 captures).
   Expected: snoop logging active before the flasher connects.
8. Note where the log will land: `/data/misc/bluetooth/logs/btsnoop_hci.log`
   on the phone. With root, it can be copied to Downloads after the trial.
   Expected: the path is written into the trial notes.

### 3.6 Baseline captures on stock .8

The post-flash tests in section 5 are comparisons. They need a "before".

9. Pair the buds in Android Settings as usual and play any audio so they are
   connected for sound (FlyEQ Part A, step 2).
   Expected: audio playing through the buds.
10. Install FlyEQ from its GitHub releases page if it is not already installed
    (github.com/janhurn9400/FlyEQ, latest release APK). Grant the Nearby
    devices permission. No root and no other permission is needed, except
    camera if a preset QR is scanned later (FlyEQ Part A, step 3).
    Expected: FlyEQ opens and finds the already-connected buds.
11. Screenshot the FlyEQ main screen. Check the battery numbers for left,
    right and case against what the buds report elsewhere, and note any
    mismatch (FlyEQ Part A, steps 4 and 5).
    Expected: screenshot saved, mismatches noted.
12. Record the baseline values, in writing, for each of these: the buds' name;
    the firmware version string FlyEQ shows (expected: V310.1.865.8); the
    noise control mode; the EQ state, including any custom slot contents; and
    the toggle values for Hey Siri, Connection pop-up, Case sound, and Head
    gestures.
    Expected: a written baseline list that section 5 can be scored against.
13. Note the single-bud behaviour on stock .8 as it stands today: whether a
    lone bud drops its connection shortly after insertion, and on which bud.
    The 2026-12-29 single-bud capture measured one stock instance where the
    right bud, used alone, tore the link down itself after 30.609 seconds
    (bud-initiated, reason 0x13). The often-quoted figure is about 1 second.
    Both numbers are on record; the trial notes should say what this pair
    does today, in seconds, per bud.
    Expected: a short written note, one line per bud.
14. Save a copy of the HCI snoop log covering this baseline session before
    section 4 starts, under a name that marks it as the baseline.
    Expected: baseline log copy exists, separate from the flash-session log.

## 4. Flash steps

The package is a full image, not a delta (NJ). The transfer has two distinct
phases per bud: staging, where the image is transferred and hash-verified on
the bud, and commit, where the bud applies it. Staging is reversible. Commit
is not.

1. Start HCI snoop capture if it is not already running (step 7). Keep it
   running for the whole of this section.
   Expected: logging active before the flasher connects.
2. In the Studio flasher, select the candidate file verified in step 4 of
   section 3 (SHA-256 `ceb27866...`, Artefact A). Do not select the extended
   variant (Artefact B). Section 8 explains why B is excluded.
   Expected: the flasher shows the v7 candidate as the chosen package.
3. Start the transfer to the first bud. The image stages onto the bud.
   Expected: transfer progress completes without error. A failure here is
   safe: nothing has been applied. Stop, record the error, and do not retry
   until the cause is understood.
4. Wait for the on-bud hash verification of the staged image on the first bud.
   Expected: the flasher reports the staged image verified. If verification
   fails, stop. A staged image that does not verify must never be committed.
5. Repeat steps 3 and 4 for the second bud, so both buds hold a staged,
   verified image before either commits.
   Expected: both buds staged and verified.
6. **POINT OF NO RETURN.** The next step commits the staged image. Before it,
   either bud can be left on stock .8 by simply stopping. After it, that bud
   runs the v7 image, and the only way back is the section 6 rollback to
   stock .10. There is no undo for a bud that fails to boot after commit
   (section 2, item 3). Confirm out loud, before proceeding: rollback package
   hash verified (section 3.1), both buds staged and verified, HCI logging on,
   charge levels good. If any one of those is not true, stop here.
7. Commit the first bud.
   Expected: the bud applies the image and reboots. Total time for the pair
   across staging and commit is about 5 to 11 minutes (NJ). A bud that takes
   far longer, or never comes back, is an abort trigger (section 6).
8. Wait until the first bud has rebooted and reconnected to the phone before
   committing the second bud.
   Expected: first bud visible and connected again. If it does not come back,
   do not commit the second bud. Go to section 6.
9. Commit the second bud.
   Expected: the bud applies the image, reboots, and reconnects.
10. Leave HCI snoop logging running. Section 5 uses it. Copy the flash-session
    log aside under its own name once both buds are back.
    Expected: flash-session log saved, logging still on.

## 5. On-device test script

Run these tests in order, on the flashed pair. Each test lists its expected
result and the evidence to capture. Write one line per test as it runs: pass,
fail, or different, with what was actually seen. Anything that lands outside
the expected column is an abort trigger candidate; check it against section 6.

### 5.1 Pairing and popup

1. Put both buds in the case, close it, then open it near the phone.
   Expected: the buds connect without a new pairing flow (pairing survives
   the flash), and the connection popup behaviour matches the stock .8
   baseline noted in section 3.6.
   Evidence: note what appeared on screen, and keep the HCI log running.

### 5.2 Name and settings state after the reset

2. Read the buds' name and settings.
   Expected: name and settings are at defaults (the flash resets them,
   section 2, item 1). This is expected, not a failure.
   Evidence: write down the name shown. Compare every value against the
   baseline list from step 12 of section 3 and mark which ones reset.

### 5.3 FlyEQ connect and read-backs

3. Open FlyEQ and let it connect to the buds.
   Expected: FlyEQ finds the buds and reads them. The firmware version string
   now reads as the .10-based v7 build, not V310.1.865.8.
   Evidence: screenshot of the FlyEQ main screen; note the version string.
4. Read back the toggle values for Hey Siri, Connection pop-up, Case sound,
   and Head gestures.
   Expected: each value is readable and matches either the baseline from
   step 12 of section 3 or the post-reset default recorded in test 2. A
   toggle that cannot be read, or that reads back differently from what was
   set in test 5 below, is a failure.
   Evidence: the four values, written down.
5. Set one toggle to the opposite of its current value, close and reopen
   FlyEQ, and read it back.
   Expected: the value persisted across the app restart.
   Evidence: before and after values.

### 5.4 ANC and EQ, buds worn

This block must be done with the buds in the ears. On stock .8, the parity
harvest exercised ANC with the buds not worn and produced no host-visible ANC
transition at all: every read-back reported "off" and the runtime gains stayed
0/0 dB (RESULTS-NH.md, section 5). A case-only run proves nothing either way.

6. Wearing both buds, switch noise control through Off, ANC, Transparency,
   Adaptive (FlyEQ Part A, step 6).
   Expected: each change is audible, and after closing and reopening FlyEQ
   the shown mode matches the last one set.
   Evidence: one line per mode: audible change yes or no, read-back mode.
7. Set one custom EQ (for example a small bass lift in the 10-band EQ) and
   save it to slot 1 (FlyEQ Part A, step 7).
   Expected: the change is audible while wearing the buds.
   Evidence: note the EQ settings used.
8. Disconnect and reconnect the buds, then check slot 1.
   Expected: the saved slot is still there with the same values.
   Evidence: read-back values for slot 1.
9. Add the FlyEQ Quick Settings tile and switch noise control once from the
   tile (FlyEQ Part A, step 8).
   Expected: the mode changes and is audible.
   Evidence: one line noting the mode before and after.

### 5.5 Audio and call

10. Play music for at least a few minutes, both buds in.
    Expected: clean playback on both buds, no dropouts, no one-sided audio.
    Evidence: one line: pass or fail, with any dropout noted and timed.
11. Make or receive a phone call with the buds in.
    Expected: call audio in both buds, microphone usable at the other end,
    call ends cleanly back to media playback.
    Evidence: one line: pass or fail, with what the other end reported.

### 5.6 Single-bud block (the NR fix test)

This block follows the NL section 6.4 discrimination design. It tests the one
deliberate divergence in v7: on stock firmware, a lone bud can adopt its role
state from a local mirror with no partner present and then tear its own link
down. The NR fix stops that finalisation when no partner link exists. Keep
HCI snoop logging running for this whole block; the log is the evidence that
separates a bud-side teardown from a phone-side one.

Setup for each attempt: the partner bud sits in the closed case, and the case
is in another room, far enough away that the two buds cannot form their
inter-bud link. That distance is part of the test condition, not a detail. A
partner that can wake and join silently voids the attempt.

12. Left bud alone: take the left bud out, right bud cased in the other room.
    Insert the left bud and start audio.
    Expected with the NR fix: the connection stays up. No drop about 1 second
    after insertion, and none at about 30 seconds either (the stock capture's
    measured instance dropped at 30.609 seconds, so watch for a full minute,
    not just the first seconds).
    Evidence: HCI log running; note the time from insertion to any drop, in
    seconds, or "no drop in 60 seconds".
13. Repeat step 12 until at least 3 attempts on the left bud are recorded.
    Expected: no drop in any attempt.
    Evidence: one line per attempt.
14. Right bud alone: repeat steps 12 and 13 with the buds swapped, at least
    3 attempts on the right bud.
    Expected: no drop in any attempt.
    Evidence: one line per attempt.
15. Case-return contrast: with one bud in and playing, bring the case (with
    the partner inside) back into the room and open it.
    Expected: the partner joins and playback continues on both buds, with no
    drop of the playing bud at the moment the partner appears.
    Evidence: one line: drop or no drop, and whether stereo playback resumed.
16. Dual-bud control: both buds in, case in the room, play audio for several
    minutes.
    Expected: no drops at all. This is the control condition: if drops happen
    here too, the single-bud results cannot be read as an NR verdict.
    Evidence: one line: pass or fail, with any drop timed.

Scoring note: a single-bud drop on v7 does not by itself convict the NR fix.
The HCI log decides who ended the link. A bud-initiated orderly teardown
(remote reason 0x13, no host Disconnect command) matches the stock bug's
signature. A host-side disconnect or a link timeout points elsewhere. Bring
the log back either way (section 7).

## 6. Abort triggers and rollback

### 6.1 Abort triggers

Stop the trial and go to the rollback procedure if any of these happen:

1. A bud does not reconnect after its commit step.
2. ANC is dead on either bud: no audible difference between Off and ANC while
   worn, after the worn test in section 5.4 was run correctly.
3. Audio is dead, one-sided, or badly distorted on either bud in normal
   dual-bud playback.
4. Drops repeat in dual-bud use (the control condition, test 16).
5. FlyEQ cannot connect to the buds, or cannot read settings back at all.
6. Any behaviour appears that is not in the expected column of section 5 and
   is not explained by the name and settings reset.
7. Either bud becomes hot, swells, or behaves erratically in the case. Stop
   handling it and treat it as a hardware problem, not a firmware one.

A single oddity that clears on retry and matches nothing above can be noted
and the trial continued, but the note goes in the evidence pack either way.

### 6.2 Rollback procedure

Rollback restores stock .10 through the same flasher. It does not restore .8.

1. Confirm HCI snoop logging is still on, so the rollback session is captured
   too.
2. Open the Studio flasher and select the rollback package verified in
   section 3.1: `V310.1.865.10_fota.bin`, SHA-256
   `47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615`.
   Expected: the flasher shows the stock .10 package as the chosen file.
3. Stage the image on the first bud and wait for the on-bud hash verification,
   exactly as in section 4, steps 3 and 4.
   Expected: staged image verified. If it does not verify, stop and record it.
4. Stage and verify on the second bud.
   Expected: both buds staged and verified.
5. Commit the first bud, wait for it to reboot and reconnect, then commit the
   second bud. Same point of no return as section 4, step 6: read it again
   before committing.
   Expected: both buds back and connected. Time for the pair is again about
   5 to 11 minutes (NJ).
6. Open FlyEQ and read the firmware version string.
   Expected: stock V310.1.865.10. Name and settings will be at defaults again.

### 6.3 What rollback does not restore

1. Stock .8. No .8 package exists. After this trial the pair lives on .10,
   stock or custom, until some future decision changes that.
2. The pre-flash name and settings. The rollback flash resets them again. The
   baseline list from step 12 of section 3 is the record to rebuild them from.
3. Any verdict about a bud that failed to boot after commit. Rollback assumes
   the bud still accepts a flash. If it does not, that is the UNKNOWN fallback
   from section 2, item 3, and it gets reported as such, not improvised
   around.

## 7. Evidence pack to bring back

Collect all of this before the trial is discussed or scored:

1. HCI snoop logs, as separate files: the baseline session (section 3.6), the
   flash session (section 4), the test session including the whole single-bud
   block (section 5.6), and the rollback session if rollback ran. Copy them
   from `/data/misc/bluetooth/logs/btsnoop_hci.log` (root copy to Downloads
   is the proven route) and label each file with the phase it covers.
2. FlyEQ screenshots and read-back values: baseline main screen (step 11 of
   section 3), post-flash main screen (test 3), the four toggle values
   (test 4), the EQ slot 1 read-back (test 8), and the post-rollback version
   string if rollback ran (section 6.2, step 6).
3. The per-test notes: one line per numbered test in section 5, marked pass,
   fail, or different, each against the expected result printed next to it.
   Include the per-attempt lines from the single-bud block (tests 12 to 16),
   with drop timings in seconds.
4. Timings: how long staging took per bud, how long commit took per bud, and
   the total wall time of section 4, set against NJ's estimate of about 5 to
   11 minutes for the pair.
5. The abort record, if any trigger in section 6.1 fired: which trigger, at
   which test, and what was done next.

## 8. Artefact B: caution, not part of this trial

Artefact B is the extended variant of the same generation
(`V310.1.865.10_custom_fota_v7-extended.bin`, SHA-256
`7cc5594498354df92c0d055a4e81f7c6ae018384cf5f850e81998b36529f8429`, 1,621,504
bytes, 171 placed records). It places one extra record (Tier-2 0x082a13e4) in
an extended segment, which makes its CM4 mover length 0x19D084, above the old
length of 0x19D000. The on-device FOTA mover's behaviour with a length above
the old one is proven by no artefact: B passed every emulator leg, and
emulator viability is not device validity. B is not in the published manifest
and is not part of this trial. Do not flash B under this protocol. If B is
ever trialled, it needs its own decision, its own protocol revision, and the
mover question answered first.
