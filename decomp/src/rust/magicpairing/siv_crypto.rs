//! AES-SIV (RFC 5297) + KDFs for the MagicPairing module —
//! Rust port (Task NT) of `src/magicpairing/siv_crypto.c`.
//! Behaviour transcribed from the C; the baseline is the C
//! module itself, and the proof is the Unicorn harness
//! battery + the C-vs-Rust differential (RESULTS-NT).
//!
//! The memory primitives keep the C's exact semantics:
//! `mp_memcmp` returns the OR-accumulated XOR difference
//! (not a -1/0/+1 ordering), and every copy/fill is an
//! element loop — no core memory helpers are called, per
//! the idiom standard v2 §2.

use core::ffi::c_void;

/// Firmware AES binding (see the crate root's targets):
/// one scoped transmute of the per-target address, the
/// FN_THUMB shape of the C header.
use crate::fw_aes_encrypt;

#[inline(never)]
#[no_mangle]
pub extern "C" fn mp_memcpy(dst: *mut c_void, src: *const c_void, n: usize) {
    let d = dst as *mut u8;
    let s = src as *const u8;
    for i in 0..n {
        // One scoped volatile read+write per element;
        // the extent is the caller's, exactly as in the
        // C. Volatile keeps the loop a loop (no libcall
        // synthesis, idiom standard v2 §2).
        unsafe {
            let v = core::ptr::read_volatile(s.add(i));
            core::ptr::write_volatile(d.add(i), v);
        }
    }
}

#[inline(never)]
#[no_mangle]
pub extern "C" fn mp_memset(dst: *mut c_void, val: u8, n: usize) {
    let d = dst as *mut u8;
    for i in 0..n {
        unsafe { core::ptr::write_volatile(d.add(i), val) };
    }
}

#[inline(never)]
#[no_mangle]
pub extern "C" fn mp_memcmp(a: *const c_void, b: *const c_void, n: usize) -> i32 {
    let pa = a as *const u8;
    let pb = b as *const u8;
    let mut diff: u8 = 0;
    for i in 0..n {
        diff |= unsafe { core::ptr::read_volatile(pa.add(i)) ^ core::ptr::read_volatile(pb.add(i)) };
    }
    diff as i32
}

#[inline(never)]
#[no_mangle]
pub extern "C" fn mp_is_all_zero(buf: *const u8, n: usize) -> i32 {
    let mut acc: u8 = 0;
    for i in 0..n {
        acc |= unsafe { core::ptr::read_volatile(buf.add(i)) };
    }
    (acc == 0) as i32
}

/// A zeroed local buffer, built the v2 way (idiom
/// standard §1/§2): a MaybeUninit frame with every
/// element written by an explicit volatile loop — a
/// zeroed array literal that is read lowers to a
/// refused libcall, and returning the buffer from a
/// helper fn makes LLVM materialise it through a
/// temporary + __aeabi_memcpy (measured, Task NT), so
/// the buffer is constructed in place by this macro.
macro_rules! zbuf {
    ($name:ident, $n:expr) => {
        // Constructed in place: a buffer returned from a
        // helper is materialised by LLVM through a
        // temporary + __aeabi_memcpy when its address
        // escapes (measured, Task NT). The binding is
        // written in full by mp_memset before any read —
        // the chain-honest zeroing discipline, in the
        // same call shape the C uses.
        let mut $name: [u8; $n] =
            unsafe { core::mem::MaybeUninit::uninit().assume_init() };
        crate::siv_crypto::mp_memset(
            $name.as_mut_ptr() as *mut core::ffi::c_void,
            0,
            $n,
        );
    };
}
pub(crate) use zbuf;

/// Single-block AES-128-ECB backed by the Airoha hardware
/// AES driver. Note: the stock driver's encrypt entry
/// requires out.length == 32 (non-cacheable DMA block),
/// so the C stages the output through a 32-byte buffer;
/// the staging is part of the behaviour and is kept.
#[no_mangle]
pub extern "C" fn mp_aes128_ecb(key: *const u8, input: *const u8, out: *mut u8) {
    zbuf!(out_buf, 32);
    zbuf!(in_buf, 16);
    zbuf!(key_buf, 16);
    mp_memcpy(in_buf.as_mut_ptr() as *mut c_void, input as *const c_void, 16);
    mp_memcpy(key_buf.as_mut_ptr() as *mut c_void, key as *const c_void, 16);
    fw_aes_encrypt(out_buf.as_mut_ptr(), 32, in_buf.as_ptr(), 16, key_buf.as_ptr(), 16);
    mp_memcpy(out as *mut c_void, out_buf.as_ptr() as *const c_void, 16);
}

#[inline(always)]
fn xor16(out: *mut u8, a: &[u8; 16], b: &[u8; 16]) {
    for i in 0..16 {
        unsafe { *out.add(i) = a[i] ^ b[i] };
    }
}

/// RFC 5297 Section 2.3: dbl(S) in GF(2^128), poly
/// x^128 + x^7 + x^2 + x + 1. The carry is written in the
/// C's shift form ((int32_t)(int8_t)in[0] >> 31) & 0x87 —
/// semantically the sign-bit test; the form is kept so
/// the transcription is auditable against the C.
#[inline(always)]
fn gf128_dbl(input: &[u8; 16], out: &mut [u8; 16]) {
    let carry = (((input[0] as i8 as i32) >> 31) & 0x87) as u8;
    for i in 0..15 {
        out[i] = (input[i] << 1) | (input[i + 1] >> 7);
    }
    out[15] = (input[15] << 1) ^ carry;
}

/// RFC 4493 AES-128-CMAC (any length, including 0, 16,
/// 38, 64 — the lengths the module produces).
fn aes128_cmac(key: *const u8, msg: *const u8, len: usize, mac: &mut [u8; 16]) {
    zbuf!(zero, 16);
    zbuf!(l, 16);
    zbuf!(k1, 16);
    zbuf!(k2, 16);
    mp_aes128_ecb(key, zero.as_ptr(), l.as_mut_ptr());
    gf128_dbl(&l, &mut k1);
    gf128_dbl(&k1, &mut k2);

    let mut n = (len + 15) / 16;
    let complete: bool;
    if n == 0 {
        n = 1;
        complete = false;
    } else {
        complete = len % 16 == 0;
    }

    zbuf!(last_block, 16);
    let tail = (n - 1) * 16;
    if complete {
        for i in 0..16 {
            last_block[i] = unsafe { *msg.add(tail + i) } ^ k1[i];
        }
    } else {
        let rem = len - tail;
        zbuf!(padded, 16);
        let pp = padded.as_mut_ptr();
        if rem > 0 {
            mp_memcpy(pp as *mut c_void, unsafe { msg.add(tail) } as *const c_void, rem);
        }
        unsafe { *pp.add(rem) = 0x80 };
        xor16(last_block.as_mut_ptr(), &padded, &k2);
    }

    zbuf!(x, 16);
    zbuf!(y, 16);
    let mut i = 0;
    while i + 1 < n {
        for j in 0..16 {
            y[j] = x[j] ^ unsafe { *msg.add(i * 16 + j) };
        }
        mp_aes128_ecb(key, y.as_ptr(), x.as_mut_ptr());
        i += 1;
    }
    xor16(y.as_mut_ptr(), &x, &last_block);
    mp_aes128_ecb(key, y.as_ptr(), mac.as_mut_ptr());
}

/// F5 fix (fork): S2V for plaintext longer than the
/// staging buffer in s2v_no_ad. Computes exactly the
/// RFC 5297 result — T = pt with the final 16 bytes
/// XORed with D, then AES-CMAC over T — by streaming
/// the CBC-MAC chain, so no large stack buffer is
/// needed. (The C's history: plaintext > 80 bytes
/// previously fell through and left the SIV output
/// uninitialised; unreachable with today's 38/64-byte
/// callers, kept fixed here identically.)
fn s2v_no_ad_large(k1: *const u8, pt: *const u8, pt_len: usize, v: &mut [u8; 16]) {
    zbuf!(zero, 16);
    zbuf!(d, 16);
    zbuf!(l, 16);
    zbuf!(k1_sub, 16);
    zbuf!(k2_sub, 16);
    aes128_cmac(k1, zero.as_ptr(), 16, &mut d);
    mp_aes128_ecb(k1, zero.as_ptr(), l.as_mut_ptr());
    gf128_dbl(&l, &mut k1_sub);
    gf128_dbl(&k1_sub, &mut k2_sub);

    let n = (pt_len + 15) / 16; // number of CMAC blocks, >= 6 here
    let complete = pt_len % 16 == 0;
    zbuf!(x, 16);
    zbuf!(y, 16);
    zbuf!(last_block, 16);

    // Chain every block before the D-XOR window verbatim.
    // The window is the final 16 plaintext bytes: exactly
    // the last block when the length is a multiple of 16,
    // otherwise it straddles the last two blocks (offset
    // `rem` into the penultimate block).
    let verbatim = if complete { n - 1 } else { n - 2 };
    let mut i = 0;
    while i < verbatim {
        for j in 0..16 {
            y[j] = x[j] ^ unsafe { *pt.add(i * 16 + j) };
        }
        mp_aes128_ecb(k1, y.as_ptr(), x.as_mut_ptr());
        i += 1;
    }
    if complete {
        for j in 0..16 {
            last_block[j] = (unsafe { *pt.add((n - 1) * 16 + j) } ^ d[j]) ^ k1_sub[j];
        }
    } else {
        let rem = pt_len - (n - 1) * 16; // 1..15
        zbuf!(blk, 16);
        mp_memcpy(
            blk.as_mut_ptr() as *mut c_void,
            unsafe { pt.add((n - 2) * 16) } as *const c_void,
            16,
        );
        let dp = d.as_ptr();
        for j in rem..16 {
            blk[j] ^= unsafe { *dp.add(j - rem) };
        }
        xor16(y.as_mut_ptr(), &x, &blk);
        mp_aes128_ecb(k1, y.as_ptr(), x.as_mut_ptr());
        zbuf!(padded, 16);
        mp_memcpy(
            padded.as_mut_ptr() as *mut c_void,
            unsafe { pt.add((n - 1) * 16) } as *const c_void,
            rem,
        );
        let pp = padded.as_mut_ptr();
        let dp2 = d.as_ptr();
        for j in 0..rem {
            unsafe { *pp.add(j) ^= *dp2.add(16 - rem + j) };
        }
        unsafe { *pp.add(rem) = 0x80 };
        xor16(last_block.as_mut_ptr(), &padded, &k2_sub);
    }
    xor16(y.as_mut_ptr(), &x, &last_block);
    mp_aes128_ecb(k1, y.as_ptr(), v.as_mut_ptr());
}

/// RFC 5297 Section 2.4 S2V(K1, [plaintext]) with ZERO
/// AD components (verified against macOS bluetoothd
/// ccsiv_one_shot with adata=NULL, adata_len=0 — the
/// C's verification note, carried over).
fn s2v_no_ad(k1: *const u8, pt: *const u8, pt_len: usize, v: &mut [u8; 16]) {
    zbuf!(zero, 16);
    zbuf!(d, 16);
    aes128_cmac(k1, zero.as_ptr(), 16, &mut d);

    // Max MagicPairing plaintext is 64 bytes (38B
    // Acc->Host, 64B Host->Acc); the staging is 80.
    zbuf!(t, 80);
    if pt_len > 80 {
        s2v_no_ad_large(k1, pt, pt_len, v);
    } else if pt_len >= 16 {
        mp_memcpy(t.as_mut_ptr() as *mut c_void, pt as *const c_void, pt_len);
        let tp = t.as_mut_ptr();
        for i in 0..16 {
            unsafe { *tp.add(pt_len - 16 + i) ^= d[i] };
        }
        aes128_cmac(k1, t.as_ptr(), pt_len, v);
    } else {
        zbuf!(dbl_d, 16);
        zbuf!(padded, 16);
        gf128_dbl(&d, &mut dbl_d);
        if pt_len > 0 {
            mp_memcpy(padded.as_mut_ptr() as *mut c_void, pt as *const c_void, pt_len);
        }
        let pp = padded.as_mut_ptr();
        unsafe { *pp.add(pt_len) = 0x80 };
        zbuf!(t_head, 16);
        xor16(t_head.as_mut_ptr(), &dbl_d, &padded);
        mp_memcpy(
            t.as_mut_ptr() as *mut c_void,
            t_head.as_ptr() as *const c_void,
            16,
        );
        aes128_cmac(k1, t.as_ptr(), 16, v);
    }
}

/// RFC 5297 Section 2.6 AES-CTR with
/// Q = V & (1^64 || 0 || 1^31 || 0 || 1^31).
fn aes_ctr_siv(k2: *const u8, siv: *const u8, input: *const u8, len: usize, out: *mut u8) {
    zbuf!(ctr, 16);
    mp_memcpy(ctr.as_mut_ptr() as *mut c_void, siv as *const c_void, 16);
    ctr[8] &= 0x7f;
    ctr[12] &= 0x7f;

    let mut low: u32 = ((ctr[12] as u32) << 24)
        | ((ctr[13] as u32) << 16)
        | ((ctr[14] as u32) << 8)
        | (ctr[15] as u32);

    zbuf!(ks, 16);
    let mut off = 0;
    while off < len {
        ctr[12] = (low >> 24) as u8;
        ctr[13] = (low >> 16) as u8;
        ctr[14] = (low >> 8) as u8;
        ctr[15] = low as u8;
        mp_aes128_ecb(k2, ctr.as_ptr(), ks.as_mut_ptr());
        let chunk = if len - off < 16 { len - off } else { 16 };
        let ksp = ks.as_ptr();
        for i in 0..chunk {
            unsafe { *out.add(off + i) = *input.add(off + i) ^ *ksp.add(i) };
        }
        low = low.wrapping_add(1);
        off += 16;
    }
}

#[no_mangle]
pub extern "C" fn mp_aes_siv_encrypt(
    siv_key: *const u8,
    pt: *const u8,
    pt_len: usize,
    out_siv_ct: *mut u8,
) {
    // The C computes S2V directly into the output's
    // first 16 bytes, then CTRs in place over the rest;
    // staging V in a local and moving it with mp_memcpy
    // produces the identical output bytes.
    zbuf!(v, 16);
    s2v_no_ad(siv_key, pt, pt_len, &mut v);
    mp_memcpy(out_siv_ct as *mut c_void, v.as_ptr() as *const c_void, 16);
    aes_ctr_siv(
        unsafe { siv_key.add(16) },
        out_siv_ct,
        pt,
        pt_len,
        unsafe { out_siv_ct.add(16) },
    );
}

#[no_mangle]
pub extern "C" fn mp_aes_siv_decrypt(
    siv_key: *const u8,
    siv_ct: *const u8,
    siv_ct_len: usize,
    out_pt: *mut u8,
) -> i32 {
    if siv_ct_len < 16 {
        return -1;
    }
    let pt_len = siv_ct_len - 16;
    aes_ctr_siv(
        unsafe { siv_key.add(16) },
        siv_ct,
        unsafe { siv_ct.add(16) },
        pt_len,
        out_pt,
    );
    zbuf!(expected_v, 16);
    s2v_no_ad(siv_key, out_pt, pt_len, &mut expected_v);
    if mp_memcmp(expected_v.as_ptr() as *const c_void, siv_ct as *const c_void, 16) != 0 {
        mp_memset(out_pt as *mut c_void, 0, pt_len);
        return -1;
    }
    0
}

/// KDF1: Key Ratcheting — acc_key = AES-128-ECB(acc_key,
/// 0^16) repeated `steps` times, in place on the
/// caller's buffer exactly as in the C (the ECB stages
/// its input internally, so the in-place form is exact).
#[no_mangle]
pub extern "C" fn mp_kdf1_ratchet(key: *mut u8, steps: u32) {
    zbuf!(zero, 16);
    zbuf!(next, 16);
    for _ in 0..steps {
        mp_aes128_ecb(key, zero.as_ptr(), next.as_mut_ptr());
        mp_memcpy(key as *mut c_void, next.as_ptr() as *const c_void, 16);
    }
}

/// KDF2: SIV_Key = AES(acc_key, "bt_aessivauthent") ||
/// AES(acc_key, "bt_aessivencrypt").
#[no_mangle]
pub extern "C" fn mp_kdf2_siv_key(acc_key: *const u8, siv_key: *mut u8) {
    const K_AUTH: [u8; 16] = *b"bt_aessivauthent";
    const K_ENC: [u8; 16] = *b"bt_aessivencrypt";
    mp_aes128_ecb(acc_key, K_AUTH.as_ptr(), siv_key);
    mp_aes128_ecb(acc_key, K_ENC.as_ptr(), unsafe { siv_key.add(16) });
}

/// KDF3: LinkKey = AES(local_rand2, remote_rand) XOR
/// AES(remote_rand, 0^16).
#[no_mangle]
pub extern "C" fn mp_kdf3_link_key(local_rand2: *const u8, remote_rand: *const u8, link_key: *mut u8) {
    zbuf!(zero, 16);
    zbuf!(t1, 16);
    zbuf!(t2, 16);
    mp_aes128_ecb(local_rand2, remote_rand, t1.as_mut_ptr());
    mp_aes128_ecb(remote_rand, zero.as_ptr(), t2.as_mut_ptr());
    xor16(link_key, &t1, &t2);
}

/// BLE RPA ah(IRK, prand), verified against macOS LE_AH
/// (the C's note, carried over):
/// - irk_le is in BLE/HCI LSB-first order (as sent in
///   AACP 0x0031 TLV 0x0001).
/// - LE_AH reverses irk_le -> irk_be before
///   AES-128-ECB(irk_be, 0^13 || prand_be).
/// - Output rpa_le is in BLE air / HCI LSB-first order:
///   { hash_be[2], hash_be[1], hash_be[0], prand_be[2],
///     prand_be[1], prand_be[0] }.
#[no_mangle]
pub extern "C" fn mp_derive_ble_rpa(irk_le: *const u8, rand3: *const u8, rpa_le: *mut u8) {
    zbuf!(irk_be, 16);
    zbuf!(pt, 16);
    zbuf!(e, 16);
    for i in 0..16 {
        irk_be[i] = unsafe { *irk_le.add(15 - i) };
    }
    pt[13] = unsafe { (*rand3 & 0x3f) | 0x40 }; // RPA top bits = 01
    pt[14] = unsafe { *rand3.add(1) };
    pt[15] = unsafe { *rand3.add(2) };
    mp_aes128_ecb(irk_be.as_ptr(), pt.as_ptr(), e.as_mut_ptr());
    unsafe {
        *rpa_le = e[15];
        *rpa_le.add(1) = e[14];
        *rpa_le.add(2) = e[13];
        *rpa_le.add(3) = pt[15];
        *rpa_le.add(4) = pt[14];
        *rpa_le.add(5) = pt[13];
    }
}
