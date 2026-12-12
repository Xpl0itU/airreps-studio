"""Verify the unpacked Ultra Launch image against the Ultra click base with Unicorn ARM emulation.

Checks:
  - 288 directional volume swipe cases (A2DP 0..127 & HFP 0..15, up & down) per build
  - Both name-reset branches (0x825bdc8 mode 0 & mode 1 -> "AirPods Pro")
  - Popup/Apple-mode state matrix across 0x8263b0c, 0x825cdb4, 0x825ce28, 0x825b978, 0x825ce80
    (including fresh/reset bud with missing 0xFB03 defaulting to popup ON regardless of call order)
  - Firmware version getter 0x823a03c(buf, 0x1c, 1) returning "V310.1.865.10.ULTRA"
  - All 320 NVDM record headers, offsets, sequence numbers, trailing 0xFF padding, and
    device ARM checksum routine 0x81e64c1; exact diff limited to {3901, F202, F203, FC06}
  - All 35 ROFS files and both prompt tables (en-US.bin, zh-TW.bin)
  - mover0 (DSP binary) bit-identical to base
"""
from pathlib import Path
import struct
import sys

from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_SP,
)

from build_directional import BASE, BOUNDS, ROFS, entries, require
from build_ultra_launch import VERSION_TAG
from verify_directional import prompts, simulate


def parse_nvdm(raw):
    records = {}
    for sec_idx, sector in enumerate(range(BOUNDS[2], ROFS, 4096)):
        require(raw[sector:sector+4] == b'NVDM', f'Bad NVDM sector {sec_idx}')
        pos = sector + 12
        while pos < sector + 4096 and raw[pos] == 0xfc:
            hdr = raw[pos:pos+20]
            status, pnum, idx_hi, rsv2, off_f, g_len, i_len, size, idx_lo, typ, seq, _ = struct.unpack(
                '<BBBBHBBHBBII', hdr)
            require(status == 0xfc and pnum == sec_idx and rsv2 == 0xff and typ == 1,
                    f'Header invariant failed at {pos:#x}')
            require(off_f == pos - (sector + 12), f'Offset invariant failed at {pos:#x}')
            require(((idx_hi << 8) | idx_lo) + 1 == seq, f'Sequence invariant failed at {pos:#x}')
            names = bytes(raw[pos+20:pos+20+g_len+i_len])
            data_start = pos + 20 + g_len + i_len
            data_end = data_start + size
            require(data_end + 2 <= sector + 4096, f'Record bounds failed at {pos:#x}')
            records[names] = bytes(raw[data_start:data_end])
            pos = data_end + 2
        require(all(b == 0xff for b in raw[pos:sector+4096]),
                f'Trailing non-FF bytes in NVDM sector {sec_idx}')
    require(len(records) == 320, f'Expected 320 NVDM records, got {len(records)}')
    return records


def simulate_popup_and_version(raw, nvdm_records):
    cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    cpu.mem_map(BASE, 0x298000)
    cpu.mem_write(BASE, raw)
    cpu.mem_map(0x20000000, 0x2000)
    cpu.mem_map(0x14207000, 0x3000)  # holds FC04 cache (0x142082f0) & FB03 cache (0x14207d1d)
    stack = 0x20001000
    end = BASE + 0x100

    nvstore = {}
    cond_ret = [0]

    def nv_read(mu, address, size, data):
        key = mu.reg_read(UC_ARM_REG_R0)
        buf_ptr = mu.reg_read(UC_ARM_REG_R1)
        len_ptr = mu.reg_read(UC_ARM_REG_R2)
        max_len = struct.unpack('<I', mu.mem_read(len_ptr, 4))[0]
        if key in nvstore:
            val = nvstore[key]
            require(len(val) <= max_len, f'Buffer overflow on NVKEY {key:#x}: {len(val)} > {max_len}')
            mu.mem_write(buf_ptr, val)
            mu.mem_write(len_ptr, struct.pack('<I', len(val)))
            mu.reg_write(UC_ARM_REG_R0, 0)
        else:
            mu.reg_write(UC_ARM_REG_R0, 0xffffffff)  # NVKEY not found
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    def nv_write(mu, address, size, data):
        key = mu.reg_read(UC_ARM_REG_R0)
        buf_ptr = mu.reg_read(UC_ARM_REG_R1)
        length = mu.reg_read(UC_ARM_REG_R2)
        nvstore[key] = bytes(mu.mem_read(buf_ptr, length))
        mu.reg_write(UC_ARM_REG_R0, 0)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    def noop_ret(mu, address, size, data):
        mu.reg_write(UC_ARM_REG_R0, cond_ret[0] if address == 0x8259d58 else 0)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    cpu.hook_add(UC_HOOK_CODE, nv_read, begin=0x81e63e0, end=0x81e63e0)
    cpu.hook_add(UC_HOOK_CODE, nv_write, begin=0x81e640c, end=0x81e640c)
    for stub in (0x8309260, 0x8259d58):
        cpu.hook_add(UC_HOOK_CODE, noop_ret, begin=stub, end=stub)

    fc04_cache = struct.unpack_from('<I', raw, (((0x8263b0e + 4) & ~3) + 0x44) - BASE)[0]
    fb03_cache = struct.unpack_from('<I', raw, (((0x825cdbc + 4) & ~3) + 0x58) - BASE)[0]

    def reset_caches():
        cpu.mem_write(fc04_cache, b'\xff')
        cpu.mem_write(fb03_cache, b'\xff')

    def call(addr, r0=0, r1=0, r2=0):
        cpu.reg_write(UC_ARM_REG_R0, r0)
        cpu.reg_write(UC_ARM_REG_R1, r1)
        cpu.reg_write(UC_ARM_REG_R2, r2)
        cpu.reg_write(UC_ARM_REG_SP, stack)
        cpu.reg_write(UC_ARM_REG_LR, end | 1)
        cpu.emu_start(addr | 1, end, count=200)
        require(cpu.reg_read(UC_ARM_REG_SP) == stack and cpu.reg_read(UC_ARM_REG_PC) == end,
                f'Bad return from {addr:#x}')
        return cpu.reg_read(UC_ARM_REG_R0)

    # 1. Verify FC04 Apple-mode gate (0x8263b0c) is unconditionally unlocked on ULTRA
    for fc04_val in (None, b'\x00', b'\x7a'):
        nvstore.clear()
        if fc04_val is not None:
            nvstore[0xfc04] = fc04_val
        reset_caches()
        require(call(0x8263b0c) == 1, f'0x8263b0c must return 1 for FC04={fc04_val!r}')
        require(call(0x8263b0c) == 1, f'0x8263b0c cached must return 1 for FC04={fc04_val!r}')

    # 2. Fresh/reset bud (BOTH FC04 and FB03 absent, matching post-Mover-2 NVDM wipe):
    #    popup MUST default ON regardless of call order
    nvstore.clear()
    reset_caches()
    require(call(0x825cdb4) == 1, 'Expected popup ON when FC04 & FB03 missing (cdb4 first)')
    require(cpu.mem_read(fb03_cache, 1) == b'\x00', 'Expected cached POPUP_OFF=0')
    require(call(0x825b978) == 0, 'Expected GET_SETTINGS[3] POPUP_OFF=0')
    require(call(0x825ce28) == 0, 'Expected conditional=0 when FB03 missing')

    # Same test calling 0x825ce28 FIRST before 0x825cdb4
    reset_caches()
    require(call(0x825ce28) == 0, 'Expected conditional=0 when ce28 called first')
    require(cpu.mem_read(fb03_cache, 1) == b'\x00', 'Expected ce28 to cache POPUP_OFF=0')
    require(call(0x825cdb4) == 1, 'Expected popup ON after ce28 cached 0')
    require(call(0x825b978) == 0, 'Expected GET_SETTINGS[3] POPUP_OFF=0 after ce28')

    # 3. Explicit FB03=0 (ON), FB03=1 (OFF), FB03=2 (conditional), and live toggle via 0x825ce80
    for fb03_val, expect_on, expect_cond in ((b'\x00', 1, 0), (b'\x01', 0, 0)):
        nvstore[0xfb03] = fb03_val
        reset_caches()
        require(call(0x825cdb4) == expect_on, f'Mismatch for FB03={fb03_val!r}')
        require(call(0x825b978) == (1 - expect_on), f'POPUP_OFF mismatch for FB03={fb03_val!r}')
        require(call(0x825ce28) == expect_cond, f'Cond mismatch for FB03={fb03_val!r}')

    nvstore[0xfb03] = b'\x02'
    cond_ret[0] = 0
    reset_caches()
    require(call(0x825cdb4) == 0 and call(0x825ce28) == 1, 'FB03=2 cond=0 mismatch')
    cond_ret[0] = 1
    require(call(0x825cdb4) == 1, 'FB03=2 cond=1 mismatch')

    # Live toggle OFF -> ON via 0x825ce80
    nvstore.clear()
    nvstore[0xfc04] = b'\x7a'
    reset_caches()
    require(call(0x825cdb4) == 1, 'Initial default ON failed')
    call(0x825ce80, 1)
    require(nvstore.get(0xfb03) == b'\x01' and call(0x825cdb4) == 0, 'Toggle OFF failed')
    call(0x825ce80, 0)
    require(nvstore.get(0xfb03) == b'\x00' and call(0x825cdb4) == 1, 'Toggle ON failed')

    # Stock FlyCC bud with FC04=0x00 or missing STILL gets popup ON & working toggle on ULTRA
    for fc04_val in (None, b'\x00'):
        nvstore.clear()
        if fc04_val is not None:
            nvstore[0xfc04] = fc04_val
        reset_caches()
        require(call(0x825cdb4) == 1, f'ULTRA popup must default ON for FC04={fc04_val!r}')
        call(0x825ce80, 1)
        require(nvstore.get(0xfb03) == b'\x01' and call(0x825cdb4) == 0, 'Toggle OFF failed without FC04')
        call(0x825ce80, 0)
        require(nvstore.get(0xfb03) == b'\x00' and call(0x825cdb4) == 1, 'Toggle ON failed without FC04')

    # 4. Firmware version getter 0x823a03c(buf, 0x1c, 1) reading NVDM 0xFC06
    nvstore.clear()
    nvstore[0xfc06] = nvdm_records[b'AB15\x00FC06\0']
    ver_buf = 0x20001800
    cpu.mem_write(ver_buf, b'\x00' * 0x1c)
    ret = call(0x823a03c, ver_buf, 0x1c, 1)
    got_ver = bytes(cpu.mem_read(ver_buf, 0x1c)).rstrip(b'\x00')
    require(ret == 0 and got_ver == VERSION_TAG, f'Version getter mismatch: ret={ret} got={got_ver!r}')


def verify(before, after):
    # DSP mover0 must be 100% untouched.
    require(before[BOUNDS[0]:BOUNDS[1]] == after[BOUNDS[0]:BOUNDS[1]], 'DSP mover0 modified!')

    # 1. All 288 swipe cases + 320 ARM checksums + both name reset branches.
    original = simulate(before, b'cc ultimate')
    candidate = simulate(after, b'AirPods Pro')
    for (maximum, up, level), old in original.items():
        new = candidate[maximum, up, level]
        expected = 0x34 if up and level == maximum else 0x33 if not up and not level else 0x32
        require(old == expected and new == (0x2e if up and old == 0x32 else old),
                f'Routing mismatch {maximum=} {level=} {up=} {old=} {new=}')

    # 2. All 320 NVDM record invariants and exact allowed key diff.
    old_nv = parse_nvdm(before)
    new_nv = parse_nvdm(after)
    require(old_nv.keys() == new_nv.keys(), 'NVDM key set changed')
    allowed = {b'AB15\x003901\0', b'AB15\x00F202\0', b'AB15\x00F203\0', b'AB15\x00FC06\0'}
    for k, old_val in old_nv.items():
        if k in allowed:
            want = VERSION_TAG if k == b'AB15\x00FC06\0' else b'AirPods Pro'
            require(new_nv[k] == want, f'Unexpected value for {k!r}: {new_nv[k]!r}')
        else:
            require(new_nv[k] == old_val, f'Unrelated NVDM key changed: {k!r}')
    require(after.count(b'cc ultimate') == 0, 'Old name still present')

    # 3. Popup state matrix + version getter emulation + AACP 0x0002 capId 0x36 check.
    simulate_popup_and_version(after, new_nv)
    pkt_off = 0x0830ae32 - BASE
    slot_off = 0x0830ae8c - BASE
    old_pkt = before[pkt_off:pkt_off + 100]
    new_pkt = after[pkt_off:pkt_off + 100]
    require(before[slot_off:slot_off + 2] == b'\x19\x01' and after[slot_off:slot_off + 2] == b'\x36\x01',
            'AACP 0x0002 capId 0x19 -> 0x36 patch missing')
    require(old_pkt[:slot_off - pkt_off] == new_pkt[:slot_off - pkt_off]
            and old_pkt[slot_off - pkt_off + 1:] == new_pkt[slot_off - pkt_off + 1:],
            'Unexpected diff inside AACP 0x0002 capabilities packet')

    # 4. All 35 ROFS files and both prompt tables.
    old_files, new_files = [
        {int.from_bytes(h[:2], 'little'): d for h, d in entries(r[ROFS:])}
        for r in (before, after)
    ]
    require(new_files.keys() == old_files.keys() | {0x10e}, 'Unexpected ROFS file set')
    for key, data in old_files.items():
        if key in (0x7101, 0x7102):
            new = prompts(new_files[key])
            require(new.pop(0x2e) == ((0x10e,) if key == 0x7102 else ()), 'Missing up prompt')
            require(new == prompts(data), 'Other prompts changed')
        elif key != 0x109:
            require(new_files[key] == data, 'Unrelated ROFS file changed')
    require(len({old_files[0x109], new_files[0x109], new_files[0x10e]}) == 3, 'Identical clicks')

    print(
        f'Passed {len(candidate)} swipe cases per build, 320 NVDM headers + ARM checksums per build, '
        'both name reset branches, full popup default-ON state matrix (13 ARM cases), '
        f'version getter ({VERSION_TAG.decode()}), untouched DSP mover0, and both prompt tables'
    )


if __name__ == '__main__':
    verify(*(Path(f).read_bytes() for f in sys.argv[1:]))
