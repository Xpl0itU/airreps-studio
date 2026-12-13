"""Exhaustive Unicorn ARM Thumb-2 + MagicPairing + ROFS + NVDM verifier for V310.1.605.27.ULTRA.v1.5.0.

Run with an environment containing unicorn and cryptography:
  verify_airpods4_605_ultra.py <stock_unpacked.bin> <ultra_unpacked.bin> [ultra_fota.bin]

Verifies:
  1. Optional FOTA outer package header SHA-256, TLV 0x0013 version tag, TLV 0x0020 chip tag
     (AB1571AM_Earbuds), and all 4 mover SHA-256s in TLV 0x0014.
  2. DSP mover0 (0x000000..0x0BE000) is 100% bit-identical to stock 605.27.
  3. CM4 mover1 (0x0BE000..0x257000) differs ONLY at the verified patch ranges, with the
     entire 68-byte stock AACP 0x0002 capability packet (0x08306F68: capId 0x24=1, 0x25=1,
     0x19=1; no 0x36) 100% untouched.
  4. Full MagicPairing CID 0x0030 ARM Thumb-2 emulation:
     - Boot init (0x08259A3E -> mp_init_hook): TRNG keygen, NVKEY 0xFC20 save, AWS 0x5A sync,
       L2CAP CID 0x0030 registration at 0x1424100A, BLE RPA rotation matching ah(IRK, prand).
     - InfoRsp bit 48 (0x082799C8 -> mp_write_info_rsp_hi).
     - AACP unknown-op trampoline (0x08259590): 0x0030 RequestKeys, 0x0031 SendKeys, 0x0032
       DeleteKeys, and fallback to AACP_UNK_RESUME (0x08259594) for unknown opcodes.
     - AACP 0x0031 send hook (0x08259944 -> mp_aacp_send_0031_hook).
     - Complete CID 0x0030 handshake (Msg 1 -> Msg 2 -> Msg 3 -> Msg 4) with RFC 5297 AES-SIV,
       key ratcheting (+3 jump), tampered SIV rejection, and KDF3 link-key caching.
     - Dynamic bt_gap_get_link_key hook (0x0821F224): returns KDF3 link key for MagicPaired
       host and falls through to stock 0x0821F16C for Classic hosts.
     - Partner AWS RX trampoline (0x0825A560): handles 0x5A without echo, resumes stock
       0x0825A564 for other event IDs.
     - BLE ADV encrypt hook (0x0825DEC0): AES-128-ECB with acc_enc_key + periodic RPA rotation.
     - ATCI AT+EAUDIO stub (0x0830D8CC): returns 1 cleanly.
  5. All 288 directional volume click cases (0x0824E2CC, A2DP 0..127 & HFP 0..15, up & down).
  6. Both Bluetooth name-reset branches at 0x0825A830 (mode 0 & mode 1 -> exact 7-byte "AirPods").
  7. Full popup / Apple-mode state matrix across 0x08261EE0, 0x0825B864, 0x0825B8D8, 0x0825A3F8,
     and 0x0825B930.
  8. Firmware version getter 0x0823B948(buf, 0x1c, 1) returning "V310.1.605.27.ULTRA.v1.5.0".
  9. All 357 NVDM record headers, offsets, sequences, trailing 0xFF padding, and device ARM
     checksum routine 0x081E64F9; diff strictly limited to {3901, F202, F203, FC06}.
 10. All 35 ROFS files, prompt tables (en-US.bin, zh-TW.bin), 0xFF padding, exact SHA-256,
     and clean ffmpeg decode (zero errors, 48 kHz mono for all 14 upgraded chimes).
"""
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import (
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_R4,
    UC_ARM_REG_R5,
    UC_ARM_REG_R6,
    UC_ARM_REG_SP,
)

from build_airpods4_605_ultra import (
    BASE,
    BOUNDS,
    CAVE_FLASH_START,
    CAVE_LEN,
    NVDM_RECORD_COUNT,
    NVDM_START,
    ROFS_START,
    ULTRA_ROFS_SHA,
    VERSION_TAG,
    mover_hashes,
)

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
    (0x0821F224 - BASE, 0x0821F228 - BASE),                         # bt_gap_get_link_key ptr
    (CAVE_FLASH_START - BASE, CAVE_FLASH_START + CAVE_LEN - BASE),  # MagicPairing .text cave (AT+EAUDIO)
    (0x0824E2E8 - BASE, 0x0824E2FE - BASE),                         # directional volume click dispatch
    (0x0824E30A - BASE, 0x0824E30C - BASE),                         # min branch -> shared setup
    (0x0824E326 - BASE, 0x0824E328 - BASE),                         # down branch -> shared setup
    (0x08259590 - BASE, 0x08259594 - BASE),                         # AACP unknown-op hook
    (0x08259944 - BASE, 0x08259948 - BASE),                         # AACP 0x0031 send hook
    (0x08259A3E - BASE, 0x08259A42 - BASE),                         # newton_sub_init hook
    (0x0825A560 - BASE, 0x0825A564 - BASE),                         # Partner AWS RX hook
    (0x0825A872 - BASE, 0x0825A874 - BASE),                         # NAME_RESET mode 1 F202 len 8->7
    (0x0825A87E - BASE, 0x0825A880 - BASE),                         # NAME_RESET mode 1 F203 len 8->7
    (0x0825A8A8 - BASE, 0x0825A8AA - BASE),                         # NAME_RESET mode 0 F202 len 11->7
    (0x0825A8B2 - BASE, 0x0825A8B4 - BASE),                         # NAME_RESET mode 0 F203 len 11->7
    (0x0825B8B6 - BASE, 0x0825B8C0 - BASE),                         # FB03 missing fallback in 0x0825B864
    (0x0825B912 - BASE, 0x0825B916 - BASE),                         # FB03 missing fallback in 0x0825B8D8
    (0x0825DEC0 - BASE, 0x0825DEC4 - BASE),                         # BLE ADV encrypt hook
    (0x08261EE0 - BASE, 0x08261EE4 - BASE),                         # FC04 Apple-mode gate unlock
    (0x082799C8 - BASE, 0x082799CC - BASE),                         # L2CAP InfoRsp hi-word hook
    (0x0830D8CC - BASE, 0x0830D8D0 - BASE),                         # AT+EAUDIO ATCI stub ptr
    (0x083136A4 - BASE, 0x083136B9 - BASE),                         # rodata "AirPods \0cc ultimate\0"
)


def require(ok, message):
    if not ok:
        raise ValueError(message)


# =============================================================================
# Independent Python RFC 5297 AES-SIV + MagicPairing KDF reference
# =============================================================================
def py_aes128_ecb(key: bytes, block: bytes) -> bytes:
    enc = Cipher(algorithms.AES(key), modes.ECB()).encryptor()
    return enc.update(block) + enc.finalize()


def py_xor(a: bytes, b: bytes) -> bytes:
    return bytes(x ^ y for x, y in zip(a, b))


def py_gf128_dbl(s: bytes) -> bytes:
    carry = 0x87 if (s[0] & 0x80) else 0x00
    out = bytearray(16)
    for i in range(15):
        out[i] = ((s[i] << 1) | (s[i + 1] >> 7)) & 0xFF
    out[15] = ((s[15] << 1) ^ carry) & 0xFF
    return bytes(out)


def py_aes128_cmac(key: bytes, msg: bytes) -> bytes:
    L = py_aes128_ecb(key, b'\x00' * 16)
    K1 = py_gf128_dbl(L)
    K2 = py_gf128_dbl(K1)
    n = (len(msg) + 15) // 16
    if n == 0:
        n = 1
        complete = False
    else:
        complete = (len(msg) % 16) == 0
    tail = msg[(n - 1) * 16:]
    if complete:
        last = py_xor(tail, K1)
    else:
        padded = tail + b'\x80' + b'\x00' * (15 - len(tail))
        last = py_xor(padded, K2)
    X = b'\x00' * 16
    for i in range(n - 1):
        X = py_aes128_ecb(key, py_xor(X, msg[i * 16:(i + 1) * 16]))
    return py_aes128_ecb(key, py_xor(X, last))


def py_s2v_no_ad(k1: bytes, pt: bytes) -> bytes:
    D = py_aes128_cmac(k1, b'\x00' * 16)
    if len(pt) >= 16:
        T = pt[:-16] + py_xor(pt[-16:], D)
        return py_aes128_cmac(k1, T)
    padded = pt + b'\x80' + b'\x00' * (15 - len(pt))
    return py_aes128_cmac(k1, py_xor(py_gf128_dbl(D), padded))


def py_aes_ctr_siv(k2: bytes, siv: bytes, data: bytes) -> bytes:
    ctr = bytearray(siv)
    ctr[8] &= 0x7F
    ctr[12] &= 0x7F
    low = int.from_bytes(ctr[12:16], 'big')
    out = bytearray()
    for off in range(0, len(data), 16):
        ctr[12:16] = (low & 0xFFFFFFFF).to_bytes(4, 'big')
        ks = py_aes128_ecb(k2, bytes(ctr))
        chunk = data[off:off + 16]
        out.extend(py_xor(chunk, ks[:len(chunk)]))
        low += 1
    return bytes(out)


def py_aes_siv_encrypt(siv_key: bytes, pt: bytes) -> bytes:
    v = py_s2v_no_ad(siv_key[:16], pt)
    ct = py_aes_ctr_siv(siv_key[16:], v, pt)
    return v + ct


def py_aes_siv_decrypt(siv_key: bytes, siv_ct: bytes) -> bytes:
    v, ct = siv_ct[:16], siv_ct[16:]
    pt = py_aes_ctr_siv(siv_key[16:], v, ct)
    require(py_s2v_no_ad(siv_key[:16], pt) == v, 'Python AES-SIV verification failed')
    return pt


def py_kdf1_ratchet(key: bytes, steps: int) -> bytes:
    for _ in range(steps):
        key = py_aes128_ecb(key, b'\x00' * 16)
    return key


def py_kdf2_siv_key(acc_key: bytes) -> bytes:
    return py_aes128_ecb(acc_key, b'bt_aessivauthent') + py_aes128_ecb(acc_key, b'bt_aessivencrypt')


def py_kdf3_link_key(local_rand2: bytes, remote_rand: bytes) -> bytes:
    return py_xor(py_aes128_ecb(local_rand2, remote_rand), py_aes128_ecb(remote_rand, b'\x00' * 16))


def py_derive_ble_rpa(irk_le: bytes, rand3: bytes) -> bytes:
    irk_be = irk_le[::-1]
    prand_be = bytes([(rand3[0] & 0x3F) | 0x40, rand3[1], rand3[2]])
    e = py_aes128_ecb(irk_be, b'\x00' * 13 + prand_be)
    return bytes([e[15], e[14], e[13], prand_be[2], prand_be[1], prand_be[0]])


# =============================================================================
# FOTA Header, ROFS & NVDM Helpers
# =============================================================================
def verify_fota_package(fota_bytes, unpacked_raw):
    require(hashlib.sha256(fota_bytes[0x100:]).digest() == fota_bytes[:32],
            'Outer FOTA header SHA-256 mismatch')
    ver_raw = fota_bytes[0x112:0x12e].split(b'\x00')[0]
    require(ver_raw == VERSION_TAG, f'TLV 0x0013 mismatch: {ver_raw!r} != {VERSION_TAG!r}')
    require(fota_bytes[0x16e:0x1ee] == mover_hashes(unpacked_raw),
            'TLV 0x0014 mover SHA-256s do not match unpacked image')
    chip_raw = fota_bytes[0x1f2:0x202]
    require(chip_raw == b'AB1571AM_Earbuds', f'TLV 0x0020 chip tag mismatch: {chip_raw!r}')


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
    require(len(records) == NVDM_RECORD_COUNT,
            f'Expected {NVDM_RECORD_COUNT} NVDM records, got {len(records)}')
    return records


# =============================================================================
# Unicorn ARM Thumb-2 Verification: MagicPairing (CID 0x0030) Full Suite
# =============================================================================
def simulate_magicpairing(raw):
    cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    cpu.mem_map(BASE, 0x2B0000)
    cpu.mem_write(BASE, raw)
    cpu.mem_map(0x20000000, 0x10000)  # stack + heap + scratch buffers
    cpu.mem_map(0x14207000, 0x2000)   # BLE_ADV_PAYLOAD_BUF_ADDR (0x14207F13)
    cpu.mem_map(0x14241000, 0x1000)   # L2CAP_EDR_USER_LIST_ADDR (0x1424100A) & local BDADDR

    stack = 0x20004000
    heap_ptr = [0x20005000]
    end = BASE + 0x100

    local_bdaddr_le = bytes.fromhex('112233445566')
    remote_bdaddr_le = bytes.fromhex('aabbccddeeff')
    local_bdaddr_mem = 0x2000D000
    cpu.mem_write(local_bdaddr_mem, local_bdaddr_le)

    # Fake ACL connection struct: handle at +0x16, remote_bdaddr_le at +0x23
    acl_conn_addr = 0x2000D100
    acl_handle = 0x0042
    acl_struct = bytearray(0x40)
    struct.pack_into('<H', acl_struct, 0x16, acl_handle)
    acl_struct[0x23:0x29] = remote_bdaddr_le
    cpu.mem_write(acl_conn_addr, bytes(acl_struct))

    # Deterministic PRNG stream for reproducible crypto checks
    rng_counter = [1]
    rng_log = []
    nvstore = {}
    aws_sent = []
    aacp_sent = []
    l2cap_sent = []
    rpa_log = []
    sub_init_called = [0]
    orig_lk_called = []
    info_rsp_written = []

    def ret(mu, val=None):
        if val is not None:
            mu.reg_write(UC_ARM_REG_R0, val)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    def hk_aes(mu, addr, sz, data):
        out_desc = mu.reg_read(UC_ARM_REG_R0)
        in_desc = mu.reg_read(UC_ARM_REG_R1)
        key_desc = mu.reg_read(UC_ARM_REG_R2)
        out_p, out_l = struct.unpack('<II', mu.mem_read(out_desc, 8))
        in_p, in_l = struct.unpack('<II', mu.mem_read(in_desc, 8))
        key_p, key_l = struct.unpack('<II', mu.mem_read(key_desc, 8))
        require(out_l == 32 and in_l == 16 and key_l == 16,
                f'Bad AES buffer lengths: out={out_l} in={in_l} key={key_l}')
        ct = py_aes128_ecb(bytes(mu.mem_read(key_p, 16)), bytes(mu.mem_read(in_p, 16)))
        mu.mem_write(out_p, ct)
        ret(mu, 0)

    def hk_rng(mu, addr, sz, data):
        dst = mu.reg_read(UC_ARM_REG_R0)
        ln = mu.reg_read(UC_ARM_REG_R1)
        out = bytes(((rng_counter[0] * 37 + i * 13 + 7) & 0xFF) for i in range(ln))
        rng_counter[0] += 1
        rng_log.append(out)
        mu.mem_write(dst, out)
        ret(mu, 0)

    def hk_nv_read(mu, addr, sz, data):
        key = mu.reg_read(UC_ARM_REG_R0)
        buf = mu.reg_read(UC_ARM_REG_R1)
        lp = mu.reg_read(UC_ARM_REG_R2)
        max_l = struct.unpack('<I', mu.mem_read(lp, 4))[0]
        if key in nvstore:
            v = nvstore[key]
            require(len(v) <= max_l, f'NV read overflow on {key:#x}')
            mu.mem_write(buf, v)
            mu.mem_write(lp, struct.pack('<I', len(v)))
            ret(mu, 0)
        else:
            ret(mu, 0xFFFFFFFF)

    def hk_nv_write(mu, addr, sz, data):
        key = mu.reg_read(UC_ARM_REG_R0)
        buf = mu.reg_read(UC_ARM_REG_R1)
        ln = mu.reg_read(UC_ARM_REG_R2)
        nvstore[key] = bytes(mu.mem_read(buf, ln))
        ret(mu, 0)

    def hk_malloc(mu, addr, sz, data):
        ln = mu.reg_read(UC_ARM_REG_R0)
        p = heap_ptr[0]
        heap_ptr[0] = (p + ln + 15) & ~15
        ret(mu, p)

    def hk_get_bdaddr(mu, addr, sz, data):
        ret(mu, local_bdaddr_mem)

    def hk_find_acl(mu, addr, sz, data):
        h = mu.reg_read(UC_ARM_REG_R0)
        ret(mu, acl_conn_addr if h == acl_handle else 0)

    def hk_bt_alloc(mu, addr, sz, data):
        ln = mu.reg_read(UC_ARM_REG_R1)
        p = heap_ptr[0]
        heap_ptr[0] = (p + ln + 31) & ~15
        ret(mu, p)

    def hk_l2cap_send(mu, addr, sz, data):
        conn = mu.reg_read(UC_ARM_REG_R0)
        cid = mu.reg_read(UC_ARM_REG_R1)
        buf = mu.reg_read(UC_ARM_REG_R2)
        ln = mu.reg_read(UC_ARM_REG_R3)
        l2cap_sent.append((conn, cid, bytes(mu.mem_read(buf, ln))))
        ret(mu, 0)

    def hk_write_u32le(mu, addr, sz, data):
        dst = mu.reg_read(UC_ARM_REG_R0)
        val = mu.reg_read(UC_ARM_REG_R1)
        mu.mem_write(dst, struct.pack('<I', val))
        info_rsp_written.append((dst, val))
        ret(mu, 0)

    def hk_send_aacp(mu, addr, sz, data):
        slot = mu.reg_read(UC_ARM_REG_R0)
        buf = mu.reg_read(UC_ARM_REG_R1)
        ln = mu.reg_read(UC_ARM_REG_R2)
        aacp_sent.append((slot, bytes(mu.mem_read(buf, ln))))
        ret(mu, 0)

    def hk_sub_init(mu, addr, sz, data):
        sub_init_called[0] += 1
        ret(mu, 0)

    def hk_orig_lk(mu, addr, sz, data):
        info_p = mu.reg_read(UC_ARM_REG_R0)
        bd = bytes(mu.mem_read(info_p, 6))
        orig_lk_called.append(bd)
        mu.mem_write(info_p + 6, b'\x77' * 16)
        mu.mem_write(info_p + 22, b'\x04')
        ret(mu, 0)

    def hk_aws_sync(mu, addr, sz, data):
        ev = mu.reg_read(UC_ARM_REG_R0)
        buf = mu.reg_read(UC_ARM_REG_R1)
        ln = mu.reg_read(UC_ARM_REG_R2)
        aws_sent.append((ev, bytes(mu.mem_read(buf, ln))))
        ret(mu, 0)

    def hk_set_rpa(mu, addr, sz, data):
        p = mu.reg_read(UC_ARM_REG_R0)
        rpa_log.append(bytes(mu.mem_read(p, 6)))
        ret(mu, 0)

    hooks = {
        0x081FD0BC: hk_aes,
        0x081FCFFC: hk_rng,
        0x081E6418: hk_nv_read,
        0x081E6444: hk_nv_write,
        0x083055A8: hk_malloc,
        0x08275D50: hk_get_bdaddr,
        0x0827364C: hk_find_acl,
        0x0827FEC8: hk_bt_alloc,
        0x08278D8C: hk_l2cap_send,
        0x0827FF14: hk_write_u32le,
        0x08258A70: hk_send_aacp,
        0x0825C87C: hk_sub_init,
        0x0821F16C: hk_orig_lk,
        0x08258EC4: hk_aws_sync,
        0x082720B4: hk_set_rpa,
    }
    for target, fn in hooks.items():
        cpu.hook_add(UC_HOOK_CODE, fn, begin=target, end=target)

    def call_thumb(addr, r0=0, r1=0, r2=0, r3=0, max_ins=50000):
        cpu.reg_write(UC_ARM_REG_R0, r0)
        cpu.reg_write(UC_ARM_REG_R1, r1)
        cpu.reg_write(UC_ARM_REG_R2, r2)
        cpu.reg_write(UC_ARM_REG_R3, r3)
        cpu.reg_write(UC_ARM_REG_SP, stack)
        cpu.reg_write(UC_ARM_REG_LR, end | 1)
        cpu.emu_start(addr | 1, end, count=max_ins)
        require(cpu.reg_read(UC_ARM_REG_SP) == stack and cpu.reg_read(UC_ARM_REG_PC) == end,
                f'Bad return from {addr:#010x}: sp={cpu.reg_read(UC_ARM_REG_SP):#x} pc={cpu.reg_read(UC_ARM_REG_PC):#x}')
        return cpu.reg_read(UC_ARM_REG_R0)

    def decode_branch_at(pc):
        hw1, hw2 = struct.unpack_from('<HH', raw, pc - BASE)
        s = (hw1 >> 10) & 1
        j1 = (hw2 >> 13) & 1
        j2 = (hw2 >> 11) & 1
        i1 = (~(j1 ^ s)) & 1
        i2 = (~(j2 ^ s)) & 1
        imm = (s << 24) | (i1 << 23) | (i2 << 22) | ((hw1 & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
        if s:
            imm -= (1 << 25)
        return pc + 4 + imm

    # 1. Boot Init via actual hook at 0x08259A3E (BL mp_init_hook)
    mp_init_addr = decode_branch_at(0x08259A3E)
    call_thumb(mp_init_addr)
    require(sub_init_called[0] == 1, 'mp_init_hook did not call newton_sub_init')
    require(0xFC20 in nvstore and len(nvstore[0xFC20]) == 100,
            f'NVKEY 0xFC20 not written properly: len={len(nvstore.get(0xFC20, b""))}')
    require(nvstore[0xFC20][:4] == b'AMP1', 'Bad AMP1 magic in NVKEY 0xFC20')
    acc_irk = nvstore[0xFC20][12:28]
    acc_enc_key = nvstore[0xFC20][28:44]
    require(any(acc_irk) and any(acc_enc_key), 'Generated keys must be non-zero')
    require(len(aws_sent) == 1 and aws_sent[0][0] == 0x5A, 'Boot init did not AWS-sync keys')
    # Verify L2CAP CID 0x0030 node registered at 0x1424100A
    list_head = struct.unpack('<I', cpu.mem_read(0x1424100A, 4))[0]
    require(list_head != 0, 'L2CAP_EDR_USER_LIST_ADDR head is NULL after init')
    node_next, node_cid, node_cb = struct.unpack('<IHI', cpu.mem_read(list_head, 10))
    require(node_cid == 0x0030 and (node_cb & 1) == 1, f'Bad L2CAP node: cid={node_cid:#x} cb={node_cb:#x}')
    # Verify initial BLE RPA matches ah(acc_irk, rand4[:3])
    require(len(rpa_log) == 1 and rpa_log[0] == py_derive_ble_rpa(acc_irk, rng_log[-1][:3]),
            'Initial BLE RPA does not match ah(IRK, prand)')

    # 2. InfoRsp Bit 48 via actual hook at 0x082799C8 (BL mp_write_info_rsp_hi)
    mp_info_addr = decode_branch_at(0x082799C8)
    info_dst = 0x2000E000
    call_thumb(mp_info_addr, info_dst, 0x00000000)
    require(info_rsp_written[-1] == (info_dst, 0x00010000),
            f'InfoRsp bit 48 not set: {info_rsp_written[-1]}')

    # 3. AACP Unknown-Op Trampoline at 0x08259590
    pkt_buf = 0x2000E100
    # 3a. RequestKeys (0x0030, mask=0x0105 -> IRK + EncKey + Ratchet)
    aacp_sent.clear()
    req_pkt = bytes.fromhex('0400040030000501')
    cpu.mem_write(pkt_buf, req_pkt)
    cpu.reg_write(UC_ARM_REG_R3, 0x30)
    cpu.reg_write(UC_ARM_REG_R4, 0)              # slot 0
    cpu.reg_write(UC_ARM_REG_R5, pkt_buf)
    cpu.reg_write(UC_ARM_REG_R6, len(req_pkt) - 7)
    cpu.reg_write(UC_ARM_REG_SP, stack)
    cpu.emu_start(0x08259590 | 1, 0x08259434, count=20000)
    require(cpu.reg_read(UC_ARM_REG_PC) == 0x08259434 and cpu.reg_read(UC_ARM_REG_SP) == stack,
            'AACP 0x0030 did not exit to AACP_FREE_EXIT')
    require(len(aacp_sent) == 1 and aacp_sent[0][1][:7] == bytes.fromhex('04000400310003'),
            f'Unexpected AACP 0x0030 reply: {aacp_sent}')
    require(aacp_sent[0][1][11:27] == acc_irk and aacp_sent[0][1][31:47] == acc_enc_key,
            'AACP 0x0030 reply keys mismatch')

    # 3b. SendKeys (0x0031 -> provision acc_key + acc_hint)
    acc_key = bytes.fromhex('00112233445566778899aabbccddeeff')
    acc_hint = bytes.fromhex('f0e1d2c3b4a5968778695a4b3c2d1e0f')
    send_pkt = (
        bytes.fromhex('04000400310002')
        + struct.pack('<HH', 0x0008, 16) + acc_key
        + struct.pack('<HH', 0x0010, 16) + acc_hint
    )
    aws_sent.clear()
    rpa_before = len(rpa_log)
    cpu.mem_write(pkt_buf, send_pkt)
    cpu.reg_write(UC_ARM_REG_R3, 0x31)
    cpu.reg_write(UC_ARM_REG_R4, 0)
    cpu.reg_write(UC_ARM_REG_R5, pkt_buf)
    cpu.reg_write(UC_ARM_REG_R6, len(send_pkt) - 7)
    cpu.reg_write(UC_ARM_REG_SP, stack)
    cpu.emu_start(0x08259590 | 1, 0x08259434, count=20000)
    require(cpu.reg_read(UC_ARM_REG_PC) == 0x08259434 and cpu.reg_read(UC_ARM_REG_SP) == stack,
            'AACP 0x0031 SendKeys did not exit to AACP_FREE_EXIT')
    require(nvstore[0xFC20][4] == 1 and nvstore[0xFC20][44:60] == acc_key and nvstore[0xFC20][60:76] == acc_hint,
            'AACP 0x0031 SendKeys did not persist cloud keys')
    require(len(aws_sent) == 1 and aws_sent[0][0] == 0x5A, 'AACP 0x0031 did not AWS-sync')
    require(len(rpa_log) == rpa_before + 1, 'AACP 0x0031 did not rotate BLE RPA')

    # 3c. Unknown opcode fallback (0x44 -> must resume at AACP_UNK_RESUME 0x08259594)
    unk_pkt = bytes.fromhex('0400040044000000')
    cpu.mem_write(pkt_buf, unk_pkt)
    cpu.reg_write(UC_ARM_REG_R3, 0x44)
    cpu.reg_write(UC_ARM_REG_R4, 0)
    cpu.reg_write(UC_ARM_REG_R5, pkt_buf)
    cpu.reg_write(UC_ARM_REG_R6, len(unk_pkt) - 7)
    cpu.reg_write(UC_ARM_REG_SP, stack)
    cpu.emu_start(0x08259590 | 1, 0x08259594, count=20000)
    require(cpu.reg_read(UC_ARM_REG_PC) == 0x08259594
            and cpu.reg_read(UC_ARM_REG_R1) == 0x060B8E18
            and struct.unpack('<I', cpu.mem_read(stack, 4))[0] == 0x44,
            'AACP unknown-op fallback register/stack state mismatch')

    # 4. AACP 0x0031 Send Hook at 0x08259944
    aacp_sent.clear()
    aws_sent.clear()
    mp_send0031_addr = decode_branch_at(0x08259944)
    call_thumb(mp_send0031_addr, 0, pkt_buf, 0x2f)
    require(len(aacp_sent) == 1 and aacp_sent[0][1][11:27] == acc_irk and len(aws_sent) == 1,
            'AACP 0x0031 send hook mismatch')

    # 5. Full MagicPairing CID 0x0030 Handshake (Msg 1 -> Msg 2 -> Msg 3 -> Msg 4) + Ratchet +3
    local_rand1 = bytes.fromhex('102030405060708090a0b0c0d0e0f001')
    local_rand2 = bytes.fromhex('2132435465768798a9bacbdcedfe0f12')
    host_ratchet = 4  # Jump from 1 -> 4 (3 KDF1 steps)
    msg1 = (
        bytes([0x01, 0x01, 0x03])
        + struct.pack('<HH', 0x0010, 16) + acc_hint
        + struct.pack('<HH', 0x0020, 16) + local_rand1
        + struct.pack('<HH', 0x0100, 4) + struct.pack('<I', host_ratchet)
    )
    ind_addr = 0x2000E200
    msg_addr = 0x2000E300
    cpu.mem_write(msg_addr, msg1)
    cpu.mem_write(ind_addr, struct.pack('<HHIH', acl_handle, 0x0030, msg_addr, len(msg1)))
    l2cap_sent.clear()
    call_thumb(node_cb & ~1, 3, 0, ind_addr)
    require(len(l2cap_sent) == 1 and l2cap_sent[0][1] == 0x0030 and len(l2cap_sent[0][2]) == 69,
            f'Unexpected Msg 2 L2CAP output: {l2cap_sent}')
    msg2 = l2cap_sent[0][2]
    require(msg2[:7] == bytes([0x02, 0x01, 0x02]) + struct.pack('<HH', 0x0080, 54), 'Bad Msg 2 header')
    require(struct.unpack_from('<HHI', msg2, 61) == (0x0100, 4, host_ratchet), 'Bad Msg 2 ratchet')

    ratcheted_key = py_kdf1_ratchet(acc_key, host_ratchet - 1)
    siv_key = py_kdf2_siv_key(ratcheted_key)
    pt_acc = py_aes_siv_decrypt(siv_key, msg2[7:61])
    remote_rand = pt_acc[:16]
    require(pt_acc[16:32] == local_rand1 and pt_acc[32:38] == local_bdaddr_le[::-1],
            'Msg 2 decrypted plaintext mismatch')

    # 5a. Tampered Msg 3 must be rejected with Status 0x07 (FAILED_VERIFICATION)
    pt_host = local_rand1 + local_rand2 + remote_rand + acc_hint
    siv_host = py_aes_siv_encrypt(siv_key, pt_host)
    bad_siv = bytes([siv_host[0] ^ 0xFF]) + siv_host[1:]
    bad_msg3 = bytes([0x03, 0x01, 0x01]) + struct.pack('<HH', 0x0080, 80) + bad_siv
    cpu.mem_write(msg_addr, bad_msg3)
    cpu.mem_write(ind_addr, struct.pack('<HHIH', acl_handle, 0x0030, msg_addr, len(bad_msg3)))
    l2cap_sent.clear()
    call_thumb(node_cb & ~1, 3, 0, ind_addr)
    require(l2cap_sent == [(acl_conn_addr, 0x0030, bytes([0xFF, 0x01, 0x07]))],
            f'Tampered Msg 3 not rejected with 0x07: {l2cap_sent}')

    # 5b. Re-run Msg 1 + valid Msg 3 -> Status 0x00 (SUCCESS), ratcheted key persisted, KDF3 cached
    cpu.mem_write(msg_addr, msg1)
    cpu.mem_write(ind_addr, struct.pack('<HHIH', acl_handle, 0x0030, msg_addr, len(msg1)))
    l2cap_sent.clear()
    call_thumb(node_cb & ~1, 3, 0, ind_addr)
    pt_acc2 = py_aes_siv_decrypt(siv_key, l2cap_sent[0][2][7:61])
    remote_rand2 = pt_acc2[:16]
    pt_host2 = local_rand1 + local_rand2 + remote_rand2 + acc_hint
    msg3 = bytes([0x03, 0x01, 0x01]) + struct.pack('<HH', 0x0080, 80) + py_aes_siv_encrypt(siv_key, pt_host2)
    cpu.mem_write(msg_addr, msg3)
    cpu.mem_write(ind_addr, struct.pack('<HHIH', acl_handle, 0x0030, msg_addr, len(msg3)))
    l2cap_sent.clear()
    aws_sent.clear()
    call_thumb(node_cb & ~1, 3, 0, ind_addr)
    require(l2cap_sent == [(acl_conn_addr, 0x0030, bytes([0xFF, 0x01, 0x00]))],
            f'Valid Msg 3 did not return SUCCESS: {l2cap_sent}')
    require(struct.unpack_from('<I', nvstore[0xFC20], 8)[0] == host_ratchet
            and nvstore[0xFC20][44:60] == ratcheted_key,
            'Ratcheted key/counter not persisted after Msg 3')
    require(len(aws_sent) == 1 and aws_sent[0][0] == 0x5A, 'Msg 3 ratchet did not AWS-sync')

    # 6. bt_gap_get_link_key hook via pointer table at 0x0821F224
    mp_lk_ptr = struct.unpack_from('<I', raw, 0x0821F224 - BASE)[0]
    require((mp_lk_ptr & 1) == 1, 'bt_gap_get_link_key ptr missing Thumb bit')
    lk_ind = 0x2000E400
    expected_lk = py_kdf3_link_key(local_rand2, remote_rand2)
    # 6a. MagicPaired remote host -> returns KDF3 key, key_type=0x05, skips stock
    orig_lk_called.clear()
    cpu.mem_write(lk_ind, remote_bdaddr_le + b'\x00' * 18)
    call_thumb(mp_lk_ptr & ~1, lk_ind)
    require(bytes(cpu.mem_read(lk_ind + 6, 16)) == expected_lk
            and cpu.mem_read(lk_ind + 22, 1) == b'\x05'
            and len(orig_lk_called) == 0,
            'MagicPaired link key injection failed')
    # 6b. Unknown Classic host -> delegates to stock 0x0821F16C
    classic_bd = bytes.fromhex('010203040506')
    cpu.mem_write(lk_ind, classic_bd + b'\x00' * 18)
    call_thumb(mp_lk_ptr & ~1, lk_ind)
    require(orig_lk_called == [classic_bd] and bytes(cpu.mem_read(lk_ind + 6, 16)) == b'\x77' * 16,
            'Classic link key fallback failed')

    # 7. Partner AWS RX trampoline at 0x0825A560
    aws_buf = 0x2000E500
    partner_nv = bytearray(nvstore[0xFC20])
    partner_nv[12:28] = bytes.fromhex('fedcba98765432100123456789abcdef')  # new IRK
    cpu.mem_write(aws_buf, bytes([0x5A]) + bytes(partner_nv))
    aws_sent.clear()
    rpa_before = len(rpa_log)
    call_thumb(0x0825A560, aws_buf, 1 + len(partner_nv))
    require(nvstore[0xFC20] == bytes(partner_nv), 'Partner AWS RX 0x5A did not update NVKEY')
    require(len(aws_sent) == 0, 'Partner AWS RX 0x5A must not echo back over AWS')
    require(len(rpa_log) == rpa_before + 1, 'Partner AWS RX 0x5A did not rotate RPA on IRK change')
    # Non-0x5A AWS event -> falls back to 0x0825A564 with {r4,r5,r6,lr} pushed and r5=len
    cpu.mem_write(aws_buf, b'\x12\x34\x56')
    cpu.reg_write(UC_ARM_REG_R0, aws_buf)
    cpu.reg_write(UC_ARM_REG_R1, 3)
    cpu.reg_write(UC_ARM_REG_SP, stack)
    cpu.reg_write(UC_ARM_REG_LR, end | 1)
    cpu.emu_start(0x0825A560 | 1, 0x0825A564, count=20000)
    require(cpu.reg_read(UC_ARM_REG_PC) == 0x0825A564
            and cpu.reg_read(UC_ARM_REG_R5) == 3
            and cpu.reg_read(UC_ARM_REG_SP) == stack - 16,
            'AWS RX non-0x5A fallback state mismatch')

    # 8. BLE ADV Encrypt hook at 0x0825DEC0 + 256-tick RPA rotation
    adv_addr = 0x14207F13
    adv_init = bytearray(0x20)
    adv_init[0x10:0x13] = b'\xAA\xBB\xCC'
    cpu.mem_write(adv_addr, bytes(adv_init))
    call_thumb(0x0825DEC0)
    want_ct = py_aes128_ecb(acc_enc_key, b'\x00\xaa\xbb\xcc' + b'\x00' * 12)
    require(bytes(cpu.mem_read(adv_addr + 0x0F, 16)) == want_ct, 'BLE ADV AES-128-ECB mismatch')
    rpa_before = len(rpa_log)
    for _ in range(256):
        call_thumb(0x0825DEC0)
    require(len(rpa_log) == rpa_before + 1, 'BLE ADV did not rotate RPA after 256 ticks')

    # 9. AACP 0x0032 DeleteKeys
    del_pkt = bytes.fromhex('04000400320000')
    cpu.mem_write(pkt_buf, del_pkt)
    cpu.reg_write(UC_ARM_REG_R3, 0x32)
    cpu.reg_write(UC_ARM_REG_R4, 0)
    cpu.reg_write(UC_ARM_REG_R5, pkt_buf)
    cpu.reg_write(UC_ARM_REG_R6, 0)
    cpu.reg_write(UC_ARM_REG_SP, stack)
    cpu.emu_start(0x08259590 | 1, 0x08259434, count=20000)
    require(nvstore[0xFC20][4] == 0 and struct.unpack_from('<I', nvstore[0xFC20], 8)[0] == 1,
            'AACP 0x0032 DeleteKeys did not clear cloud keys')

    # 10. ATCI AT+EAUDIO stub pointer at 0x0830D8CC
    atci_ptr = struct.unpack_from('<I', raw, 0x0830D8CC - BASE)[0]
    require((atci_ptr & 1) == 1 and call_thumb(atci_ptr & ~1, 0) == 1,
            'AT+EAUDIO ATCI stub did not return 1')


# =============================================================================
# Unicorn ARM Thumb-2 Verification: Swipes, Name Reset, ARM Checksums, Popup, Version
# =============================================================================
def simulate_swipes_names_checksums(raw, expected_mode0, expected_mode1):
    cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    cpu.mem_map(BASE, 0x2B0000)
    cpu.mem_write(BASE, raw)
    cpu.mem_map(0x20000000, 0x2000)
    stack = 0x20001000
    end = BASE + 0x100
    calls = []
    result = {}

    def intercept(mu, address, size, data):
        if address == 0x08254FD4:
            ptr = mu.reg_read(UC_ARM_REG_R0)
            require(mu.reg_read(UC_ARM_REG_R1) == 0, 'Non-null output pointer')
            calls.append(struct.unpack('<4I', mu.mem_read(ptr, 16)))
        else:
            mu.reg_write(UC_ARM_REG_R0, result[address])
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    for target in (0x08254FD4, 0x0820EF7C, 0x0820ED68, 0x08226978):
        cpu.hook_add(UC_HOOK_CODE, intercept, begin=target, end=target)

    cases = {}
    for maximum in (15, 127):
        for up in (0, 1):
            for level in range(maximum + 1):
                calls.clear()
                result.update({
                    0x0820EF7C: 16 if maximum == 15 else 0,
                    0x0820ED68: level,
                    0x08226978: maximum,
                })
                cpu.mem_write(stack - 64, b'\xcc' * 64)
                cpu.reg_write(UC_ARM_REG_R0, up)
                cpu.reg_write(UC_ARM_REG_SP, stack)
                cpu.reg_write(UC_ARM_REG_LR, end | 1)
                cpu.emu_start(0x0824E2CD, end, count=100)
                require(cpu.reg_read(UC_ARM_REG_SP) == stack and cpu.reg_read(UC_ARM_REG_PC) == end,
                        'Bad stack or return in volume click handler')
                require(len(calls) == 1 and calls[0][1:] == (1, 0, 0), 'Invalid playback request')
                cases[maximum, up, level] = calls[0][0]

    # Test both branches of name reset at 0x0825A830 (RAM cache at 0x1423ADB9)
    cpu.mem_map(0x1423A000, 0x2000)
    writes = {}

    def record_write(mu, address, size, data):
        key = mu.reg_read(UC_ARM_REG_R0)
        ptr = mu.reg_read(UC_ARM_REG_R1)
        writes[key] = bytes(mu.mem_read(ptr, mu.reg_read(UC_ARM_REG_R2)))
        mu.reg_write(UC_ARM_REG_R0, 0)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    cpu.hook_add(UC_HOOK_CODE, record_write, begin=0x081E6444, end=0x081E6444)
    for target in (0x08261EE0, 0x0825B954, 0x0825B930):
        result[target] = 0
        cpu.hook_add(UC_HOOK_CODE, intercept, begin=target, end=target)
    for mode in (0, 1):
        writes.clear()
        cpu.mem_write(0x1423ADB9, b'\xff')
        cpu.reg_write(UC_ARM_REG_R0, mode)
        cpu.reg_write(UC_ARM_REG_SP, stack)
        cpu.reg_write(UC_ARM_REG_LR, end | 1)
        cpu.emu_start(0x0825A831, end, count=150)
        expected = expected_mode1 if mode else expected_mode0
        require(
            cpu.reg_read(UC_ARM_REG_PC) == end
            and writes.get(0xf202) == expected
            and writes.get(0xf203) == expected,
            f'Name reset mismatch for mode={mode}: writes={writes}, expected={expected!r}',
        )

    # Verify all 357 NVDM record checksums with the device's own ARM routine 0x081E64F9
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
                cpu.emu_start(0x081E64F9, end, count=100000)
                require(cpu.reg_read(UC_ARM_REG_PC) == end, 'Checksum routine did not return')
            require(cpu.reg_read(UC_ARM_REG_R0) == int.from_bytes(raw[k:k + 2], 'little'),
                    f'ARM checksum mismatch at {i:#x}')
            i = k + 2
            checked += 1
    require(checked == NVDM_RECORD_COUNT, f'Expected {NVDM_RECORD_COUNT} NVDM checksums, got {checked}')
    return cases


def simulate_popup_and_version(raw, nvdm_records):
    cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    cpu.mem_map(BASE, 0x2B0000)
    cpu.mem_write(BASE, raw)
    cpu.mem_map(0x20000000, 0x2000)
    cpu.mem_map(0x14207000, 0x3000)  # holds FB03 cache (0x14207CA6) & FC04 cache (0x14208080)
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
        mu.reg_write(UC_ARM_REG_R0, cond_ret[0] if address == 0x082588D4 else 0)
        mu.reg_write(UC_ARM_REG_PC, mu.reg_read(UC_ARM_REG_LR))

    cpu.hook_add(UC_HOOK_CODE, nv_read, begin=0x081E6418, end=0x081E6418)
    cpu.hook_add(UC_HOOK_CODE, nv_write, begin=0x081E6444, end=0x081E6444)
    for stub in (0x08305298, 0x082588D4):
        cpu.hook_add(UC_HOOK_CODE, noop_ret, begin=stub, end=stub)

    fc04_cache = struct.unpack_from('<I', raw, 0x08261F28 - BASE)[0]
    fb03_cache = struct.unpack_from('<I', raw, 0x0825B8C8 - BASE)[0]
    require(fc04_cache == 0x14208080 and fb03_cache == 0x14207CA6, 'Unexpected cache pointers')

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
                f'Bad return from {addr:#010x}')
        return cpu.reg_read(UC_ARM_REG_R0)

    # 1. Verify FC04 Apple-mode gate (0x08261EE0) is unconditionally unlocked on ULTRA
    for fc04_val in (None, b'\x00', b'\x01', b'\x7a'):
        nvstore.clear()
        if fc04_val is not None:
            nvstore[0xfc04] = fc04_val
        reset_caches()
        require(call(0x08261EE0) == 1, f'0x08261EE0 must return 1 for FC04={fc04_val!r}')
        require(call(0x08261EE0) == 1, f'0x08261EE0 cached must return 1 for FC04={fc04_val!r}')

    # 2. Fresh/reset bud (including FC04 absent): popup defaults ON regardless of call order
    for apple_val in (None, b'\x00', b'\x01', b'\x7a'):
        nvstore.clear()
        if apple_val is not None:
            nvstore[0xfc04] = apple_val
        reset_caches()
        require(call(0x0825B864) == 1, f'Expected popup ON when FB03 missing (FC04={apple_val!r})')
        require(cpu.mem_read(fb03_cache, 1) == b'\x00', 'Expected cached POPUP_OFF=0')
        require(call(0x0825A3F8) == 0, 'Expected GET_SETTINGS POPUP_OFF=0')
        require(call(0x0825B8D8) == 0, 'Expected conditional=0 when FB03 missing')

        reset_caches()
        require(call(0x0825B8D8) == 0, 'Expected conditional=0 when 0x0825B8D8 called first')
        require(cpu.mem_read(fb03_cache, 1) == b'\x00', 'Expected 0x0825B8D8 to cache POPUP_OFF=0')
        require(call(0x0825B864) == 1, 'Expected popup ON after 0x0825B8D8 cached 0')
        require(call(0x0825A3F8) == 0, 'Expected GET_SETTINGS POPUP_OFF=0 after 0x0825B8D8')

    # 3. Explicit FB03=0 (ON), FB03=1 (OFF), FB03=2 (conditional), live toggle
    nvstore.clear()
    nvstore[0xfc04] = b'\x01'
    for fb03_val, expect_on, expect_cond in ((b'\x00', 1, 0), (b'\x01', 0, 0)):
        nvstore[0xfb03] = fb03_val
        reset_caches()
        require(call(0x0825B864) == expect_on, f'Mismatch for FB03={fb03_val!r}')
        require(call(0x0825A3F8) == (1 - expect_on), f'POPUP_OFF mismatch for FB03={fb03_val!r}')
        require(call(0x0825B8D8) == expect_cond, f'Cond mismatch for FB03={fb03_val!r}')

    nvstore[0xfb03] = b'\x02'
    cond_ret[0] = 0
    reset_caches()
    require(call(0x0825B864) == 0 and call(0x0825B8D8) == 1, 'FB03=2 cond=0 mismatch')
    cond_ret[0] = 1
    require(call(0x0825B864) == 1, 'FB03=2 cond=1 mismatch')

    for fc04_val in (None, b'\x00', b'\x01'):
        nvstore.clear()
        if fc04_val is not None:
            nvstore[0xfc04] = fc04_val
        reset_caches()
        require(call(0x0825B864) == 1, f'ULTRA popup must default ON for FC04={fc04_val!r}')
        call(0x0825B930, 1)
        require(nvstore.get(0xfb03) == b'\x01' and call(0x0825B864) == 0, 'Toggle OFF failed')
        call(0x0825B930, 0)
        require(nvstore.get(0xfb03) == b'\x00' and call(0x0825B864) == 1, 'Toggle ON failed')

    # 4. Firmware version getter 0x0823B948(buf, 0x1c, 1) reading NVDM 0xFC06
    nvstore.clear()
    nvstore[0xfc06] = nvdm_records[b'AB15\x00FC06\0']
    ver_buf = 0x20001800
    cpu.mem_write(ver_buf, b'\x00' * 0x1c)
    ret = call(0x0823B948, ver_buf, 0x1c, 1)
    got_ver = bytes(cpu.mem_read(ver_buf, 0x1c)).rstrip(b'\x00')
    require(ret == 0 and got_ver == VERSION_TAG, f'Version getter mismatch: ret={ret} got={got_ver!r}')


def verify_rofs_audio(before, after):
    require(hashlib.sha256(after[ROFS_START:]).hexdigest() == ULTRA_ROFS_SHA,
            'ROFS SHA-256 does not match verified ULTRA ROFS')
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

    clicks = {new_files[r][1] for r in (0x0107, 0x0108, 0x0109, 0x010e)}
    require(len(clicks) == 4, 'Volume click MP3s are not all distinct')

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


def verify(before, after, fota_bytes=None):
    require(len(before) == len(after) == BOUNDS[-1], 'Unpacked size mismatch')

    if fota_bytes is not None:
        verify_fota_package(fota_bytes, after)

    # 1. DSP mover0 100% untouched.
    require(before[BOUNDS[0]:BOUNDS[1]] == after[BOUNDS[0]:BOUNDS[1]], 'DSP mover0 modified!')

    # 2. CM4 mover1 diff strictly within allowed ranges, and 0xFC04 gate unlocked.
    fc04_off = 0x08261EE0 - BASE
    require(after[fc04_off:fc04_off + 4] == bytes.fromhex('01207047')
            and before[fc04_off + 4:fc04_off + 0x58] == after[fc04_off + 4:fc04_off + 0x58],
            'Unexpected 0xFC04 gate patch at 0x08261EE0!')
    diff_bytes = [
        i for i in range(BOUNDS[1], BOUNDS[2]) if before[i] != after[i]
    ]
    for i in diff_bytes:
        require(any(a <= i < b for a, b in ALLOWED_CM4_PATCH_RANGES),
                f'Unexpected CM4 byte modified at raw {i:#x} (flash {BASE + i:#010x})')

    # 3. Stock AACP 0x0002 capability packet (68 bytes) 100% bit-identical to stock 605.27.
    pkt_off = 0x08306F68 - BASE
    require(before[pkt_off:pkt_off + 0x44] == after[pkt_off:pkt_off + 0x44],
            'AACP 0x0002 capability packet must remain bit-identical to stock 605.27')
    require(after[pkt_off:pkt_off + 7] == bytes.fromhex('0400040002001a')
            and after[pkt_off + 0x38:pkt_off + 0x44] == bytes.fromhex('230124012501210122011901'),
            'Expected stock AACP 0x0002 caps (0x24=1, 0x25=1, 0x19=1; no 0x36) in 605.27')

    # 4. Full MagicPairing CID 0x0030 ARM Thumb-2 emulation suite.
    simulate_magicpairing(after)

    # 5. All 288 directional volume click cases + 357 ARM checksums + both name reset branches.
    original = simulate_swipes_names_checksums(before, b'cc ultimate', b'AirPods ')
    candidate = simulate_swipes_names_checksums(after, b'AirPods', b'AirPods')
    for (maximum, up, level), old in original.items():
        new = candidate[maximum, up, level]
        expected = 0x34 if up and level == maximum else 0x33 if not up and not level else 0x32
        require(old == expected and new == (0x2e if up and old == 0x32 else old),
                f'Routing mismatch {maximum=} {level=} {up=} {old=} {new=}')

    # 6. All 357 NVDM record invariants and exact allowed key diff.
    old_nv = parse_nvdm(before)
    new_nv = parse_nvdm(after)
    require(old_nv.keys() == new_nv.keys(), 'NVDM key set changed')
    allowed_nv = {b'AB15\x003901\0', b'AB15\x00F202\0', b'AB15\x00F203\0', b'AB15\x00FC06\0'}
    for k, old_val in old_nv.items():
        if k in allowed_nv:
            want = VERSION_TAG if k == b'AB15\x00FC06\0' else b'AirPods'
            require(new_nv[k] == want, f'Unexpected value for {k!r}: {new_nv[k]!r}')
        else:
            require(new_nv[k] == old_val, f'Unrelated NVDM key changed: {k!r}')
    require(after.count(b'cc ultimate') == 0, 'Old name still present')

    # 7. Popup state matrix + version getter emulation.
    simulate_popup_and_version(after, new_nv)

    # 8. ROFS integrity, prompt tables, and ffmpeg decode of all MP3s.
    mp3_count, upgraded_stats = verify_rofs_audio(before, after)

    print(
        f'VERIFIED {VERSION_TAG.decode()}:\n'
        + (f'  - FOTA package: outer SHA-256, TLV 0x0013 ({VERSION_TAG.decode()}), TLV 0x0020 (AB1571AM_Earbuds), all 4 mover SHA-256s passed\n'
           if fota_bytes is not None else '')
        + f'  - DSP mover0: 100% bit-identical ({BOUNDS[1]:,} B)\n'
        f'  - CM4 mover1: {len(diff_bytes):,} bytes changed strictly within 20 verified patch ranges (AT+EAUDIO cave + 8 MagicPairing hooks + popup + swipes + name)\n'
        f'  - AACP 0x0002: 100% stock 68 B (capId 0x24=1, 0x25=1, 0x19=1; no 0x36)\n'
        f'  - MagicPairing CID 0x0030: boot init, InfoRsp bit 48, AACP 0x0030/0x0031/0x0032/fallback, Msg1->Msg2->Msg3->Msg4 RFC 5297 AES-SIV + ratchet (+3) + tampered SIV reject, KDF3 link-key inject + Classic fallback, AWS 0x5A sync + fallback, BLE ADV AES + 256-tick RPA rotation, AT+EAUDIO stub ALL PASSED\n'
        f'  - Directional volume clicks: {len(candidate)}/288 ARM cases passed per build (A2DP 0..127 + HFP 0..15)\n'
        f'  - Name reset: both branches (mode 0 & mode 1 -> "AirPods") passed\n'
        f'  - Popup matrix: 20+ ARM cases passed (FC04=0/1/0x7A/absent, FB03=0/1/2/absent, both call orders, live toggle)\n'
        f'  - Version getter: 0x0823B948 -> {VERSION_TAG.decode()}\n'
        f'  - NVDM: {NVDM_RECORD_COUNT}/{NVDM_RECORD_COUNT} headers, offsets, sequences, 0xFF padding, and ARM checksums (0x081E64F9) passed\n'
        f'  - ROFS: 35 files, both prompt tables (en-US.bin, zh-TW.bin), {mp3_count}/{mp3_count} MP3s decoded with 0 ffmpeg errors (SHA-256 {ULTRA_ROFS_SHA[:16]}...)'
    )
    for rid, name, sz, peak in upgraded_stats:
        print(f'    {rid:#06x} {name:30s}  {sz:6d} B  peak={peak:5.1f} dBFS  48kHz mono')


if __name__ == '__main__':
    require(len(sys.argv) in (3, 4),
            'Usage: verify_airpods4_605_ultra.py <stock_unpacked.bin> <ultra_unpacked.bin> [ultra_fota.bin]')
    before = Path(sys.argv[1]).read_bytes()
    after = Path(sys.argv[2]).read_bytes()
    fota = Path(sys.argv[3]).read_bytes() if len(sys.argv) == 4 else None
    verify(before, after, fota)
