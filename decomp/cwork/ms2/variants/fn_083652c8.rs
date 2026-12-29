//! S865 stock function at 0x083652c8 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0836/app_fn_083652c8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI call in its own scoped block, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_08364e74(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed state block base.
const STATE: u32 = 0x04025B98;
/// State block offsets (bytes): the mode byte at +340,
/// the object pointer at +556, the header pointer at
/// +736, the flag byte at +852, and the byte at +0x100D.
const STATE_OFF_MODE: u32 = 340;
const STATE_OFF_OBJECT: u32 = 556;
const STATE_OFF_HEADER: u32 = 736;
const STATE_OFF_FLAG_852: u32 = 852;
const STATE_OFF_BYTE_100D: u32 = 0x100D;
/// Object offsets (bytes): the two compared words at
/// +184/+176 and the halfword at +192.
const OBJ_OFF_WORD_184: u32 = 184;
const OBJ_OFF_WORD_176: u32 = 176;
const OBJ_OFF_HALF_192: u32 = 192;
/// Header offsets (bytes).
const HDR_OFF_WORD_8: u32 = 8;
const HDR_OFF_WORD_12: u32 = 12;
const HDR_OFF_HALF_16: u32 = 16;
const HDR_OFF_BYTE_18: u32 = 18;
const HDR_OFF_BYTE_30: u32 = 30;
const HDR_OFF_BYTE_31: u32 = 31;
const HDR_OFF_BYTE_32: u32 = 32;
const HDR_OFF_BYTE_33: u32 = 33;

/// Volatile byte read at a raw address (the state block,
/// the object and the header are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte read at a raw address, unextended (the
/// byte copied into the header at +30).
#[inline(always)]
fn read_byte(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile halfword write at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word write at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile word read from the state block at a byte
/// offset.
#[inline(always)]
fn state_word(off: u32) -> u32 {
    read_u32(STATE.wrapping_add(off))
}

#[no_mangle]
pub extern "C" fn fn_083652c8(input: u32, fwd1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // MS2 shrink restatement: every state access is
    // taken relative to the mode-byte anchor
    // (STATE + 340), the anchor the codegen already
    // materialises; the byte at +0x100D then rides
    // the same register instead of an absolute
    // movw/movt pair. Addresses are unchanged.
    let anchor = STATE.wrapping_add(STATE_OFF_MODE);
    let mode = read_u8(anchor);
    if mode & 0x20 != 0 {
        return input;
    }
    if mode & 0x80 != 0 {
        return input;
    }
    let obj = read_u32(anchor.wrapping_add(STATE_OFF_OBJECT - STATE_OFF_MODE));
    let x = read_u32(obj.wrapping_add(OBJ_OFF_WORD_184));
    let y = read_u32(obj.wrapping_add(OBJ_OFF_WORD_176));
    if x == y {
        return input;
    }
    let hdrp = read_u32(anchor.wrapping_add(STATE_OFF_HEADER - STATE_OFF_MODE));
    let hp = hdrp.wrapping_add(read_u16(hdrp));
    let old16 = read_u16(hp.wrapping_add(HDR_OFF_HALF_16));
    // FFI call in its own scoped block.
    unsafe { ext_08364e74(3, fwd1, x.wrapping_sub(y), read_u16(hdrp)) };
    let obj_r = read_u32(anchor.wrapping_add(STATE_OFF_OBJECT - STATE_OFF_MODE));
    let y2 = read_u32(obj_r.wrapping_add(OBJ_OFF_WORD_176));
    write_u32(hp.wrapping_add(HDR_OFF_WORD_8), y2);
    write_u32(hp.wrapping_add(HDR_OFF_WORD_12), y2.wrapping_add(0x40) & !0xF0000000);
    let obj2 = read_u32(anchor.wrapping_add(STATE_OFF_OBJECT - STATE_OFF_MODE));
    let n16 = read_u16(obj2.wrapping_add(OBJ_OFF_HALF_192));
    let b31 = read_u8(hp.wrapping_add(HDR_OFF_BYTE_31));
    write_u16(hp.wrapping_add(HDR_OFF_HALF_16), n16 as u16);
    write_u8(hp.wrapping_add(HDR_OFF_BYTE_32), 7);
    let nb31 = (b31 | !7) & !1;
    let b33 = read_u8(hp.wrapping_add(HDR_OFF_BYTE_33));
    let ne = n16 != old16;
    write_u8(hp.wrapping_add(HDR_OFF_BYTE_31), nb31 as u8);
    write_u8(hp.wrapping_add(HDR_OFF_BYTE_33), (b33 & !7) as u8);
    if ne {
        write_u8(anchor.wrapping_add(STATE_OFF_FLAG_852 - STATE_OFF_MODE), 1);
    }
    // MS2: the C reloads the +31 byte here, but the
    // only intervening writes are to +33 and to the
    // state block — the value is the nb31 just stored,
    // so the reload is a local fact, not a read.
    let b31b = nb31 & !2;
    write_u8(hp.wrapping_add(HDR_OFF_BYTE_31), b31b as u8);
    let b30 = unsafe {
        core::ptr::read_volatile(
            (anchor as *const u8).add((STATE_OFF_BYTE_100D - STATE_OFF_MODE) as usize),
        )
    };
    write_u8(hp.wrapping_add(HDR_OFF_BYTE_30), b30);
    // The twelve bytes at +18..+29 are two identical
    // 6-byte groups (FF FF FF FF 00 00); stored wide
    // (MS2 shrink, ME §2.4 form): the same bytes.
    write_u32(hp.wrapping_add(HDR_OFF_BYTE_18), 0xFFFF_FFFF);
    write_u16(hp.wrapping_add(HDR_OFF_BYTE_18 + 4), 0);
    write_u32(hp.wrapping_add(HDR_OFF_BYTE_18 + 6), 0xFFFF_FFFF);
    write_u16(hp.wrapping_add(HDR_OFF_BYTE_18 + 10), 0);
    let obj3 = read_u32(anchor.wrapping_add(STATE_OFF_OBJECT - STATE_OFF_MODE));
    let tail = read_u32(obj3.wrapping_add(OBJ_OFF_WORD_176));
    write_u32(obj3.wrapping_add(OBJ_OFF_WORD_184), tail);
    input
}
