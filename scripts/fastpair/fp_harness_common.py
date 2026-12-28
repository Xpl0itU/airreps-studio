"""Shared Unicorn scaffolding for the Fast Pair P1 gate probes and battery.

Loads the S865 stock raw image, maps sysram/RAM, installs per-address
stock-function stubs (Python mocks that record every call), and provides a
`call()` helper that runs a stock or module function to completion.

Modelled on scripts/magicpairing/unicorn_harness.py (the MagicPairing
battery precedent). Stock addresses below are S865 (V310.1.865.10).
"""
import struct
import sys

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE
from unicorn.arm_const import (
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
    UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
    UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
    UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC,
)

RAW_PATH = "/home/hatch/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
RAW_BASE = 0x08122000          # raw file offset 0 maps to this VMA (S865)
FLASH_BASE = 0x08000000
FLASH_SIZE = 0x1000000
SYSRAM_BASE = 0x14000000       # GAP ctx 0x14241518, GATTS table 0x14232566
SYSRAM_SIZE = 0x400000
RAM_BASE = 0x20000000
RAM_SIZE = 0x100000
TRAP = 0x200FF000              # return target; emu_start stops here
STACK_TOP = 0x200F0000
HEAP_BASE = 0x20080000
HEAP_SIZE = 0x60000

REGS = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
        UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
        UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11]


class Harness:
    def __init__(self):
        self.uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        uc = self.uc
        uc.mem_map(FLASH_BASE, FLASH_SIZE)
        img = open(RAW_PATH, "rb").read()
        uc.mem_write(RAW_BASE, img)
        uc.mem_map(SYSRAM_BASE, SYSRAM_SIZE)
        uc.mem_map(RAM_BASE, RAM_SIZE)
        self.heap = HEAP_BASE
        self.calls = []        # (name, r0, r1, r2, r3) for every stub hit
        self.stubs = {}        # addr -> (name, fn)

    # -- memory helpers -------------------------------------------------
    def alloc(self, size, align=8):
        p = (self.heap + align - 1) & ~(align - 1)
        self.heap = p + ((size + align - 1) & ~(align - 1))
        if self.heap > HEAP_BASE + HEAP_SIZE:
            raise RuntimeError("harness heap exhausted")
        self.uc.mem_write(p, b"\x00" * size)
        return p

    def rd(self, addr, size):
        return bytes(self.uc.mem_read(addr, size))

    def rd32(self, addr):
        return struct.unpack("<I", self.rd(addr, 4))[0]

    def rd16(self, addr):
        return struct.unpack("<H", self.rd(addr, 2))[0]

    def rd8(self, addr):
        return self.rd(addr, 1)[0]

    def wr(self, addr, data):
        self.uc.mem_write(addr, data)

    def wr32(self, addr, val):
        self.uc.mem_write(addr, struct.pack("<I", val))

    def wr16(self, addr, val):
        self.uc.mem_write(addr, struct.pack("<H", val))

    # -- stubs ----------------------------------------------------------
    def stub(self, addr, name, fn):
        """fn(harness, regs) -> return value in r0. Runs instead of the
        stock function at `addr`; control returns to the caller."""
        self.stubs[addr] = (name, fn)

        def hook(uc, address, size, _ud, _addr=addr):
            nm, f = self.stubs[_addr]
            regs = [uc.reg_read(r) for r in REGS]
            self.calls.append((nm, regs[0], regs[1], regs[2], regs[3]))
            ret = f(self, regs)
            uc.reg_write(UC_ARM_REG_R0, ret if ret is not None else 0)
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

        self.uc.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr + 2)

    def stub_log(self, addr, name):
        self.stub(addr, name, lambda h, regs: 0)

    def calls_named(self, name):
        return [c for c in self.calls if c[0] == name]

    # -- calling --------------------------------------------------------
    def call(self, addr, r0=0, r1=0, r2=0, r3=0, stack_args=(), timeout_us=20_000_000):
        uc = self.uc
        sp = STACK_TOP - 0x100
        for i, v in enumerate(stack_args):
            self.wr32(sp + 4 * i, v)
        uc.reg_write(UC_ARM_REG_SP, sp)
        uc.reg_write(UC_ARM_REG_R0, r0)
        uc.reg_write(UC_ARM_REG_R1, r1)
        uc.reg_write(UC_ARM_REG_R2, r2)
        uc.reg_write(UC_ARM_REG_R3, r3)
        uc.reg_write(UC_ARM_REG_LR, TRAP | 1)
        uc.emu_start(addr | 1, TRAP, timeout=timeout_us)
        return uc.reg_read(UC_ARM_REG_R0)


# Stock S865 addresses used across the P1 gates (verified from the raw
# image by Task JL and by the JZ gate probes; see RESULTS-JZ.md).
STOCK = {
    "log": 0x081FC2E4,          # variadic log sink
    "log_err": 0x081FC310,      # error log sink
    "lock": 0x082832D0,         # GAP lock acquire
    "unlock": 0x082832EC,       # GAP lock release
    "pool_new": 0x082822E4,     # request-object constructor (class, size)
    "pool_alloc": 0x082828F4,   # named pool alloc (class, name, size)
    "pool_free": 0x0828298C,    # pool free (class, ptr, name, size)
    "rollback": 0x082824B0,     # config-object rollback/free
    "memset": 0x0828380C,       # memset(dst, val, n)
    "memcpy": 0x08283798,       # memcpy(dst, src, n)
    "list_insert": 0x08281EA4,  # list_insert(cell_addr, node, flag)
    "list_find": 0x08281EF2,    # list_find(head, comparator, key=[node+4])
    "adv_set_config": 0x082745AC,  # per-selector config copy into a set
    "adv_schedule": 0x082743C4,    # gap_le_adv_schedule
    "adv_remove_set": 0x08273B50,  # per-set teardown by handle
    "list_op_08274398": 0x08274398,
    "gap_ctx": 0x14241518,
    "allocate_adv_set": 0x08274788,
    "clear_adv_set": 0x08273E20,
}


def install_common_stubs(h):
    """Stubs shared by the gate probes: logging, locking, memory, lists."""
    h.stub_log(STOCK["log"], "log")
    h.stub_log(STOCK["log_err"], "log_err")
    h.stub_log(STOCK["lock"], "lock")
    h.stub_log(STOCK["unlock"], "unlock")

    def _memset(hh, regs):
        dst, val, n = regs[0], regs[1] & 0xFF, regs[2]
        if n:
            hh.wr(dst, bytes([val]) * n)
        return dst
    h.stub(STOCK["memset"], "memset", _memset)

    def _memcpy(hh, regs):
        dst, src, n = regs[0], regs[1], regs[2]
        if n:
            hh.wr(dst, hh.rd(src, n))
        return dst
    h.stub(STOCK["memcpy"], "memcpy", _memcpy)

    def _insert(hh, regs):
        cell, node = regs[0], regs[1]
        hh.wr32(node, hh.rd32(cell))
        hh.wr32(cell, node)
        return 0
    h.stub(STOCK["list_insert"], "list_insert", _insert)

    def _find(hh, regs):
        node, key = regs[0], regs[2] & 0xFF
        while node:
            if hh.rd8(node + 4) == key:
                return node
            node = hh.rd32(node)
        return 0
    h.stub(STOCK["list_find"], "list_find", _find)


def install_rom_stubs(h):
    """Map the mask-ROM window and the ROM-RAM window, and stub the two
    ROM functions the stock code reaches through import thunks:
      thunk 0x08309DE0 -> ROM 0x04000378  memcpy(dst, src, n)
      thunk 0x08309260 -> ROM 0x040039C4  log (variadic, no-op here)
    The ROM itself is not in the corpus; both stubs implement the exact
    observable semantics the callers rely on."""
    h.uc.mem_map(0x04000000, 0x100000)
    h.uc.mem_map(0x04200000, 0x100000)

    def _rom_memcpy(hh, regs):
        dst, src, n = regs[0], regs[1], regs[2]
        if n:
            hh.wr(dst, hh.rd(src, n))
        return dst
    h.stub(0x04000378, "rom_memcpy", _rom_memcpy)
    h.stub_log(0x040039C4, "rom_log")


class Results:
    def __init__(self, title):
        self.title = title
        self.rows = []

    def check(self, name, ok, detail=""):
        self.rows.append((name, bool(ok), detail))
        print(("PASS " if ok else "FAIL ") + name + ((" -- " + detail) if detail else ""))
        return ok

    def summary(self):
        npass = sum(1 for _, ok, _ in self.rows if ok)
        print("== %s: %d/%d checks passed" % (self.title, npass, len(self.rows)))
        return npass == len(self.rows)
