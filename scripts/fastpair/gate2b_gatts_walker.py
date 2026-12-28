"""Task KX gate 2b: the formed-list walker half of GATTS registration.

JZ gate 2 proved the register/unregister messages with the walker
cell at 0x142325C8 null (registration completes at the slot copy).
This gate populates the cell the production way (handler message
0x24000001 allocates the 0x80-byte cache cell), fabricates a formed
service list at the walker's list base 0x14208218 (the constant the
stock getter fn_0826291c returns) holding one stock-shaped node
plus the node built by the module's own fp_gatt_form_node, and
drives the module's fp_gatt_enroll against the REAL handler.

The walker's callee wrappers are stubbed with REAL semantics
(alloc/memset/memcpy/memcmp/free), because gate 2's log-only stubs
would hide the serialization entirely. The database-record
function at 0x08282FD8 runs REAL; a code hook snapshots its
arguments (total length + the serialized buffer) as it is entered.

Walker format pinned from the converted handler (RESULTS-KX
item 1): the list is a 0-terminated array of node pointers; a node
is {u16 start, u16 end, u32 count, u32 record-pointer array}; a
record is {u32 type-descriptor pointer, +5 u8 value length, +8
value bytes}. The walker serialises {handle u16, descriptor UUID
word} + value for the ten 16-bit declaration/descriptor types it
matches against its ladder, and SKIPS records whose descriptor
matches none of the ten (every value attribute).
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

from fp_harness_common import (Harness, Results, FP_STOCK,
                               install_common_stubs, install_rom_stubs,
                               install_module_stubs)
import fp_module_build as mb

SCRIPTS = os.path.expanduser("~/workspace/airreps/fork-rewrite/scripts")
HANDLER = FP_STOCK["gatts_handler"]
SLOT_TABLE = FP_STOCK["gatts_slot_table"]
WALKER_CELL = FP_STOCK["gatts_walker_cell"]
LIST_BASE = 0x14208218
HASH_FN = 0x08282FD8
DESC_SVC = 0x0832C201    # stock 0x2800 type descriptor (thumb form)
DESC_CHR = 0x0832C191    # stock 0x2803 type descriptor (thumb form)
FP_BASE = 0x00C0


def install_walker_stubs(h, rec):
    """Real-semantics stubs for the handler's callee wrappers."""
    def _alloc(hh, regs):
        p = hh.alloc(regs[0])
        rec["allocs"].append(regs[0])
        return p
    h.stub(0x0820C232, "w_alloc", _alloc)

    def _memset(hh, regs):
        dst, val, n = regs[0], regs[1] & 0xFF, regs[2]
        if n:
            hh.wr(dst, bytes([val]) * n)
        return dst
    h.stub(0x0820C1FC, "w_memset", _memset)

    def _memcpy(hh, regs):
        dst, src, n = regs[0], regs[1], regs[2]
        data = hh.rd(src, n) if n else b""
        if n:
            hh.wr(dst, data)
        rec["memcpys"].append((dst, data, n))
        return dst
    h.stub(0x0820C1E6, "w_memcpy", _memcpy)

    def _memcmp(hh, regs):
        a, b, n = regs[0], regs[1], regs[2]
        return 0 if hh.rd(a, n) == hh.rd(b, n) else 1
    h.stub(0x0820C214, "w_memcmp", _memcmp)

    def _free(hh, regs):
        rec["frees"].append(regs[0])
        return 0
    h.stub(0x0820C256, "w_free", _free)
    h.stub_log(0x08267E20, "w_log")
    h.stub_log(0x08309E10, "w_log_thunk_9e10")
    h.stub_log(0x08309690, "w_log_thunk_9690")
    # 0x0826291C (the formed-list getter) runs REAL: it returns
    # LIST_BASE, which is where this gate fabricates the list.


def make_record(h, desc_ptr, value):
    rec = h.alloc(28)
    h.wr32(rec + 0, desc_ptr)
    h.wr(rec + 5, bytes([len(value)]))
    if value:
        h.wr(rec + 8, value)
    return rec


def make_node(h, start, records):
    """records: list of record addresses, one per handle from
    `start`. Returns the node address."""
    ptrs = h.alloc(4 * len(records))
    for i, r in enumerate(records):
        h.wr32(ptrs + 4 * i, r)
    node = h.alloc(12)
    h.wr16(node + 0, start)
    h.wr16(node + 2, start + len(records) - 1)
    h.wr32(node + 4, len(records))
    h.wr32(node + 8, ptrs)
    return node


def set_list(h, nodes):
    for i, n in enumerate(nodes):
        h.wr32(LIST_BASE + 4 * i, n)
    h.wr32(LIST_BASE + 4 * len(nodes), 0)


def slot_index(h):
    for i in range(8):
        base = SLOT_TABLE + i * 12
        if h.rd16(base) == FP_BASE and h.rd8(base + 2) == 9:
            return i
    return None


def main():
    res = Results("KX gate 2b: formed-list walker")
    rec = {"allocs": [], "memcpys": [], "frees": []}
    elf, syms = mb.build_module(True, "gate2b")
    h = Harness()
    install_common_stubs(h)
    install_rom_stubs(h)
    install_module_stubs(h, SCRIPTS)
    install_walker_stubs(h, rec)
    mb.load_module(h, elf)

    # Snapshot the record function's inputs as the walker calls it.
    hash_calls = []

    def _snap(uc, address, size, _ud):
        total = uc.reg_read(UC_ARM_REG_R1)
        buf = uc.reg_read(UC_ARM_REG_R2)
        hash_calls.append((total, h.rd(buf, total) if total else b""))
    h.uc.hook_add(UC_HOOK_CODE, _snap, begin=HASH_FN, end=HASH_FN + 2)

    # ---- fabricated stock-shaped node --------------------------------
    # DIS-like service at 0x61..0x63: service declaration (0x180A),
    # a 16-bit characteristic declaration (props 0x02, value handle
    # 0x63, UUID 0x2A26), and its value attribute (skipped by the
    # walker: its descriptor matches none of the ladder's ten).
    val_desc = h.alloc(16)
    h.wr(val_desc, bytes.fromhex("00fb349b5f8000008000100000"
                                 "002a00"))
    stock_node = make_node(h, 0x61, [
        make_record(h, DESC_SVC, struct.pack("<H", 0x180A)),
        make_record(h, DESC_CHR, bytes([0x02, 0x63, 0x00, 0x26, 0x2A])),
        make_record(h, val_desc, b""),
    ])
    exp_stock = (struct.pack("<HH", 0x61, 0x2800)
                 + struct.pack("<H", 0x180A)
                 + struct.pack("<HH", 0x62, 0x2803)
                 + bytes([0x02, 0x63, 0x00, 0x26, 0x2A]))

    # ---- the module's own formed node ---------------------------------
    storage = h.alloc(300)
    node = h.call(syms["fp_gatt_form_node"], storage, 300)
    res.check("fp_gatt_form_node returns the storage as the node",
              node == storage, "node=%#x" % node)
    res.check("fp_gatt_form_node refuses a short buffer",
              h.call(syms["fp_gatt_form_node"], storage, 100) == 0)
    res.check("FP node header: start 0xC0, end 0xC8, count 9",
              h.rd16(node) == 0xC0 and h.rd16(node + 2) == 0xC8
              and h.rd32(node + 4) == 9)
    exp_fp = struct.pack("<HH", 0xC0, 0x2800) + struct.pack("<H", 0xFE2C)
    for i, (props, suffix) in enumerate(((0x28, 0x1234), (0x28, 0x1235),
                                         (0x08, 0x1236), (0x02, 0x1233))):
        decl = 0xC1 + 2 * i
        uuid128 = bytes([0xEA, 0x0B, 0x10, 0x32, 0xDE, 0x01, 0xB0, 0x8E,
                         0x14, 0x48, 0x66, 0x83,
                         suffix & 0xFF, suffix >> 8, 0x2C, 0xFE])
        exp_fp += (struct.pack("<HH", decl, 0x2803)
                   + bytes([props]) + struct.pack("<H", decl + 1)
                   + uuid128)

    # ---- populate the walker cell the production way ------------------
    h.call(HANDLER, r0=0x24000001, r1=0, r2=0)
    cell = h.rd32(WALKER_CELL)
    res.check("message 0x24000001 allocates the walker cache cell",
              cell != 0, "cell=%#x" % cell)

    h.call(syms["fp_init"])
    h.call(syms["fp_set_enabled"], 1)

    # ---- enroll #1: stock node only ------------------------------------
    set_list(h, [stock_node])
    rec["allocs"].clear()
    rec["memcpys"].clear()
    hash_calls.clear()
    h.call(syms["fp_gatt_enroll"])
    idx = slot_index(h)
    res.check("enroll #1: FP descriptor copied into a slot",
              idx is not None)
    res.check("enroll #1: walker allocated the 1500-byte buffer",
              0x5DC in rec["allocs"], "allocs=%s" % rec["allocs"])
    res.check("enroll #1: record function got total == serialized "
              "stock length (15)",
              len(hash_calls) == 1 and hash_calls[0][0] == len(exp_stock),
              "calls=%s" % [(t, len(b)) for t, b in hash_calls])
    res.check("enroll #1: serialized buffer is byte-exact",
              bool(hash_calls) and hash_calls[0][1] == exp_stock,
              hash_calls[0][1].hex() if hash_calls else "")
    landed = [d for d in rec["memcpys"]
              if d[2] == 16 and idx is not None
              and d[0] == cell + idx * 16]
    res.check("enroll #1: 16-byte record landed at cell + slot*16",
              len(landed) == 1 and landed[0][1] != b"\x00" * 16,
              "landed=%s" % [(hex(d[0]), d[1].hex()) for d in landed])
    h.call(syms["fp_gatt_unenroll"])
    res.check("unenroll clears the slot",
              slot_index(h) is None)

    # ---- enroll #2: stock node + the module's FP node ------------------
    set_list(h, [stock_node, node])
    rec["allocs"].clear()
    rec["memcpys"].clear()
    hash_calls.clear()
    h.call(syms["fp_gatt_enroll"])
    idx = slot_index(h)
    exp_all = exp_stock + exp_fp
    res.check("enroll #2: FP descriptor copied into a slot",
              idx is not None)
    res.check("enroll #2: record function got total == 15 + 98 == 113",
              len(hash_calls) == 1 and hash_calls[0][0] == len(exp_all),
              "calls=%s" % [(t, len(b)) for t, b in hash_calls])
    res.check("enroll #2: serialized buffer is byte-exact "
              "(FP declarations in, FP values skipped)",
              bool(hash_calls) and hash_calls[0][1] == exp_all,
              hash_calls[0][1].hex() if hash_calls else "")
    landed = [d for d in rec["memcpys"]
              if d[2] == 16 and idx is not None
              and d[0] == cell + idx * 16]
    res.check("enroll #2: 16-byte record landed at cell + slot*16",
              len(landed) == 1 and landed[0][1] != b"\x00" * 16)
    h.call(syms["fp_gatt_unenroll"])

    ok = res.summary()
    if ok:
        print("VERDICT: with the walker cell populated, the module's "
              "enroll drives the REAL formed-list walker over a list "
              "containing the module-built FP node; the FP service "
              "declaration and its four characteristic declarations "
              "serialize byte-exactly, the value attributes are "
              "skipped like stock value attributes, and the 16-byte "
              "per-slot record lands in the cache cell.")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
