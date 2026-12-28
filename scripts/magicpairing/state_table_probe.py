#!/usr/bin/env python3
"""CID 0x0030 accepted-opcode-per-state table check (Task KG-1, item 3).

The kernel's SMP state machine names, per state, the single PDU it
accepts (SMP_ALLOW_CMD). This probe does the equivalent audit for our
MagicPairing CID 0x0030 session handlers: the DECLARED table below is
enumerated from decomp/src/magicpairing/magicpairing.c
(mp_l2cap_cid30_cb + mp_handle_msg1/msg3/ratchet), and the probe then
drives every state x opcode cell through the Unicorn harness against
the compiled module and diffs observed behaviour against the table.
Any cell where a handler accepts (or answers) more than its table
entry declares is a finding, printed as DIFF and exiting nonzero.

States (from the C):
  UNPROV  - NV record exists, has_cloud_keys == 0 (sess.active == 0)
  IDLE    - provisioned (has_cloud_keys == 1), sess.active == 0
  PENDING - provisioned, sess.active == 1 (a Msg1 was accepted and
            its Msg3 has not yet completed or failed)

Declared behaviour per cell is the reply on CID 0x0030: a status PDU
[0xFF, 0x01, code], a Msg2 frame, or silence. Status codes
(magicpairing.c:52-57): SUCCESS 0x00, INTERNAL_ERROR 0x01,
KEY_NOT_FOUND 0x02, INVALID_PARAMETERS 0x03,
UNSUPPORTED_VERSION 0x05, FAILED_VERIFICATION 0x07.

Source basis for the table:
  * The dispatcher gates on the version byte first (any opcode with
    ver != 0x01 -> UNSUPPORTED_VERSION), then dispatches Msg1 /
    Msg3 / Ratchet / Ping; every other opcode gets
    INVALID_PARAMETERS (design P2: never silence).
  * Msg1 has no session-state gate: it requires has_cloud_keys and
    (re)creates the session, in PENDING replacing the pending one.
  * Msg3 is the only state-gated handler: with no active session (or
    a handle mismatch) it answers INTERNAL_ERROR and changes nothing;
    a failed verification clears the session (back to IDLE).
  * Ratchet and Ping have no session-state gate: Ratchet requires
    has_cloud_keys and acts on the STORED key/ratchet even while a
    session is pending (the pending session's snapshot is separate);
    Ping always answers SUCCESS and never touches the session.

Usage: state_table_probe.py --model 865
       [--module PATH] [--elf PATH]   (defaults: the 865-custom
       segment build outputs, as in build_custom_firmware.run_harness)
"""
import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import unicorn_harness as uh  # noqa: E402

STATUS = {
    0x00: "SUCCESS", 0x01: "INTERNAL_ERROR", 0x02: "KEY_NOT_FOUND",
    0x03: "INVALID_PARAMETERS", 0x05: "UNSUPPORTED_VERSION",
    0x07: "FAILED_VERIFICATION",
}

ACC_KEY = bytes(range(0x40, 0x50))
ACC_HINT = bytes(range(0x50, 0x60))
HOST_RAND1 = bytes(range(0x60, 0x70))
HOST_RAND2 = bytes(range(0x70, 0x80))

OP_MSG1, OP_MSG2, OP_MSG3, OP_RATCHET, OP_PING, OP_UNKNOWN = (
    0x01, 0x02, 0x03, 0x04, 0xF0, 0x77)

# Declared table: (state, opcode) -> expected reply kind.
#   ("status", code) | ("msg2",) | ("silence",)
DECLARED = {
    ("UNPROV", OP_MSG1): ("status", 0x02),      # no cloud keys
    ("UNPROV", OP_MSG3): ("status", 0x01),      # no active session
    ("UNPROV", OP_RATCHET): ("status", 0x02),   # no cloud keys
    ("UNPROV", OP_PING): ("status", 0x00),
    ("UNPROV", OP_MSG2): ("status", 0x03),      # not a host opcode
    ("UNPROV", OP_UNKNOWN): ("status", 0x03),
    ("IDLE", OP_MSG1): ("msg2",),               # -> PENDING
    ("IDLE", OP_MSG3): ("status", 0x01),        # no active session
    ("IDLE", OP_RATCHET): ("status", 0x00),     # no-op at stored value
    ("IDLE", OP_PING): ("status", 0x00),
    ("IDLE", OP_MSG2): ("status", 0x03),
    ("IDLE", OP_UNKNOWN): ("status", 0x03),
    ("PENDING", OP_MSG1): ("msg2",),            # session replaced
    ("PENDING", OP_MSG3): ("status", 0x00),     # valid Msg3 completes
    ("PENDING", OP_RATCHET): ("status", 0x00),  # acts on stored key
    ("PENDING", OP_PING): ("status", 0x00),     # session undisturbed
    ("PENDING", OP_MSG2): ("status", 0x03),
    ("PENDING", OP_UNKNOWN): ("status", 0x03),
}


def tlv(tag, val):
    return struct.pack("<HH", tag, len(val)) + val


def msg1_pdu(ratchet=1):
    return bytes([OP_MSG1, 0x01, 3]) + tlv(0x0010, ACC_HINT) \
        + tlv(0x0020, HOST_RAND1) + tlv(0x0100, struct.pack("<I", ratchet))


def ratchet_pdu(value):
    return bytes([OP_RATCHET, 0x01, 1]) + tlv(0x0100, struct.pack("<I", value))


def reply_of(h, pdu):
    """Drive one PDU; classify the reply."""
    h.sent_l2cap.clear()
    h._run_cb(pdu)
    frames = [d for cid, d in h.sent_l2cap if cid == 0x0030]
    if not frames:
        return ("silence",)
    f = frames[-1]
    if f[0] == 0x02:
        return ("msg2",)
    if f[0] == 0xFF and len(f) == 3:
        return ("status", f[2])
    return ("other", f.hex())


def describe(rep):
    if rep[0] == "status":
        return f"status {STATUS.get(rep[1], hex(rep[1]))}"
    return rep[0] if rep[0] != "other" else f"other {rep[1]}"


class Probe:
    def __init__(self, model, module, symbols):
        self.model, self.module, self.symbols = model, module, symbols
        self.diffs = []
        self.rows = []

    def fresh(self, provision=False):
        h = uh.Harness(self.model, self.module, self.symbols)
        h.call("mp_init_hook")
        if provision:
            h._sendkeys([(0x0008, ACC_KEY), (0x0010, ACC_HINT)])
        return h

    def cell(self, state, op, observed, note=""):
        exp = DECLARED[(state, op)]
        ok = observed == exp
        self.rows.append((state, op, exp, observed, ok, note))
        if not ok:
            self.diffs.append((state, op, exp, observed, note))

    def run(self):
        # ---- UNPROV (fresh record, no cloud keys) ----
        h = self.fresh()
        self.cell("UNPROV", OP_MSG1, reply_of(h, msg1_pdu()))
        self.cell("UNPROV", OP_MSG3, reply_of(h, bytes([OP_MSG3, 0x01, 0])))
        self.cell("UNPROV", OP_RATCHET, reply_of(h, ratchet_pdu(1)))
        self.cell("UNPROV", OP_PING, reply_of(h, bytes([OP_PING, 0x01, 0])))
        self.cell("UNPROV", OP_MSG2, reply_of(h, bytes([OP_MSG2, 0x01, 0])))
        self.cell("UNPROV", OP_UNKNOWN, reply_of(h, bytes([OP_UNKNOWN, 0x01, 0])))

        # ---- IDLE (provisioned, no session) ----
        h = self.fresh(provision=True)
        self.cell("IDLE", OP_MSG3, reply_of(h, bytes([OP_MSG3, 0x01, 0])))
        self.cell("IDLE", OP_RATCHET, reply_of(h, ratchet_pdu(1)),
                  "ratchet == stored (1): no-op success")
        self.cell("IDLE", OP_PING, reply_of(h, bytes([OP_PING, 0x01, 0])))
        self.cell("IDLE", OP_MSG2, reply_of(h, bytes([OP_MSG2, 0x01, 0])))
        self.cell("IDLE", OP_UNKNOWN, reply_of(h, bytes([OP_UNKNOWN, 0x01, 0])))
        # version gate (declared: UNSUPPORTED_VERSION for any opcode)
        ver = reply_of(h, bytes([OP_PING, 0x02, 0]))
        self.rows.append(("IDLE", "ver=0x02 Ping", ("status", 0x05), ver,
                          ver == ("status", 0x05), "dispatcher version gate"))
        if ver != ("status", 0x05):
            self.diffs.append(("IDLE", "ver=0x02 Ping", ("status", 0x05), ver, ""))
        # Msg1 last: it changes state.
        self.cell("IDLE", OP_MSG1, reply_of(h, msg1_pdu()))

        # ---- PENDING (provisioned, Msg1 accepted) ----
        h = self.fresh(provision=True)
        rep = reply_of(h, msg1_pdu())
        assert rep == ("msg2",), f"setup: Msg1 did not yield Msg2: {rep}"
        msg2 = [d for cid, d in h.sent_l2cap if cid == 0x0030][-1]
        # Non-disturbing opcodes first; the session must survive them.
        self.cell("PENDING", OP_PING, reply_of(h, bytes([OP_PING, 0x01, 0])))
        self.cell("PENDING", OP_UNKNOWN, reply_of(h, bytes([OP_UNKNOWN, 0x01, 0])))
        self.cell("PENDING", OP_MSG2, reply_of(h, bytes([OP_MSG2, 0x01, 0])))
        # Ratchet advances the STORED ratchet (1 -> 2) mid-session.
        self.cell("PENDING", OP_RATCHET, reply_of(h, ratchet_pdu(2)),
                  "stored ratchet advances; pending snapshot separate")
        rec = h._nv_record()
        note = f"stored ratchet after mid-session Ratchet: {rec['ratchet'] if rec else '?'}"
        self.rows.append(("PENDING", "ratchet-effect", ("nv ratchet", 2),
                          ("nv ratchet", rec["ratchet"] if rec else None),
                          bool(rec) and rec["ratchet"] == 2, note))
        if not rec or rec["ratchet"] != 2:
            self.diffs.append(("PENDING", "ratchet-effect", ("nv ratchet", 2),
                               ("nv ratchet", rec["ratchet"] if rec else None), note))
        # Valid Msg3 must still complete the (undisturbed) session.
        siv_key = uh.ref_kdf2(ACC_KEY)
        t, ln = struct.unpack_from("<HH", msg2, 3)
        pt = h._ref_siv_decrypt(siv_key, msg2[7:7 + ln])
        acc_rand = pt[:16]
        siv3 = uh.ref_siv_encrypt(siv_key, HOST_RAND1 + HOST_RAND2 + acc_rand + ACC_HINT)
        pdu3 = bytes([OP_MSG3, 0x01, 1]) + tlv(0x0080, siv3)
        self.cell("PENDING", OP_MSG3, reply_of(h, pdu3),
                  "after Ping/unknown/Ratchet: session still completable")
        # Replayed Msg3 after completion -> IDLE rules again.
        replay = reply_of(h, pdu3)
        self.rows.append(("IDLE(after Msg3)", OP_MSG3, ("status", 0x01), replay,
                          replay == ("status", 0x01), "replay of a completed Msg3"))
        if replay != ("status", 0x01):
            self.diffs.append(("IDLE(after Msg3)", OP_MSG3, ("status", 0x01), replay, "replay"))

        # ---- PENDING, Msg1 re-entry replaces the session ----
        h = self.fresh(provision=True)
        reply_of(h, msg1_pdu())
        self.cell("PENDING", OP_MSG1, reply_of(h, msg1_pdu()),
                  "second Msg1 replaces the pending session")

        # ---- PENDING, bad Msg3 fails verification and clears ----
        h = self.fresh(provision=True)
        reply_of(h, msg1_pdu())
        bad3 = bytes([OP_MSG3, 0x01, 1]) + tlv(0x0080, bytes(80))
        obs = reply_of(h, bad3)
        self.rows.append(("PENDING", "Msg3 garbage SIV", ("status", 0x07), obs,
                          obs == ("status", 0x07), "FAILED_VERIFICATION, session cleared"))
        if obs != ("status", 0x07):
            self.diffs.append(("PENDING", "Msg3 garbage SIV", ("status", 0x07), obs, ""))
        after = reply_of(h, bad3)
        self.rows.append(("IDLE(after failed Msg3)", OP_MSG3, ("status", 0x01), after,
                          after == ("status", 0x01), "session was cleared by the failure"))
        if after != ("status", 0x01):
            self.diffs.append(("IDLE(after failed Msg3)", OP_MSG3, ("status", 0x01), after, ""))

        return self.diffs


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--model", default="865")
    root = Path(__file__).resolve().parents[2]
    ap.add_argument("--module", default=str(
        root / "decomp/build/segment/865-custom/module.bin"))
    ap.add_argument("--elf", default=str(
        root / "decomp/build/segment/865-custom/mp-module/module.elf"))
    args = ap.parse_args()

    module = Path(args.module).read_bytes()
    symbols = uh.load_symbols(args.elf, uh.STOCK[args.model]["module_base"])
    probe = Probe(args.model, module, symbols)
    diffs = probe.run()

    print("== CID 0x0030 accepted-opcode-per-state table: declared vs observed ==")
    for state, op, exp, obs, ok, note in probe.rows:
        opname = (f"op 0x{op:02X}" if isinstance(op, int) else str(op))
        print(f"  [{'MATCH' if ok else 'DIFF '}] {state:26s} {opname:16s} "
              f"declared {describe(exp):28s} observed {describe(obs)}"
              + (f"  ({note})" if note else ""))
    print()
    if diffs:
        print(f"RESULT: {len(diffs)} DIFF(S) against the declared table")
        return 1
    print(f"RESULT: all {len(probe.rows)} cells match the declared table")
    return 0


if __name__ == "__main__":
    sys.exit(main())
