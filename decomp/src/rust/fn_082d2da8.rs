//! S865 stock function at 0x082d2da8 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082d2da8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (two symmetric halves over the object at the second
//! argument: while the halfword at +8 is nonzero, a
//! pending word at +12 is flushed through a callee (with a
//! log call when set) and the halfword cleared on success;
//! then, while the byte at +16 is set, the word at +36 is
//! flushed the same way through the other callee with the
//! byte at +32, and the byte cleared on success; both
//! halves reload the fields they test), but what the
//! object or the flushes represent is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d189e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Field offsets in the object (mechanical).
const HALF_OFF_8: u32 = 8;
const WORD_OFF_12: u32 = 12;
const BYTE_OFF_16: u32 = 16;
const BYTE_OFF_32: u32 = 32;
const WORD_OFF_36: u32 = 36;

/// Volatile halfword read at a raw address (the caller
/// object is raw memory).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_082d2da8(fwd0: u32, object: u32, fwd2: u32, _unused3: u32) -> u32 {
    if read_u16(object.wrapping_add(HALF_OFF_8)) != 0 {
        let pending = read_u32(object.wrapping_add(WORD_OFF_12));
        if pending != 0 {
            unsafe { ext_08267dd4(0x0832E881, 0x08330730, 0x0365, pending) };
        }
        // The tested halfword is reloaded for the flush
        // call, as in the C.
        let flushed = unsafe {
            ext_08309bb0(
                read_u16(object.wrapping_add(HALF_OFF_8)),
                1,
                fwd2,
                pending,
            )
        };
        write_u32(object.wrapping_add(WORD_OFF_12), flushed);
        if flushed == 0 {
            return 0;
        }
        write_u16(object.wrapping_add(HALF_OFF_8), 0);
    }
    if read_u8(object.wrapping_add(BYTE_OFF_16)) == 0 {
        return 1;
    }
    let pending2 = read_u32(object.wrapping_add(WORD_OFF_36));
    if pending2 != 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x08330730, 0x036F, pending2) };
    }
    let flushed2 = unsafe {
        ext_082d189e(
            fwd0,
            read_u8(object.wrapping_add(BYTE_OFF_32)),
            fwd2,
            pending2,
        )
    };
    write_u32(object.wrapping_add(WORD_OFF_36), flushed2);
    if flushed2 == 0 {
        return 0;
    }
    write_u8(object.wrapping_add(BYTE_OFF_16), 0);
    1
}
