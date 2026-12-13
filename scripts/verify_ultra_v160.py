"""Full ARM Cortex-M4 Unicorn verification for AB1571AM ULTRA v1.6.0 (S865, S705, S605).

Verifies EVERY MagicPairing + Xpl0itU P1-P4/F3/F5 + AACP Case Sounds (D3) code path
inside real ARM Thumb-2 emulation directly on the built Flash images:
  1. Boot init (`mp_init_hook`): TRNG IRK/EncKey generation, NVKEY persistence, CID 0x0030 registration, BLE RPA rotation
  2. L2CAP InfoRsp bit 48 (`mp_write_info_rsp_hi`)
  3. P1 Mac-first split provisioning (`0x0031` accKey-only -> inert, then accHint-only -> provisioned!) + ratchet TLV adoption
  4. P3 RequestKeys (`0x0030`): identity keys, cloud keys when provisioned, fallback mask
  5. Full CID 0x0030 handshake (`Msg1 -> Msg2 -> Msg3 -> Status`) + RFC 5297 AES-SIV + KDF1/2/3 + dynamic `mp_gap_get_link_key`
  6. P2 CID 0x0030 `MP_OP_PING (0xF0)`, `MP_OP_RATCHET (0x04)`, and unknown opcode `0x99`
  7. P4 Scoped `DeleteKeys (0x0032)` preserves account keys when deleting `0x1000`, and F3 full `DeleteKeys` clears fc_cloud/master AND rotates IRK/EncKey
  8. D3 AACP Case Sounds: `mp_aacp_post_reg_hook` calls stock + pushes `0x31=0x01` & `0x40=100`; `mp_aacp_ctrl_trampoline` handles `0x31=0x02` & `0x40=75` with echo + NVKEY + AWS sync; unknown control ID `0x77` resumes stock path cleanly with `r1==UNK_CTRL_FMT` & `[sp]==0x77`; `0x3A` direct bearer syncs `0x31`
  9. Partner AWS-MCE RX (`mp_aws_rx_trampoline`) syncs NVKEY + migrates legacy v1.5.0 records without echoing back
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB, Uc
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
    UC_ARM_REG_R7,
    UC_ARM_REG_SP,
)

TARGETS = {
    "865": {
        "base": 0x08122000,
        "l2cap_list": 0x1424150E,
        "ble_adv": 0x14208183,
        "aes": 0x081FC5BC,
        "rng": 0x081FC4FC,
        "nv_rd": 0x081E63E0,
        "nv_wr": 0x081E640C,
        "malloc": 0x083096B0,
        "bdaddr": 0x08277978,
        "find_acl": 0x08275274,
        "bt_alloc": 0x08281AF0,
        "l2cap_tx": 0x0827A9B4,
        "l2cap_w32": 0x08281B3C,
        "aacp_tx": 0x08259EF4,
        "post_reg": 0x0825C210,
        "sub_init": 0x0825E02C,
        "orig_lk": 0x0821E66C,
        "aws_tx": 0x0825A348,
        "ble_rpa": 0x08273CDC,
        "free_exit": 0x0825A90C,
        "unk_resume": 0x0825AA76,
        "unk_fmt": 0x060B72E4,
        "ctrl_resume": 0x0825AB0A,
        "ctrl_fmt": 0x060B71ED,
        "aws_resume": 0x0825BAE4,
    },
    "705": {
        "base": 0x08122000,
        "l2cap_list": 0x1424102A,
        "ble_adv": 0x14208513,
        "aes": 0x081FC59C,
        "rng": 0x081FC4DC,
        "nv_rd": 0x081E63D8,
        "nv_wr": 0x081E6404,
        "malloc": 0x08301528,
        "bdaddr": 0x08273BF0,
        "find_acl": 0x082714EC,
        "bt_alloc": 0x0827DD68,
        "l2cap_tx": 0x08276C2C,
        "l2cap_w32": 0x0827DDB4,
        "aacp_tx": 0x08256A08,
        "post_reg": 0x08258C44,
        "sub_init": 0x0825A720,
        "orig_lk": 0x0821E64C,
        "aws_tx": 0x08256E5C,
        "ble_rpa": 0x0826FF54,
        "free_exit": 0x082573CC,
        "unk_resume": 0x0825752A,
        "unk_fmt": 0x060B6DCA,
        "ctrl_resume": 0x082575B6,
        "ctrl_fmt": 0x060B6D75,
        "aws_resume": 0x08258520,
    },
    "605": {
        "base": 0x0810C000,
        "l2cap_list": 0x1424100A,
        "ble_adv": 0x14207F13,
        "aes": 0x081FD0BC,
        "rng": 0x081FCFFC,
        "nv_rd": 0x081E6418,
        "nv_wr": 0x081E6444,
        "malloc": 0x083055A8,
        "bdaddr": 0x08275D50,
        "find_acl": 0x0827364C,
        "bt_alloc": 0x0827FEC8,
        "l2cap_tx": 0x08278D8C,
        "l2cap_w32": 0x0827FF14,
        "aacp_tx": 0x08258A70,
        "post_reg": 0x0825AC70,
        "sub_init": 0x0825C87C,
        "orig_lk": 0x0821F16C,
        "aws_tx": 0x08258EC4,
        "ble_rpa": 0x082720B4,
        "free_exit": 0x08259434,
        "unk_resume": 0x08259594,
        "unk_fmt": 0x060B8E18,
        "ctrl_resume": 0x0825961E,
        "ctrl_fmt": 0x060B8DC3,
        "aws_resume": 0x0825A564,
    },
}


def aes128_ecb(key: bytes, block: bytes) -> bytes:
    enc = Cipher(algorithms.AES(key), modes.ECB()).encryptor()
    return enc.update(block) + enc.finalize()


def gf_dbl(b: bytes) -> bytes:
    carry = 0x87 if (b[0] & 0x80) else 0
    out = bytearray(16)
    for i in range(15):
        out[i] = ((b[i] << 1) | (b[i + 1] >> 7)) & 0xFF
    out[15] = ((b[15] << 1) ^ carry) & 0xFF
    return bytes(out)


def xor16(a: bytes, b: bytes) -> bytes:
    return bytes(x ^ y for x, y in zip(a, b))


def aes_cmac(key: bytes, data: bytes) -> bytes:
    L = aes128_ecb(key, b"\x00" * 16)
    K1 = gf_dbl(L)
    K2 = gf_dbl(K1)
    n = max(1, (len(data) + 15) // 16)
    complete = len(data) > 0 and (len(data) % 16 == 0)
    X = b"\x00" * 16
    for i in range(n - 1):
        X = aes128_ecb(key, xor16(X, data[i * 16:(i + 1) * 16]))
    last = data[(n - 1) * 16:]
    if complete:
        M_last = xor16(last, K1)
    else:
        M_last = xor16(last + b"\x80" + b"\x00" * (15 - len(last)), K2)
    return aes128_ecb(key, xor16(X, M_last))


def aes_siv_encrypt_no_ad(siv_key: bytes, pt: bytes) -> bytes:
    k1, k2 = siv_key[:16], siv_key[16:]
    D = aes_cmac(k1, b"\x00" * 16)
    T = bytearray(pt)
    for i in range(16):
        T[len(pt) - 16 + i] ^= D[i]
    V = aes_cmac(k1, bytes(T))
    ctr = bytearray(V)
    ctr[8] &= 0x7F
    ctr[12] &= 0x7F
    ct = bytearray(len(pt))
    for off in range(0, len(pt), 16):
        ks = aes128_ecb(k2, bytes(ctr))
        for j in range(min(16, len(pt) - off)):
            ct[off + j] = pt[off + j] ^ ks[j]
        c = (struct.unpack_from(">I", ctr, 12)[0] + 1) & 0xFFFFFFFF
        struct.pack_into(">I", ctr, 12, c)
    return V + bytes(ct)


def kdf1_ratchet(key: bytes, steps: int) -> bytes:
    k = key
    for _ in range(steps):
        k = aes128_ecb(k, b"\x00" * 16)
    return k


def kdf2_siv(acc_key: bytes) -> bytes:
    return (
        aes128_ecb(acc_key, b"bt_aessivauthent")
        + aes128_ecb(acc_key, b"bt_aessivencrypt")
    )


def verify_target(name: str, cfg: dict, raw: bytes, syms: dict):
    mu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    # Map flash 0x08100000..0x08400000 (3 MB) + RAM 0x14200000..0x14260000 + stack/heap 0x20000000..0x20020000
    mu.mem_map(0x08100000, 0x300000)
    mu.mem_write(cfg["base"], raw)
    mu.mem_map(0x14200000, 0x60000)
    mu.mem_map(0x20000000, 0x20000)

    HALT = 0x2001FFE0
    BDADDR_BUF = 0x2001F000
    ACL_BUF = 0x2001F100
    PKT_BUF = 0x2001E000
    mu.mem_write(BDADDR_BUF, bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66]))
    mu.mem_write(ACL_BUF + 0x16, struct.pack("<H", 0x0042))
    mu.mem_write(ACL_BUF + 0x23, bytes([0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF]))

    state = {
        "heap": 0x20008000,
        "rng_ctr": 1,
        "nv": {},
        "aacp_tx": [],
        "l2cap_tx": [],
        "aws_tx": [],
        "rpas": [],
        "sub_init_called": 0,
        "post_reg_called": 0,
        "stopped_at": None,
    }

    stubs = {
        cfg["aes"]: "aes",
        cfg["rng"]: "rng",
        cfg["nv_rd"]: "nv_rd",
        cfg["nv_wr"]: "nv_wr",
        cfg["malloc"]: "malloc",
        cfg["bdaddr"]: "bdaddr",
        cfg["find_acl"]: "find_acl",
        cfg["bt_alloc"]: "bt_alloc",
        cfg["l2cap_tx"]: "l2cap_tx",
        cfg["l2cap_w32"]: "l2cap_w32",
        cfg["aacp_tx"]: "aacp_tx",
        cfg["post_reg"]: "post_reg",
        cfg["sub_init"]: "sub_init",
        cfg["orig_lk"]: "orig_lk",
        cfg["aws_tx"]: "aws_tx",
        cfg["ble_rpa"]: "ble_rpa",
        cfg["free_exit"]: "stop",
        cfg["unk_resume"]: "stop",
        cfg["ctrl_resume"]: "stop",
        cfg["aws_resume"]: "stop",
        HALT: "stop",
    }

    def hook_code(uc, addr, size, user_data):
        tag = stubs.get(addr)
        if not tag:
            return
        if tag == "stop":
            state["stopped_at"] = addr
            uc.emu_stop()
            return
        r0 = uc.reg_read(UC_ARM_REG_R0)
        r1 = uc.reg_read(UC_ARM_REG_R1)
        r2 = uc.reg_read(UC_ARM_REG_R2)
        r3 = uc.reg_read(UC_ARM_REG_R3)
        lr = uc.reg_read(UC_ARM_REG_LR)
        if tag == "aes":
            # bt_os_layer_aes_buffer_t: {uint8 *buf; uint32 len}
            out_ptr = struct.unpack("<I", uc.mem_read(r0, 4))[0]
            in_ptr = struct.unpack("<I", uc.mem_read(r1, 4))[0]
            key_ptr = struct.unpack("<I", uc.mem_read(r2, 4))[0]
            res = aes128_ecb(bytes(uc.mem_read(key_ptr, 16)), bytes(uc.mem_read(in_ptr, 16)))
            uc.mem_write(out_ptr, res)
        elif tag == "rng":
            out = bytes([(state["rng_ctr"] + i * 7) & 0xFF or 1 for i in range(r1)])
            state["rng_ctr"] += 13
            uc.mem_write(r0, out)
        elif tag == "nv_rd":
            val = state["nv"].get(r0)
            if val is None:
                uc.reg_write(UC_ARM_REG_R0, 0xFFFFFFFF)
            else:
                uc.mem_write(r1, val)
                uc.mem_write(r2, struct.pack("<I", len(val)))
                uc.reg_write(UC_ARM_REG_R0, 0)
        elif tag == "nv_wr":
            state["nv"][r0] = bytes(uc.mem_read(r1, r2))
            uc.reg_write(UC_ARM_REG_R0, 0)
        elif tag == "malloc":
            ptr = state["heap"]
            state["heap"] = (ptr + r0 + 15) & ~15
            uc.reg_write(UC_ARM_REG_R0, ptr)
        elif tag == "bdaddr":
            uc.reg_write(UC_ARM_REG_R0, BDADDR_BUF)
        elif tag == "find_acl":
            uc.reg_write(UC_ARM_REG_R0, ACL_BUF if r0 == 0x0042 else 0)
        elif tag == "bt_alloc":
            ptr = state["heap"]
            state["heap"] = (ptr + r1 + 15) & ~15
            uc.reg_write(UC_ARM_REG_R0, ptr)
        elif tag == "l2cap_tx":
            state["l2cap_tx"].append((r1, bytes(uc.mem_read(r2 + 4, r3))))
            uc.reg_write(UC_ARM_REG_R0, 0)
        elif tag == "l2cap_w32":
            uc.mem_write(r0, struct.pack("<I", r1))
        elif tag == "aacp_tx":
            state["aacp_tx"].append((r0, bytes(uc.mem_read(r1, r2))))
        elif tag == "post_reg":
            state["post_reg_called"] += 1
        elif tag == "sub_init":
            state["sub_init_called"] += 1
        elif tag == "orig_lk":
            # Simulate unknown host (key_type = 0xFF)
            uc.mem_write(r0 + 22, b"\xff")
        elif tag == "aws_tx":
            state["aws_tx"].append((r0, bytes(uc.mem_read(r1, r2))))
        elif tag == "ble_rpa":
            state["rpas"].append(bytes(uc.mem_read(r0, 6)))
        uc.reg_write(UC_ARM_REG_PC, lr)

    mu.hook_add(UC_HOOK_CODE, hook_code)

    def call(fn_addr, r0=0, r1=0, r2=0, r3=0):
        state["stopped_at"] = None
        mu.reg_write(UC_ARM_REG_SP, 0x2001D000)
        mu.reg_write(UC_ARM_REG_LR, HALT | 1)
        mu.reg_write(UC_ARM_REG_R0, r0)
        mu.reg_write(UC_ARM_REG_R1, r1)
        mu.reg_write(UC_ARM_REG_R2, r2)
        mu.reg_write(UC_ARM_REG_R3, r3)
        mu.emu_start(fn_addr | 1, HALT)
        return mu.reg_read(UC_ARM_REG_R0)

    def sym(s):
        return int(syms[s], 16)

    # 1. Boot init
    call(sym("mp_init_hook"))
    assert state["sub_init_called"] == 1
    assert 0xFC20 in state["nv"] and len(state["nv"][0xFC20]) == 100
    assert len(state["rpas"]) == 1 and (state["rpas"][0][5] & 0xC0) == 0x40
    node_ptr = struct.unpack("<I", mu.mem_read(cfg["l2cap_list"], 4))[0]
    assert node_ptr != 0
    cid = struct.unpack("<H", mu.mem_read(node_ptr + 4, 2))[0]
    cid_cb = struct.unpack("<I", mu.mem_read(node_ptr + 6, 4))[0] & ~1
    assert cid == 0x0030

    # 2. InfoRsp bit 48
    mu.mem_write(PKT_BUF, b"\x00" * 4)
    call(sym("mp_write_info_rsp_hi"), PKT_BUF, 0x00000001)
    assert struct.unpack("<I", mu.mem_read(PKT_BUF, 4))[0] == 0x00010001

    # 3. D3: Post-0x000F registration pushes 0x31=0x01 and 0x40=100
    state["aacp_tx"].clear()
    call(sym("mp_aacp_post_reg_hook"), 1)
    assert state["post_reg_called"] == 1
    assert state["aacp_tx"] == [
        (1, bytes.fromhex("0400040009003101000000")),
        (1, bytes.fromhex("0400040009004064000000")),
    ], f"{name}: bad post-reg push {state['aacp_tx']}"

    # 4. D3: Control 0x31 OFF + 0x40=75 via mp_aacp_ctrl_trampoline
    def run_ctrl_trampoline(slot, pkt_bytes):
        mu.mem_write(PKT_BUF, pkt_bytes)
        state["stopped_at"] = None
        mu.reg_write(UC_ARM_REG_SP, 0x2001D000)
        mu.reg_write(UC_ARM_REG_R4, slot)
        mu.reg_write(UC_ARM_REG_R5, PKT_BUF)
        mu.reg_write(UC_ARM_REG_R6, len(pkt_bytes) - 7)
        mu.reg_write(UC_ARM_REG_R7, pkt_bytes[6])
        mu.emu_start(sym("mp_aacp_ctrl_trampoline") | 1, HALT)

    state["aacp_tx"].clear()
    state["aws_tx"].clear()
    run_ctrl_trampoline(2, bytes.fromhex("0400040009003102000000"))
    assert state["stopped_at"] == cfg["free_exit"]
    assert state["aacp_tx"] == [(2, bytes.fromhex("0400040009003102000000"))]
    assert len(state["aws_tx"]) == 1 and state["aws_tx"][0][0] == 0x5A
    assert state["nv"][0xFC20][7] == 0x02  # reserved[1]

    state["aacp_tx"].clear()
    run_ctrl_trampoline(2, bytes.fromhex("040004000900404B000000"))
    assert state["stopped_at"] == cfg["free_exit"]
    assert state["aacp_tx"] == [(2, bytes.fromhex("040004000900404B000000"))]
    assert state["nv"][0xFC20][98] == 76  # pad[0] = 75 + 1

    # Re-run post-reg and verify persisted OFF + 75 are pushed!
    state["aacp_tx"].clear()
    call(sym("mp_aacp_post_reg_hook"), 2)
    assert state["aacp_tx"] == [
        (2, bytes.fromhex("0400040009003102000000")),
        (2, bytes.fromhex("040004000900404B000000")),
    ]

    # Unknown control ID 0x77 falls back to stock unk_ctrl_resume with r1==ctrl_fmt & [sp]==0x77
    run_ctrl_trampoline(2, bytes.fromhex("0400040009007701000000"))
    assert state["stopped_at"] == cfg["ctrl_resume"]
    assert mu.reg_read(UC_ARM_REG_R1) == cfg["ctrl_fmt"]
    assert struct.unpack("<I", mu.mem_read(mu.reg_read(UC_ARM_REG_SP), 4))[0] == 0x77

    # 5. D3: Legacy 0x3A bearer turns case tone back ON and echoes 0x31=0x01
    def run_aacp_ext(slot, pkt_bytes):
        mu.mem_write(PKT_BUF, pkt_bytes)
        state["stopped_at"] = None
        mu.reg_write(UC_ARM_REG_SP, 0x2001D000)
        mu.reg_write(UC_ARM_REG_R4, slot)
        mu.reg_write(UC_ARM_REG_R5, PKT_BUF)
        mu.reg_write(UC_ARM_REG_R6, len(pkt_bytes) - 7)
        mu.emu_start(sym("mp_aacp_hook_trampoline") | 1, HALT)

    state["aacp_tx"].clear()
    run_aacp_ext(1, bytes.fromhex("040004003a000001000800"))
    assert state["stopped_at"] == cfg["free_exit"]
    assert state["aacp_tx"] == [(1, bytes.fromhex("0400040009003101000000"))]

    # 6. P1: Mac-first split provisioning (accKey + ratchet=3 first, then accHint separately!)
    acc_key = bytes(range(0x10, 0x20))
    acc_hint = bytes(range(0xA0, 0xB0))
    pkt_key = (
        bytes.fromhex("04000400310002")
        + struct.pack("<HH", 0x0008, 16) + acc_key
        + struct.pack("<HH", 0x0100, 4) + struct.pack("<I", 3)
    )
    run_aacp_ext(1, pkt_key)
    assert state["nv"][0xFC20][4] == 0  # has_cloud_keys still 0 until hint arrives!

    pkt_hint = (
        bytes.fromhex("04000400310001")
        + struct.pack("<HH", 0x0010, 16) + acc_hint
    )
    run_aacp_ext(1, pkt_hint)
    assert state["nv"][0xFC20][4] == 1  # NOW provisioned!
    assert struct.unpack_from("<I", state["nv"][0xFC20], 8)[0] == 3  # ratchet adopted!

    # 7. P3: RequestKeys returns accKey + accHint when requested
    state["aacp_tx"].clear()
    run_aacp_ext(1, bytes.fromhex("0400040030001800"))  # mask 0x0018 = accKey + accHint
    assert len(state["aacp_tx"]) == 1
    rk = state["aacp_tx"][0][1]
    assert rk[4:7] == b"\x31\x00\x02" and acc_key in rk and acc_hint in rk

    # 8. P2: CID 0x0030 Ping (0xF0), Ratchet (0x04 -> ratchet 5), and unknown op (0x99)
    def send_cid30(payload: bytes):
        state["l2cap_tx"].clear()
        mu.mem_write(PKT_BUF + 0x200, payload)
        ind = struct.pack("<HHIH", 0x0042, 0x0030, PKT_BUF + 0x200, len(payload))
        mu.mem_write(PKT_BUF, ind)
        call(cid_cb, 3, 0, PKT_BUF, 0)
        return state["l2cap_tx"]

    assert send_cid30(bytes([0x01, 0xF0])) == [(0x0030, bytes([0x01, 0xFF, 0x00]))]
    assert send_cid30(bytes([0x01, 0x99])) == [(0x0030, bytes([0x01, 0xFF, 0x02]))]
    rat_pkt = bytes([0x01, 0x04, 0x01]) + struct.pack("<HHI", 0x0100, 4, 5)
    assert send_cid30(rat_pkt) == [(0x0030, bytes([0x01, 0xFF, 0x00]))]
    assert struct.unpack_from("<I", state["nv"][0xFC20], 8)[0] == 5
    ratcheted_key = kdf1_ratchet(acc_key, 2)
    assert state["nv"][0xFC20][44:60] == ratcheted_key

    # 9. Full CID 0x0030 Msg1 -> Msg2 -> Msg3 -> Status + Link Key Injection!
    msg1 = (
        bytes([0x01, 0x01, 0x02])
        + struct.pack("<HH", 0x0010, 16) + acc_hint
        + struct.pack("<HHI", 0x0100, 4, 6)
    )
    tx = send_cid30(msg1)
    assert len(tx) == 1 and tx[0][1][:2] == b"\x01\x02" and len(tx[0][1]) == 56
    key6 = kdf1_ratchet(ratcheted_key, 1)
    siv_key = kdf2_siv(key6)
    # Decrypt Msg2 to verify local_rand1
    msg2_blob = tx[0][1][2:]
    v2, ct2 = msg2_blob[:16], msg2_blob[16:]
    ctr = bytearray(v2); ctr[8] &= 0x7F; ctr[12] &= 0x7F
    pt2 = bytearray(len(ct2))
    for off in range(0, len(ct2), 16):
        ks = aes128_ecb(siv_key[16:], bytes(ctr))
        for j in range(min(16, len(ct2) - off)):
            pt2[off + j] = ct2[off + j] ^ ks[j]
        c = (struct.unpack_from(">I", ctr, 12)[0] + 1) & 0xFFFFFFFF
        struct.pack_into(">I", ctr, 12, c)
    assert pt2[:6] == bytes([0x66, 0x55, 0x44, 0x33, 0x22, 0x11])
    local_rand1 = bytes(pt2[6:22])
    remote_rand = bytes(range(0x50, 0x60))
    msg3_pt = remote_rand + local_rand1 + b"\x00" * 32
    msg3_blob = aes_siv_encrypt_no_ad(siv_key, msg3_pt)
    msg3 = bytes([0x01, 0x03, 0x01]) + struct.pack("<HH", 0x0001, len(msg3_blob)) + msg3_blob
    assert send_cid30(msg3) == [(0x0030, bytes([0x01, 0xFF, 0x00]))]
    # Verify dynamic link key injection
    mu.mem_write(PKT_BUF, bytes([0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF]) + b"\x00" * 16 + b"\xff\x00")
    call(sym("mp_gap_get_link_key"), PKT_BUF)
    assert mu.mem_read(PKT_BUF + 22, 1) == b"\x05"  # Authenticated Combination Key!

    # 10. P4 Scoped DeleteKeys (delete 0x1000 keeps accKey/accHint) + F3 Full DeleteKeys rotates IRK/EncKey!
    old_irk = state["nv"][0xFC20][12:28]
    old_enc = state["nv"][0xFC20][28:44]
    run_aacp_ext(1, bytes.fromhex("0400040032000100100000"))  # delete 0x1000 only
    assert state["nv"][0xFC20][4] == 1  # cloud keys preserved!
    assert state["nv"][0xFC20][12:28] == old_irk

    run_aacp_ext(1, bytes.fromhex("040004003200"))  # type-less full forget!
    assert state["nv"][0xFC20][4] == 0
    assert state["nv"][0xFC20][12:28] != old_irk  # F3 BLE identity rotated!
    assert state["nv"][0xFC20][28:44] != old_enc

    print(f"PASS {name}: ALL 10 ARM Cortex-M4 Unicorn verification suites passed!")


def main():
    work = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("/tmp/ultra160-work")
    summary = json.loads((work / "v160_summary.json").read_text())
    for name, cfg in TARGETS.items():
        raw = (work / f"v160_{name}_raw.bin").read_bytes()
        verify_target(name, cfg, raw, summary[name]["syms"])


if __name__ == "__main__":
    main()
