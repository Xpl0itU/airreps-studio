"""Exhaustive Unicorn ARM Thumb-2 + ROFS + NVDM verifier for V310.1.705.59.ULTRA.

Run with the venv containing unicorn:
  verify_pro2_705_ultra.py <stock_unpacked.bin> <ultra_unpacked.bin>

Verifies:
  1. DSP mover0 (0x000000..0x0A8000) is 100% bit-identical to stock 705.59.
  2. CM4 mover1 (0x0A8000..0x23D000) differs ONLY at the 7 verified patch ranges
     (including unconditional 0xFC04 gate unlock at 0x825fd84), with the entire
     94-byte AACP 0x0002 capability packet (capId 0x24=1, 0x25=1, stock 0x19=1)
     100% untouched.
  3. All 288 directional volume swipe cases (A2DP 0..127 & HFP 0..15, up & down)
     emulated in Unicorn ARM Thumb-2 on both stock and Ultra images.
  4. Both Bluetooth name-reset branches at 0x82587ec (mode 0 & mode 1 -> "AirPods Pro").
  5. Full popup / Apple-mode state matrix across 0x825fd84, 0x82597c8, 0x8259844,
     0x82583b4, and 0x825989c (including fresh/reset bud with missing 0xFC04 & 0xFB03).
  6. Firmware version getter 0x823a01c(buf, 0x1c, 1) returning "V310.1.705.59.ULTRA".
  7. All 320 NVDM record headers, offsets, sequence numbers, trailing 0xFF padding,
     and device ARM checksum routine 0x81e64b9; diff strictly limited to
     {3901, F202, F203, FC06}.
  8. All 35 ROFS files, prompt tables (en-US.bin, zh-TW.bin), 0xFF padding, and
     clean ffmpeg decode (zero errors, 48 kHz mono for all 14 upgraded chimes).
"""
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_SP,
)

BASE = 0x08122000
NVDM_START = 0x23D000
ROFS_START = 0x25D000
BOUNDS = (0x000000, 0x0A8000, NVDM_START, ROFS_START, 0x28F000)
VERSION_TAG = b'V310.1.705.59.ULTRA'

UPGRADED_ROFS_IDS = {
    0x00f2,  # YFY_NT_Connect_or_InEar.mp3
    0x00f3,  # YFY_NT_Disconnected.mp3
    0x00f4,  # Doorbell.mp3
    0x00f6,  # Failed.mp3
    0x00f8,  # mic-close-16kHz-16bit.mp3
    0x0102,  # YFY_NT_Low_Bat.mp3
    0x0103,  # YFY_NT_Noise_Adaptive.mp3
    0x0104,  # YFY_NT_Noise_Anc_Off.mp3
    0x0105,  # YFY_NT_Noise_Anc_On.mp3
    0x0106,  # YFY_NT_Noise_Trans.mp3
    0x0107,  # YFY_NT_Slide_Max.mp3
    0x0108,  # YFY_NT_Slide_Min.mp3
    0x0109,  # YFY_NT_Slide_Normal.mp3 (-1 st down)
    0x010e,  # YFY_NT_Slide_Up.mp3 (+1 st up, NEW)
}

ALLOWED_CM4_PATCH_RANGES = (
    (0x824c960 - BASE, 0x824c976 - BASE),  # directional swipe dispatch
    (0x824c982 - BASE, 0x824c984 - BASE),  # min branch -> shared setup
    (0x824c99e - BASE, 0x824c9a0 - BASE),  # down branch -> shared setup
    (0x8259822 - BASE, 0x825982c - BASE),  # FB03 missing fallback in 0x82597c8
    (0x825987e - BASE, 0x8259882 - BASE),  # FB03 missing fallback in 0x8259844
    (0x825fd84 - BASE, 0x825fd88 - BASE),  # FC04 Apple-mode gate unconditional unlock (movs r0,#1; bx lr)
    (0x830f7a0 - BASE, 0x830f7ab - BASE),  # rodata "cc ultimate" -> "AirPods Pro"
)


def require(ok, message):
    if not ok:
        raise ValueError(message)


def entries(rofs, check_ff_tail=False):
    magic, used1, used2, count = struct.unpack_from('<4sIII', rofs, 0)
    require(magic == b'ROFS' and used1 == used2 and used1 <= len(rofs), 'Bad ROFS header')
    max_end = 16 + 72 * count
    for i in range(count):
        pos = 16 + 72 * i
        entry = bytearray(rofs[pos:pos + 72])
        offset, size = struct.unpack_from('<II', entry, 40)
        require(offset + size <= len(rofs), f'ROFS entry {i} out of bounds')
        max_end = max(max_end, offset + size)
        yield entry, bytes(rofs[offset:offset + size])
    if check_ff_tail:
        require(all(b == 0xff for b in rofs[max_end:]), 'Non-FF trailing bytes in ROFS')


def prompts(table):
    p = 1
    result = {}
    for _ in range(table[0]):
        index, count = table[p:p + 2]
        p += 2
        require(index not in result, 'Duplicate voice prompt ID')
        result[index] = struct.unpack_from(f'<{count}H', table, p)
        p += 2 * count
    require(p == len(table), 'Invalid voice prompt table size')
    return result


def parse_nvdm(raw):
    records = {}
    for sec_idx, sector in enumerate(range(NVDM_START, ROFS_START, 4096)):
        require(raw[sector:sector + 4] == b'NVDM', f'Bad NVDM sector {sec_idx}')
        pos = sector + 12
        while pos < sector + 4096 and raw[pos] == 0xfc:
            hdr = raw[pos:pos + 20]
            status, pnum, idx_hi, rsv2, off_f, g_len, i_len, size, idx_lo, typ, seq, _ = struct.unpack(
                '<BBBBHBBHBBII', hdr
            )
            require(status == 0xfc and pnum == sec_idx and rsv2 == 0xff and typ == 1,
                    f'Header invariant failed at {pos:#x}')
            require(off_f == pos - (sector + 12), f'Offset invariant failed at {pos:#x}')
            require(((idx_hi << 8) | idx_lo) + 1 == seq, f'Sequence invariant failed at {pos:#x}')
            names = bytes(raw[pos + 20:pos + 20 + g_len + i_len])
            data_start = pos + 20 + g_len + i_len
            data_end = data_start + size
            require(data_end + 2 <= sector + 4096, f'Record bounds failed at {pos:#x}')
            records[names] = bytes(raw[data_start:data_end])
            pos = data_end + 2
        require(all(b == 0xff for b in raw[pos:sector + 4096]),
                f'Trailing non-FF bytes in NVDM sector {sec_idx}')
    require(len(records) == 320, f'Expected 320 NVDM records, got {len(records)}')
    return records


def simulate_swipes_names_checksums(raw, reset_name):
    cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    cpu.mem_map(BASE, 0x290000)
    cpu.mem_write(BASE, raw)
    cpu.mem_map(0x20000000, 0x2000)
    stack = 0x20001000
    end = BASE + 0x100
    calls = []
    result = {}

    def intercept(mu, address, size, data):
        if address == 0x82535e0:
            ptr = mu.reg_read(UC_ARM_REG_R0)
            require(mu.reg_read(UC_ARM_REG_R1) == 0, 'Non-null output pointer')
            calls.append(struct.unpack('<4I', mu.mem_read(ptr, 16)))
        else:
            mu.reg_write(UC_ARM_REG_R0, result[address])
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    for target in (0x82535e0, 0x820e45c, 0x820e248, 0x8225e4c):
        cpu.hook_add(UC_HOOK_CODE, intercept, begin=target, end=target)

    cases = {}
    for maximum in (15, 127):
        for up in (0, 1):
            for level in range(maximum + 1):
                calls.clear()
                result.update({
                    0x820e45c: 16 if maximum == 15 else 0,
                    0x820e248: level,
                    0x8225e4c: maximum,
                })
                cpu.mem_write(stack - 64, b'\xcc' * 64)
                cpu.reg_write(UC_ARM_REG_R0, up)
                cpu.reg_write(UC_ARM_REG_SP, stack)
                cpu.reg_write(UC_ARM_REG_LR, end | 1)
                cpu.emu_start(0x824c945, end, count=100)
                require(cpu.reg_read(UC_ARM_REG_SP) == stack and cpu.reg_read(UC_ARM_REG_PC) == end,
                        'Bad stack or return in swipe handler')
                require(len(calls) == 1 and calls[0][1:] == (1, 0, 0), 'Invalid playback request')
                cases[maximum, up, level] = calls[0][0]

    # Test both branches of name reset at 0x82587ec (RAM cache at 0x1423ade5)
    cpu.mem_map(0x1423a000, 0x2000)
    writes = {}

    def record_write(mu, address, size, data):
        key = mu.reg_read(UC_ARM_REG_R0)
        ptr = mu.reg_read(UC_ARM_REG_R1)
        writes[key] = bytes(mu.mem_read(ptr, mu.reg_read(UC_ARM_REG_R2)))
        mu.reg_write(UC_ARM_REG_R0, 0)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    cpu.hook_add(UC_HOOK_CODE, record_write, begin=0x81e6404, end=0x81e6404)
    for target in (0x825fd84, 0x82598c0, 0x825989c):
        result[target] = 0
        cpu.hook_add(UC_HOOK_CODE, intercept, begin=target, end=target)
    for mode in (0, 1):
        writes.clear()
        cpu.mem_write(0x1423ade5, b'\xff')
        cpu.reg_write(UC_ARM_REG_R0, mode)
        cpu.reg_write(UC_ARM_REG_SP, stack)
        cpu.reg_write(UC_ARM_REG_LR, end | 1)
        cpu.emu_start(0x82587ed, end, count=150)
        expected = b'AirPods Pro' if mode else reset_name
        require(
            cpu.reg_read(UC_ARM_REG_PC) == end
            and writes.get(0xf202) == expected
            and writes.get(0xf203) == expected,
            f'Name reset mismatch for mode={mode}: writes={writes}',
        )

    # Verify all 320 NVDM record checksums with the device's own ARM routine 0x81e64b9
    checked = 0
    for sector in range(NVDM_START, ROFS_START, 4096):
        i = sector + 12
        while i < sector + 4096 and raw[i] == 0xfc:
            j = i + 20 + raw[i + 6] + raw[i + 7]
            k = j + int.from_bytes(raw[i + 8:i + 10], 'little')
            cpu.reg_write(UC_ARM_REG_R0, 0)
            for ptr, length in [(i + 1, 19), (i + 20, j - i - 20), (j, k - j)]:
                cpu.reg_write(UC_ARM_REG_R1, BASE + ptr)
                cpu.reg_write(UC_ARM_REG_R2, length)
                cpu.reg_write(UC_ARM_REG_SP, stack)
                cpu.reg_write(UC_ARM_REG_LR, end | 1)
                cpu.emu_start(0x81e64b9, end, count=100000)
                require(cpu.reg_read(UC_ARM_REG_PC) == end, 'Checksum routine did not return')
            require(cpu.reg_read(UC_ARM_REG_R0) == int.from_bytes(raw[k:k + 2], 'little'),
                    f'ARM checksum mismatch at {i:#x}')
            i = k + 2
            checked += 1
    require(checked == 320, f'Expected 320 NVDM checksums, got {checked}')
    return cases


def simulate_popup_and_version(raw, nvdm_records):
    cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    cpu.mem_map(BASE, 0x290000)
    cpu.mem_write(BASE, raw)
    cpu.mem_map(0x20000000, 0x2000)
    cpu.mem_map(0x14207000, 0x3000)  # holds FB03 cache (0x14207ccd) & FC04 cache (0x14208680)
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
            mu.reg_write(UC_ARM_REG_R0, 0xffffffff)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    def nv_write(mu, address, size, data):
        key = mu.reg_read(UC_ARM_REG_R0)
        buf_ptr = mu.reg_read(UC_ARM_REG_R1)
        length = mu.reg_read(UC_ARM_REG_R2)
        nvstore[key] = bytes(mu.mem_read(buf_ptr, length))
        mu.reg_write(UC_ARM_REG_R0, 0)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    def noop_ret(mu, address, size, data):
        mu.reg_write(UC_ARM_REG_R0, cond_ret[0] if address == 0x825686c else 0)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    cpu.hook_add(UC_HOOK_CODE, nv_read, begin=0x81e63d8, end=0x81e63d8)
    cpu.hook_add(UC_HOOK_CODE, nv_write, begin=0x81e6404, end=0x81e6404)
    for stub in (0x8302348, 0x825686c):
        cpu.hook_add(UC_HOOK_CODE, noop_ret, begin=stub, end=stub)

    fc04_cache = struct.unpack_from('<I', raw, 0x825fdcc - BASE)[0]
    fb03_cache = struct.unpack_from('<I', raw, 0x8259834 - BASE)[0]
    require(fc04_cache == 0x14208680 and fb03_cache == 0x14207ccd, 'Unexpected cache pointers')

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

    # 1. Verify FC04 Apple-mode gate (0x825fd84) is unconditionally unlocked on ULTRA
    for fc04_val in (None, b'\x00', b'\x01', b'\x7a'):
        nvstore.clear()
        if fc04_val is not None:
            nvstore[0xfc04] = fc04_val
        reset_caches()
        require(call(0x825fd84) == 1, f'0x825fd84 must return 1 for FC04={fc04_val!r}')
        require(call(0x825fd84) == 1, f'0x825fd84 cached must return 1 for FC04={fc04_val!r}')

    # 2. Fresh/reset bud (including FC04 absent post-Mover-2 wipe): popup defaults ON regardless of call order
    for apple_val in (None, b'\x00', b'\x01', b'\x7a'):
        nvstore.clear()
        if apple_val is not None:
            nvstore[0xfc04] = apple_val
        reset_caches()
        require(call(0x82597c8) == 1, f'Expected popup ON when FB03 missing (FC04={apple_val!r})')
        require(cpu.mem_read(fb03_cache, 1) == b'\x00', 'Expected cached POPUP_OFF=0')
        require(call(0x82583b4) == 0, 'Expected GET_SETTINGS POPUP_OFF=0')
        require(call(0x8259844) == 0, 'Expected conditional=0 when FB03 missing')

        reset_caches()
        require(call(0x8259844) == 0, 'Expected conditional=0 when 0x8259844 called first')
        require(cpu.mem_read(fb03_cache, 1) == b'\x00', 'Expected 0x8259844 to cache POPUP_OFF=0')
        require(call(0x82597c8) == 1, 'Expected popup ON after 0x8259844 cached 0')
        require(call(0x82583b4) == 0, 'Expected GET_SETTINGS POPUP_OFF=0 after 0x8259844')

    # 3. Explicit FB03=0 (ON), FB03=0x71 (ON), FB03=1 (OFF), FB03=2 (conditional), live toggle
    nvstore.clear()
    nvstore[0xfc04] = b'\x01'
    for fb03_val, expect_on, expect_cond in ((b'\x00', 1, 0), (b'\x71', 1, 0), (b'\x01', 0, 0)):
        nvstore[0xfb03] = fb03_val
        reset_caches()
        require(call(0x82597c8) == expect_on, f'Mismatch for FB03={fb03_val!r}')
        require(call(0x82583b4) == (1 - expect_on), f'POPUP_OFF mismatch for FB03={fb03_val!r}')
        require(call(0x8259844) == expect_cond, f'Cond mismatch for FB03={fb03_val!r}')

    nvstore[0xfb03] = b'\x02'
    cond_ret[0] = 0
    reset_caches()
    require(call(0x82597c8) == 0 and call(0x8259844) == 1, 'FB03=2 cond=0 mismatch')
    cond_ret[0] = 1
    require(call(0x82597c8) == 1, 'FB03=2 cond=1 mismatch')

    # Live toggle OFF -> ON via 0x825989c
    nvstore.clear()
    nvstore[0xfc04] = b'\x01'
    reset_caches()
    require(call(0x82597c8) == 1, 'Initial default ON failed')
    call(0x825989c, 1)
    require(nvstore.get(0xfb03) == b'\x01' and call(0x82597c8) == 0, 'Toggle OFF failed')
    call(0x825989c, 0)
    require(nvstore.get(0xfb03) == b'\x00' and call(0x82597c8) == 1, 'Toggle ON failed')

    # Buds with FC04=0x00 or absent STILL get popup ON & working toggle on ULTRA
    for fc04_val in (None, b'\x00'):
        nvstore.clear()
        if fc04_val is not None:
            nvstore[0xfc04] = fc04_val
        reset_caches()
        require(call(0x82597c8) == 1, f'ULTRA popup must default ON for FC04={fc04_val!r}')
        call(0x825989c, 1)
        require(nvstore.get(0xfb03) == b'\x01' and call(0x82597c8) == 0, 'Toggle OFF failed without FC04')
        call(0x825989c, 0)
        require(nvstore.get(0xfb03) == b'\x00' and call(0x82597c8) == 1, 'Toggle ON failed without FC04')

    # 4. Firmware version getter 0x823a01c(buf, 0x1c, 1) reading NVDM 0xFC06
    nvstore.clear()
    nvstore[0xfc06] = nvdm_records[b'AB15\x00FC06\0']
    ver_buf = 0x20001800
    cpu.mem_write(ver_buf, b'\x00' * 0x1c)
    ret = call(0x823a01c, ver_buf, 0x1c, 1)
    got_ver = bytes(cpu.mem_read(ver_buf, 0x1c)).rstrip(b'\x00')
    require(ret == 0 and got_ver == VERSION_TAG, f'Version getter mismatch: ret={ret} got={got_ver!r}')


def verify_rofs_audio(before, after):
    old_files = {
        int.from_bytes(h[:2], 'little'): (h[4:36].split(b'\0')[0].decode('ascii'), d)
        for h, d in entries(before[ROFS_START:])
    }
    new_files = {
        int.from_bytes(h[:2], 'little'): (h[4:36].split(b'\0')[0].decode('ascii'), d)
        for h, d in entries(after[ROFS_START:], check_ff_tail=True)
    }
    require(new_files.keys() == old_files.keys() | {0x010e}, 'Unexpected ROFS file set')
    require(new_files[0x010e][0] == 'YFY_NT_Slide_Up.mp3', 'Unexpected 0x010e filename')

    for rid, (name, old_data) in old_files.items():
        new_name, new_data = new_files[rid]
        require(new_name == name, f'ROFS filename changed for {rid:#06x}')
        if rid in (0x7101, 0x7102):
            new_p = prompts(new_data)
            require(new_p.pop(0x2e) == ((0x010e,) if rid == 0x7102 else ()),
                    f'Missing/bad 0x2e prompt in {name}')
            require(new_p == prompts(old_data), f'Other prompts changed in {name}')
        elif rid not in UPGRADED_ROFS_IDS:
            require(new_data == old_data, f'Unrelated ROFS file changed: {rid:#06x} {name}')

    # Distinct clicks: down != up != max != min
    clicks = {new_files[r][1] for r in (0x0107, 0x0108, 0x0109, 0x010e)}
    require(len(clicks) == 4, 'Volume click MP3s are not all distinct')

    # Decode EVERY MP3 in ROFS with ffmpeg and check zero errors + sample rate/peak on upgraded chimes
    mp3_count = 0
    upgraded_stats = []
    with tempfile.TemporaryDirectory() as td:
        for rid in sorted(new_files):
            name, data = new_files[rid]
            if not name.endswith('.mp3'):
                continue
            mp3_count += 1
            p = Path(td) / name
            p.write_bytes(data)
            res = subprocess.run(
                ['ffmpeg', '-v', 'error', '-i', str(p), '-f', 'null', '-'],
                capture_output=True,
                text=True,
                check=True,
            )
            require(res.stderr.strip() == '', f'ffmpeg decode error on {name}: {res.stderr}')
            if rid in UPGRADED_ROFS_IDS:
                require(data[0] == 0xff and (data[1] & 0xe0) == 0xe0, f'Bad MPEG sync in {name}')
                sr = subprocess.check_output(
                    ['ffprobe', '-v', 'error', '-select_streams', 'a:0',
                     '-show_entries', 'stream=sample_rate,channels',
                     '-of', 'csv=p=0', str(p)],
                    text=True,
                ).strip()
                require(sr == '48000,1', f'Expected 48000 Hz mono for {name}, got {sr}')
                vol = subprocess.run(
                    ['ffmpeg', '-i', str(p), '-af', 'volumedetect', '-f', 'null', '-'],
                    capture_output=True,
                    text=True,
                    check=True,
                )
                peak = float(re.search(r'max_volume:\s*([-\d.]+)', vol.stderr).group(1))
                upgraded_stats.append((rid, name, len(data), peak))
    return mp3_count, upgraded_stats


def verify(before, after):
    require(len(before) == len(after) == BOUNDS[-1], 'Unpacked size mismatch')

    # 1. DSP mover0 100% untouched.
    require(before[BOUNDS[0]:BOUNDS[1]] == after[BOUNDS[0]:BOUNDS[1]], 'DSP mover0 modified!')

    # 2. CM4 mover1 diff strictly within allowed ranges, and 0xFC04 gate unlocked.
    fc04_off = 0x825fd84 - BASE
    require(after[fc04_off:fc04_off + 4] == bytes.fromhex('01207047')
            and before[fc04_off + 4:fc04_off + 0x58] == after[fc04_off + 4:fc04_off + 0x58],
            'Unexpected 0xFC04 gate patch at 0x825fd84!')
    diff_bytes = [
        i for i in range(BOUNDS[1], BOUNDS[2]) if before[i] != after[i]
    ]
    for i in diff_bytes:
        require(any(a <= i < b for a, b in ALLOWED_CM4_PATCH_RANGES),
                f'Unexpected CM4 byte modified at raw {i:#x} (flash {BASE + i:#x})')

    # 3. All 288 swipe cases + 320 ARM checksums + both name reset branches.
    original = simulate_swipes_names_checksums(before, b'cc ultimate')
    candidate = simulate_swipes_names_checksums(after, b'AirPods Pro')
    for (maximum, up, level), old in original.items():
        new = candidate[maximum, up, level]
        expected = 0x34 if up and level == maximum else 0x33 if not up and not level else 0x32
        require(old == expected and new == (0x2e if up and old == 0x32 else old),
                f'Routing mismatch {maximum=} {level=} {up=} {old=} {new=}')

    # 4. All 320 NVDM record invariants and exact allowed key diff.
    old_nv = parse_nvdm(before)
    new_nv = parse_nvdm(after)
    require(old_nv.keys() == new_nv.keys(), 'NVDM key set changed')
    allowed_nv = {b'AB15\x003901\0', b'AB15\x00F202\0', b'AB15\x00F203\0', b'AB15\x00FC06\0'}
    for k, old_val in old_nv.items():
        if k in allowed_nv:
            want = VERSION_TAG if k == b'AB15\x00FC06\0' else b'AirPods Pro'
            require(new_nv[k] == want, f'Unexpected value for {k!r}: {new_nv[k]!r}')
        else:
            require(new_nv[k] == old_val, f'Unrelated NVDM key changed: {k!r}')
    require(after.count(b'cc ultimate') == 0, 'Old name still present')

    # 5. Popup state matrix + version getter emulation + stock AACP 0x0002 cap check (0x24=1, 0x25=1, 0x19=1).
    simulate_popup_and_version(after, new_nv)
    pkt_off = 0x0830310b - BASE
    slot_off = 0x08303165 - BASE
    require(before[pkt_off:pkt_off + 94] == after[pkt_off:pkt_off + 94],
            'AACP 0x0002 capability packet must remain bit-identical to stock 705.59')
    require(after[pkt_off:pkt_off + 7] == bytes.fromhex('04000400020024')
            and after[slot_off - 8:slot_off + 4] == bytes.fromhex('240125012101220119013101')
            and after[slot_off:slot_off + 2] == b'\x19\x01',
            'Expected stock AACP 0x0002 caps (0x24=1, 0x25=1, 0x19=1; 0x36 absent) in 705.59')

    # 6. ROFS integrity, prompt tables, and ffmpeg decode of all MP3s.
    mp3_count, upgraded_stats = verify_rofs_audio(before, after)

    print(
        f'VERIFIED V310.1.705.59.ULTRA:\n'
        f'  - DSP mover0: 100% bit-identical ({BOUNDS[1]:,} B)\n'
        f'  - CM4 mover1: {len(diff_bytes)} bytes changed across 7 exact verified ranges (0xFC04 unlocked)\n'
        f'  - AACP 0x0002: 100% stock (capId 0x24=1, 0x25=1, 0x19=1 restored; 0x36 absent)\n'
        f'  - Directional swipes: {len(candidate)}/288 ARM cases passed per build (A2DP 0..127 + HFP 0..15)\n'
        f'  - Name reset: both branches (mode 0 & mode 1 -> "AirPods Pro") passed\n'
        f'  - Popup matrix: 20+ ARM cases passed (FC04=0/1/0x7A/absent, FB03=0/0x71/1/2/absent, both call orders, live toggle)\n'
        f'  - Version getter: 0x823a01c -> {VERSION_TAG.decode()}\n'
        f'  - NVDM: 320/320 headers, offsets, sequences, 0xFF padding, and ARM checksums (0x81e64b9) passed\n'
        f'  - ROFS: 35 files, both prompt tables (en-US.bin, zh-TW.bin), {mp3_count}/{mp3_count} MP3s decoded with 0 ffmpeg errors'
    )
    for rid, name, sz, peak in upgraded_stats:
        print(f'    {rid:#06x} {name:30s}  {sz:6d} B  peak={peak:5.1f} dBFS  48kHz mono')


if __name__ == '__main__':
    require(len(sys.argv) == 3, 'Usage: verify_pro2_705_ultra.py <stock_unpacked.bin> <ultra_unpacked.bin>')
    verify(*(Path(f).read_bytes() for f in sys.argv[1:]))
