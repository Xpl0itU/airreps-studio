"""Task JZ gate 2: module-side GATTS registration.

Proves the FP module can drive the REAL stock GATTS manager
(bt_gatts_service_get_attribute_value, 0x082065C0) from module code:
fp_gatt_enroll posts the register message (0x1000000a, subcode 0)
and the manager copies the module's descriptor into a free slot of
the RAM slot table at 0x14232566; fp_gatt_unenroll posts
0x1000000d and the slot is cleared. Also proves the disabled
module does not enroll. The formed-list walker half (the cell at
0x142325C8) is a Phase 2 surface; here it is null, so registration
completes at the slot copy, which is the gate's deliverable.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fp_harness_common import (Harness, Results, FP_STOCK,
                               install_common_stubs, install_rom_stubs,
                               install_module_stubs, install_gatts_stubs)
import fp_module_build as mb

SCRIPTS = os.path.expanduser("~/workspace/airreps/fork-rewrite/scripts")
SLOT_TABLE = FP_STOCK["gatts_slot_table"]
FP_HANDLE_BASE = 0x00C0
FP_HANDLE_COUNT = 9


def slot_table(h):
    out = []
    for i in range(8):
        base = SLOT_TABLE + i * 12
        out.append((h.rd16(base), h.rd8(base + 2)))
    return out


def main():
    res = Results("JZ gate 2: module-side GATTS registration")
    elf, syms = mb.build_module(True, "gate2")
    h = Harness()
    install_common_stubs(h)
    install_rom_stubs(h)
    install_module_stubs(h, SCRIPTS)
    install_gatts_stubs(h)
    mb.load_module(h, elf)
    # walker cell null: registration completes at the slot copy
    h.wr32(FP_STOCK["gatts_walker_cell"], 0)

    h.call(syms["fp_init"])
    res.check("slot table empty after init",
              all(v == (0, 0) for v in slot_table(h)),
              str(slot_table(h)))

    rc = h.call(syms["fp_gatt_enroll"])
    # fp_gatt_enroll returns -1 (0xffffffff) while disabled
    res.check("enroll while disabled returns -1", rc == 0xFFFFFFFF,
              "rc=%#x" % rc)
    res.check("slot table still empty (disabled enroll is a no-op)",
              all(v == (0, 0) for v in slot_table(h)))

    h.call(syms["fp_set_enabled"], 1)
    rc = h.call(syms["fp_gatt_enroll"])
    slots = slot_table(h)
    hit = [i for i, (hdl, cnt) in enumerate(slots)
           if hdl == FP_HANDLE_BASE and cnt == FP_HANDLE_COUNT]
    res.check("register message copies the FP descriptor into a slot",
              len(hit) == 1, "slots=%s rc=%#x" % (slots, rc))

    rc = h.call(syms["fp_gatt_unenroll"])
    slots = slot_table(h)
    res.check("unregister clears the slot",
              all(v == (0, 0) for v in slots),
              "slots=%s rc=%#x" % (slots, rc))

    # Re-enroll after unenroll lands in a slot again (idempotent
    # lifecycle the runtime toggle needs).
    h.call(syms["fp_gatt_enroll"])
    slots = slot_table(h)
    res.check("re-enroll after unenroll works",
              any(hdl == FP_HANDLE_BASE for hdl, _ in slots),
              str(slots))
    h.call(syms["fp_gatt_unenroll"])

    ok = res.summary()
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
