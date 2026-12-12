"""Verify the unpacked Ultra click and directional images with Unicorn ARM emulation."""
from pathlib import Path
import struct
import sys
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP,
                               UC_ARM_REG_LR, UC_ARM_REG_PC)
from build_directional import BASE, ROFS, entries, require


def simulate(raw, reset_name):
    cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    cpu.mem_map(BASE, 0x298000)
    cpu.mem_write(BASE, raw)
    cpu.mem_map(0x20000000, 0x2000)
    stack = 0x20001000
    end = BASE + 0x100
    calls = []
    result = {}

    def intercept(mu, address, size, data):
        if address == 0x8256ac0:
            ptr = mu.reg_read(UC_ARM_REG_R0)
            require(mu.reg_read(UC_ARM_REG_R1) == 0, 'Non-null output pointer')
            calls.append(struct.unpack('<4I', mu.mem_read(ptr, 16)))
        else:
            mu.reg_write(UC_ARM_REG_R0, result[address])
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    for target in (0x8256ac0, 0x820e47c, 0x820e268, 0x8225e6c):
        cpu.hook_add(UC_HOOK_CODE, intercept, begin=target, end=target)
    cases = {}
    for maximum in (15, 127):
        for up in (0, 1):
            for level in range(maximum+1):
                calls.clear()
                result.update({0x820e47c: 16 if maximum == 15 else 0, 0x820e268: level, 0x8225e6c: maximum})
                cpu.mem_write(stack-64, b'\xcc'*64)
                cpu.reg_write(UC_ARM_REG_R0, up)
                cpu.reg_write(UC_ARM_REG_SP, stack)
                cpu.reg_write(UC_ARM_REG_LR, end | 1)
                cpu.emu_start(0x824fe25, end, count=100)
                require(cpu.reg_read(UC_ARM_REG_SP) == stack and cpu.reg_read(UC_ARM_REG_PC) == end,
                        'Bad stack or return')
                require(len(calls) == 1 and calls[0][1:] == (1, 0, 0), 'Invalid playback request')
                cases[maximum, up, level] = calls[0][0]
    # Run both branches of the name reset, mocking only I/O and mode helpers.
    cpu.mem_map(0x1423b000, 4096)
    writes = {}

    def record_write(mu, address, size, data):
        key = mu.reg_read(UC_ARM_REG_R0)
        ptr = mu.reg_read(UC_ARM_REG_R1)
        writes[key] = bytes(mu.mem_read(ptr, mu.reg_read(UC_ARM_REG_R2)))
        mu.reg_write(UC_ARM_REG_R0, 0)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    cpu.hook_add(UC_HOOK_CODE, record_write, begin=0x81e640c, end=0x81e640c)
    for target in (0x8263b0c, 0x825cea4, 0x825ce80):
        result[target] = 0
        cpu.hook_add(UC_HOOK_CODE, intercept, begin=target, end=target)
    for mode in (0, 1):
        writes.clear()
        cpu.reg_write(UC_ARM_REG_R0, mode)
        cpu.reg_write(UC_ARM_REG_LR, end | 1)
        cpu.emu_start(0x825bdc9, end, count=150)
        expected = b'AirPods Pro' if mode else reset_name
        require(cpu.reg_read(UC_ARM_REG_PC) == end and
                writes.get(0xf202) == writes.get(0xf203) == expected, 'Name reset mismatch')
    # Run the device's own checksum routine on each record, including the three names.
    checked = 0
    for sector in range(0x245000, ROFS, 4096):
        i = sector + 12
        while i < sector+4096 and raw[i] == 0xfc:
            j = i + 20 + raw[i+6] + raw[i+7]
            k = j + int.from_bytes(raw[i+8:i+10], 'little')
            cpu.reg_write(UC_ARM_REG_R0, 0)
            for ptr, length in [(i+1,19), (i+20,j-i-20), (j,k-j)]:
                cpu.reg_write(UC_ARM_REG_R1, BASE+ptr)
                cpu.reg_write(UC_ARM_REG_R2, length)
                cpu.reg_write(UC_ARM_REG_LR, end | 1)
                cpu.emu_start(0x81e64c1, end, count=100000)
                require(cpu.reg_read(UC_ARM_REG_PC) == end, 'Checksum routine did not return')
            require(cpu.reg_read(UC_ARM_REG_R0) == int.from_bytes(raw[k:k+2], 'little'), 'Bad checksum')
            i = k+2
            checked += 1
    require(checked == 320, 'Missing records')
    return cases


def prompts(table):
    p = 1
    result = {}
    for _ in range(table[0]):
        index, count = table[p:p+2]
        p += 2
        require(index not in result, 'Duplicate voice ID')
        result[index] = struct.unpack_from(f'<{count}H', table, p)
        p += 2*count
    require(p == len(table), 'Invalid table size')
    return result


def verify(before, after):
    original, candidate = simulate(before, b'cc ultimate'), simulate(after, b'AirPods Pro')
    for (maximum, up, level), old in original.items():
        new = candidate[maximum, up, level]
        expected = 0x34 if up and level == maximum else 0x33 if not up and not level else 0x32
        require(old == expected and new == (0x2e if up and old == 0x32 else old), f'Routing mismatch {maximum=} {level=} {up=} {old=} {new=}')
    old_files, new_files = [{int.from_bytes(h[:2], 'little'): d for h,d in entries(r[ROFS:])}
                            for r in (before, after)]
    require(new_files.keys() == old_files.keys() | {0x10e}, 'Unexpected file set')
    for key, data in old_files.items():
        if key in (0x7101, 0x7102):
            new = prompts(new_files[key])
            require(new.pop(0x2e) == ((0x10e,) if key == 0x7102 else ()), 'Missing up prompt')
            require(new == prompts(data), 'Other prompts changed')
        elif key != 0x109:
            require(new_files[key] == data, 'Unrelated file changed')
    require(len({old_files[0x109],new_files[0x109],new_files[0x10e]}) == 3, 'Identical clicks')
    require(after.count(b'cc ultimate') == 0, 'Old name still present')
    print(f'Passed {len(candidate)} swipe cases per build, 320 checksums per build, both name reset branches and both prompt tables')


if __name__ == '__main__':
    verify(*(Path(f).read_bytes() for f in sys.argv[1:]))
