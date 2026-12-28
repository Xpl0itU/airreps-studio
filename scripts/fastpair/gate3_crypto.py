"""JZ Gate 3 -- stock crypto ABI verification (S865, emulator).

Part A: SHA-256. Drives the REAL stock Update (0x0823C564) and Final
(0x0823C5DE) -- and through them the compression core fn_0823be6c --
with a harness-initialised context, against hashlib. Context layout
derived from the wrappers' own reads/writes:
  +0x00 u32 total length lo, +0x04 u32 total length hi,
  +0x08 state[8], +0x28 block buffer[64]. No separate Init record and
  no H0 table exist in the image; the harness initialises the state
  with the FIPS 180-4 constants in the byte order the Final's output
  loop implies, and the digest comparisons convict or confirm it.
  One runtime dependency: the compression core scrubs its frame on
  exit through a wipe handler registered in the RAM cell at
  0x14207650 (dispatcher at 0x0823BDA0, called as (ptr, 0, size) --
  the memset signature). Stock crypto init populates the cell on a
  booted device; the harness seeds it with the stock memset
  (0x082665C0), whose signature matches exactly.
  Second runtime dependency: Update's memcpy call goes through the
  import thunk at 0x08309DE0 to a mask-ROM function at 0x04000378.
  The harness maps the ROM window and stubs that address with exact
  memcpy semantics.

Part B: uECC P-256. Curve descriptor B at 0x0830F6F8 (getter
0x081FBFC0; pair A at 0x0830F644 is secp192r1). Entries under test:
uECC_shared_secret 0x081FC04C(pub, priv, secret, curve), its SMP
wrapper 0x081FD240(pub, priv, secret), uECC_make_key 0x081FBFC8 and
its SMP wrapper 0x081FD21C, uECC_set_rng 0x081FBFAC. The independent
reference is a pure-Python P-256 implementation below; the stock
descriptor's p/n/G/b are first checked against the standard constants
so the reference and the stock code are anchored to the same curve.
Measured byte orders: the descriptor's constants are little-endian
byte strings of the integers, while every key/secret byte string at
the API boundary is BIG-endian (the Bluetooth SMP convention).
Measured guard: shared_secret returns 0 when the result point would
equal the peer point or its negation (private scalar 1 or n-1) --
a contributory-behaviour rejection, irrelevant for real keys but
part of the pinned ABI.
"""
import hashlib
import struct
import sys

sys.path.insert(0, __file__.rsplit("/", 1)[0])
from fp_harness_common import Harness, Results, install_rom_stubs, RAW_PATH, RAW_BASE

# ---------------------------------------------------------------- SHA-256
SHA_UPDATE = 0x0823C564
SHA_FINAL = 0x0823C5DE
H0 = [0x6A09E667, 0xBB67AE85, 0x3C6EF372, 0xA54FF53A,
      0x510E527F, 0x9B05688C, 0x1F83D9AB, 0x5BE0CD19]


def sha256_stock(h, data, chunk=None, state_fmt="<8I"):
    ctx = h.alloc(0x100)
    h.wr32(ctx + 0, 0)
    h.wr32(ctx + 4, 0)
    h.wr(ctx + 8, struct.pack(state_fmt, *H0))
    buf = h.alloc(len(data) + 64)
    if data:
        h.wr(buf, data)
    if chunk is None:
        r = h.call(SHA_UPDATE, r0=ctx, r1=buf, r2=len(data))
        assert r == 0, "update ret %#x" % r
    else:
        off = 0
        while off < len(data):
            n = min(chunk, len(data) - off)
            r = h.call(SHA_UPDATE, r0=ctx, r1=buf + off, r2=n)
            assert r == 0, "update ret %#x" % r
            off += n
    out = h.alloc(32)
    h.call(SHA_FINAL, r0=ctx, r1=out)
    return h.rd(out, 32)


# ---------------------------------------------------------------- P-256
P = 0xFFFFFFFF00000001000000000000000000000000FFFFFFFFFFFFFFFFFFFFFFFF
N = 0xFFFFFFFF00000000FFFFFFFFFFFFFFFFBCE6FAADA7179E84F3B9CAC2FC632551
B = 0x5AC635D8AA3A93E7B3EBBD55769886BC651D06B0CC53B0F63BCE3C3E27D2604B
GX = 0x6B17D1F2E12C4247F8BCE6E563A440F277037D812DEB33A0F4A13945D898C296
GY = 0x4FE342E2FE1A7F9B8EE7EB4A7C0F9E162BCE33576B315ECECBB6406837BF51F5
G = (GX, GY)


def ec_add(p1, p2):
    if p1 is None:
        return p2
    if p2 is None:
        return p1
    x1, y1 = p1
    x2, y2 = p2
    if x1 == x2 and (y1 + y2) % P == 0:
        return None
    if p1 == p2:
        m = (3 * x1 * x1 - 3) * pow(2 * y1, -1, P) % P
    else:
        m = (y2 - y1) * pow(x2 - x1, -1, P) % P
    x3 = (m * m - x1 - x2) % P
    return x3, (m * (x1 - x3) - y1) % P


def ec_mul(k, pt=G):
    r = None
    while k:
        if k & 1:
            r = ec_add(r, pt)
        pt = ec_add(pt, pt)
        k >>= 1
    return r


AES_ENCRYPT = 0x081FC5BC   # mode wrapper: core 0x081FC3C0 with r3=1
AES_DECRYPT = 0x081FC5C2   # mode wrapper: core 0x081FC3C0 with r3=0
CURVE_B = 0x0830F6F8
UECC_SET_RNG = 0x081FBFAC
UECC_MAKE_KEY = 0x081FBFC8
UECC_SHARED_SECRET = 0x081FC04C
SMP_GEN_KEY = 0x081FD21C        # wrapper: (priv_out?, pub_out?) -- pinned below
SMP_SHARED_SECRET = 0x081FD240  # wrapper: (pub, priv, secret)
RNG_WORD_FN = 0x081D719C        # SMP RNG callback's word source
FAKE_RNG_FN = 0x08000101        # harness hook address for the direct-entry test


def main():
    res = Results("gate3 stock crypto ABI")
    h = Harness()

    # ---- Part A: SHA-256 -------------------------------------------
    h.wr32(0x14207650, 0x082665C0 | 1)  # wipe-handler cell := stock memset
    # Mask-ROM window + import-thunk stubs (memcpy, log) and the ROM-RAM
    # window: the AES core's working contexts live at fixed addresses
    # 0x04249598..0x042495F8, re-initialised by the core on every call.
    install_rom_stubs(h)
    vectors = [
        (b"", None),
        (b"abc", None),
        (b"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq", None),
        (bytes(range(256)) * 4, 7),
        (b"\x61" * 1000, 65),
        (b"\x00" * 119, None),
    ]
    fmt = "<8I"
    ok_all = True
    for data, chunk in vectors:
        try:
            got = sha256_stock(h, data, chunk, fmt)
        except AssertionError as e:
            res.check("sha256 len=%d chunk=%s" % (len(data), chunk), False, str(e))
            ok_all = False
            continue
        want = hashlib.sha256(data).digest()
        ok = got == want
        ok_all = ok_all and ok
        res.check("sha256 len=%d chunk=%s" % (len(data), chunk), ok,
                  "got %s want %s" % (got.hex()[:16], want.hex()[:16]))
    res.check("SHA-256 ABI pinned: ctx{len@0, state@8 LE words, buf@0x28}, "
              "Update(ctx,data,len)->0, Final(ctx,out)", ok_all)

    # ---- Part B: uECC P-256 ----------------------------------------
    fields = h.rd(CURVE_B, 4)
    res.check("curve B fields: num_words=8 num_bytes=32 num_n_bits=256",
              fields[0] == 8 and fields[1] == 32
              and struct.unpack("<H", fields[2:4])[0] == 256,
              "fields=%s" % fields.hex())

    def rd_int(addr):
        return int.from_bytes(h.rd(addr, 32), "little")
    res.check("curve B p == secp256r1 prime", rd_int(CURVE_B + 4) == P)
    res.check("curve B n == secp256r1 order", rd_int(CURVE_B + 0x24) == N)
    gx = rd_int(CURVE_B + 0x44)
    gy = rd_int(CURVE_B + 0x64)
    res.check("curve B G == secp256r1 generator (LE byte storage)",
              (gx, gy) == (GX, GY), "gx=%064x" % gx)
    res.check("curve B b == secp256r1 b", rd_int(CURVE_B + 0x84) == B)
    res.check("python reference: G on curve",
              (GY * GY - (GX * GX * GX - 3 * GX + B)) % P == 0)
    res.check("python reference: n*G == infinity", ec_mul(N) is None)

    def to_uecc(x):
        return x.to_bytes(32, "big")

    def from_uecc(bts):
        return int.from_bytes(bts, "big")

    priv_buf = h.alloc(32)
    pub_buf = h.alloc(64)
    sec_buf = h.alloc(32)

    def shared_secret_stock(d, peer_pt, via_wrapper):
        h.wr(priv_buf, to_uecc(d))
        h.wr(pub_buf, to_uecc(peer_pt[0]) + to_uecc(peer_pt[1]))
        h.wr(sec_buf, b"\x00" * 32)
        if via_wrapper:
            r = h.call(SMP_SHARED_SECRET, r0=pub_buf, r1=priv_buf, r2=sec_buf)
        else:
            r = h.call(UECC_SHARED_SECRET, r0=pub_buf, r1=priv_buf,
                       r2=sec_buf, r3=CURVE_B)
        return r, h.rd(sec_buf, 32)

    cases = [
        ("d=2, peer=G", 2, G),
        ("d=fixed, peer=7G", 0x1234567890ABCDEF1234567890ABCDEF1234567890ABCDEF1234567890ABCDEF, ec_mul(7)),
        ("d=random, peer=11G", 0xDEADBEEF1234567890ABCDEF00112233445566778899AABBCCDDEEFF00112233, ec_mul(11)),
    ]
    for name, d, peer in cases:
        want_x = ec_mul(d, peer)[0]
        for via in (False, True):
            r, got = shared_secret_stock(d, peer, via)
            ok = r == 1 and from_uecc(got) == want_x
            res.check("shared_secret %s (%s)" % (name, "SMP wrapper" if via else "direct"),
                      ok, "ret=%d" % r)
    # Documented stock guard: result == +/- peer point is rejected.
    for name, d, peer in [("d=1, peer=G", 1, G), ("d=n-1, peer=3G", N - 1, ec_mul(3))]:
        r, _got = shared_secret_stock(d, peer, False)
        res.check("shared_secret %s rejected by the +/-peer guard" % name, r == 0,
                  "ret=%d" % r)

    # Kernel SMP self-test debug key pair (net/bluetooth/smp.c,
    # CONFIG_BT_SELFTEST_SMP test_debug_key; the arrays there are
    # little-endian serialisations of the spec debug keys).
    debug_sk = bytes([
        0xBD, 0x1A, 0x3C, 0xCD, 0xA6, 0xB8, 0x99, 0x58,
        0x99, 0xB7, 0x40, 0xEB, 0x7B, 0x60, 0xFF, 0x4A,
        0x50, 0x3F, 0x10, 0xD2, 0xE3, 0xB3, 0xC9, 0x74,
        0x38, 0x5F, 0xC5, 0xA3, 0xD4, 0xF6, 0x49, 0x3F])
    debug_pk = bytes([
        0xE6, 0x9D, 0x35, 0x0E, 0x48, 0x01, 0x03, 0xCC,
        0xDB, 0xFD, 0xF4, 0xAC, 0x11, 0x91, 0xF4, 0xEF,
        0xB9, 0xA5, 0xF9, 0xE9, 0xA7, 0x83, 0x2C, 0x5E,
        0x2C, 0xBE, 0x97, 0xF2, 0xD2, 0x03, 0xB0, 0x20,
        0x8B, 0xD2, 0x89, 0x15, 0xD0, 0x8E, 0x1C, 0x74,
        0x24, 0x30, 0xED, 0x8F, 0xC2, 0x45, 0x63, 0x76,
        0x5C, 0x15, 0x52, 0x5A, 0xBF, 0x9A, 0x32, 0x63,
        0x6D, 0xEB, 0x2A, 0x65, 0x49, 0x9C, 0x80, 0xDC])
    d_dbg = int.from_bytes(debug_sk, "little")
    pk_dbg = (int.from_bytes(debug_pk[:32], "little"),
              int.from_bytes(debug_pk[32:], "little"))
    res.check("kernel debug key pair consistent under the python reference",
              ec_mul(d_dbg) == pk_dbg)
    r, got = shared_secret_stock(d_dbg, G, False)
    res.check("shared_secret(debug_sk, G) == debug_pk.x (kernel SMP vector)",
              r == 1 and from_uecc(got) == pk_dbg[0], "ret=%d" % r)

    # make_key, via the SMP wrapper (its own RNG callback, word source stubbed)
    state = {"ctr": 0x9E3779B9}

    def rng_word(hh, regs):
        state["ctr"] = (state["ctr"] * 1664525 + 1013904223) & 0xFFFFFFFF
        hh.wr32(regs[0], state["ctr"])
        return 0  # 0 == success for this callee
    h.stub(RNG_WORD_FN, "rng_word", rng_word)

    buf_a = h.alloc(64)
    buf_b = h.alloc(64)
    r = h.call(SMP_GEN_KEY, r0=buf_a, r1=buf_b)
    a_bytes = h.rd(buf_a, 64)
    b_bytes = h.rd(buf_b, 64)
    # Determine which buffer is the 32-byte private scalar and which the
    # 64-byte public point, by curve arithmetic, not by assumption.
    pinned = None
    for priv_b, pub_b, tag in ((a_bytes, b_bytes, "arg0=priv, arg1=pub"),
                               (b_bytes, a_bytes, "arg0=pub, arg1=priv")):
        d = from_uecc(priv_b[:32])
        if not (1 <= d < N):
            continue
        pt = (from_uecc(pub_b[:32]), from_uecc(pub_b[32:64]))
        if ec_mul(d) == pt:
            pinned = tag
            break
    res.check("SMP make-key wrapper returns 1", r == 1, "ret=%d" % r)
    res.check("SMP make-key wrapper arg order pinned by curve arithmetic",
              pinned is not None, pinned or "no order satisfied pub == priv*G")

    # make_key, direct entry with a harness RNG installed via the real setter
    rng_fill = {"n": 0}

    def fake_rng(hh, regs):
        dest, size = regs[0], regs[1]
        data = bytes(((rng_fill["n"] + i) * 37 + 11) & 0xFF for i in range(size))
        rng_fill["n"] += 1
        hh.wr(dest, data)
        return 1
    # install the hook by hand: FAKE_RNG_FN is not a stock function
    from unicorn import UC_HOOK_CODE
    from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_LR, UC_ARM_REG_R0

    def rng_hook(uc, address, size, _ud):
        regs = [uc.reg_read(x) for x in (UC_ARM_REG_R0, UC_ARM_REG_R0 + 1)]
        fake_rng(h, regs)
        uc.reg_write(UC_ARM_REG_R0, 1)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
    h.uc.hook_add(UC_HOOK_CODE, rng_hook, begin=FAKE_RNG_FN & ~1, end=(FAKE_RNG_FN & ~1) + 2)
    h.call(UECC_SET_RNG, r0=FAKE_RNG_FN)
    pub2 = h.alloc(64)
    priv2 = h.alloc(32)
    r = h.call(UECC_MAKE_KEY, r0=pub2, r1=priv2, r2=CURVE_B)
    d2 = from_uecc(h.rd(priv2, 32))
    pt2 = (from_uecc(h.rd(pub2, 32)), from_uecc(h.rd(pub2 + 32, 32)))
    res.check("direct uECC_make_key(pub, priv, curve) returns 1 and pub == priv*G",
              r == 1 and 1 <= d2 < N and ec_mul(d2) == pt2, "ret=%d" % r)

    # ---- Part C: AES-128 -- verified to the hardware-engine boundary --
    # The stock AES is the bt_os_layer driver over a hardware DMA
    # crypto engine (channel manager at 0xE0180000, NVIC interaction);
    # there is NO software AES anywhere in the image (no S-box, no
    # T-tables -- searched). The driver ABI is what the module wraps,
    # and it is verified here: the mode wrappers (0x081FC5BC sets
    # r3=1, 0x081FC5C2 sets r3=0, both tail-branch to the core at
    # 0x081FC3C0) and the descriptor consumption, observed by running
    # both entries through their software stages: the core copies the
    # key into its ROM-RAM context at 0x042495B8 and the input at
    # 0x04249598 before the engine handoff. The engine data path
    # itself is hardware, absent from the corpus like the mask ROM;
    # the Fast Pair battery models these two entries with a software
    # AES (the MagicPairing battery precedent). Descriptors follow
    # MagicPairing's verified usage: (out, in, key), each {ptr, len},
    # out buffer 32 bytes.
    h.uc.mem_map(0xE0180000, 0x1000)   # engine window (status bit0 = 0)
    h.uc.mem_map(0xE000E000, 0x1000)   # NVIC window
    for a in (0x040005B0, 0x040005F4):
        h.stub_log(a, "rom_os_%x" % a)

    img = open(RAW_PATH, "rb").read()

    def raw16(vma):
        return struct.unpack_from("<H", img, vma - RAW_BASE)[0]
    res.check("AES mode wrappers: 0x081FC5BC is 'movs r3,#1', "
              "0x081FC5C2 is 'movs r3,#0', same core",
              raw16(AES_ENCRYPT) == 0x2301 and raw16(AES_DECRYPT) == 0x2300)

    def aes_consume(entry, key, data):
        kb = h.alloc(16); h.wr(kb, key)
        ib = h.alloc(16); h.wr(ib, data)
        ob = h.alloc(32)
        d_out = h.alloc(8); h.wr32(d_out, ob); h.wr32(d_out + 4, 32)
        d_in = h.alloc(8); h.wr32(d_in, ib); h.wr32(d_in + 4, 16)
        d_key = h.alloc(8); h.wr32(d_key, kb); h.wr32(d_key + 4, 16)
        h.wr(0x04249580, b"\x00" * 0x100)
        try:
            h.call(entry, r0=d_out, r1=d_in, r2=d_key)
        except Exception:
            pass  # the engine handoff faults in the emulator; the
            # software stages before it are the verified boundary
        return (h.rd(0x042495B8, 16) == key
                and h.rd(0x04249598, 16) == data)

    fips_key = bytes(range(16))
    fips_pt = bytes.fromhex("00112233445566778899aabbccddeeff")
    res.check("AES encrypt entry consumes (out,in,key) descriptors: "
              "key+input land in the driver context",
              aes_consume(AES_ENCRYPT, fips_key, fips_pt))
    res.check("AES decrypt entry consumes (out,in,key) descriptors: "
              "key+input land in the driver context",
              aes_consume(AES_DECRYPT, fips_key, fips_pt))

    ok = res.summary()
    if ok:
        print("VERDICT: SHA-256 (Update/Final/core) and uECC P-256 "
              "(make_key/shared_secret, big-endian key byte strings, "
              "SMP wrappers) fully verified against independent "
              "references; AES-128 verified to the hardware-engine "
              "boundary (mode wrappers + descriptor ABI).")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
