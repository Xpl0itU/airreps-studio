//! S865 stock function at 0x081f2e9c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081f2e9c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a first callee's result is logged, a fixed-size object
//! is obtained from an allocator-style callee keyed by a
//! global byte, and on success the object's header is
//! initialised: zeroed bytes, a 2 at +1 and the low
//! halfword of the first argument at +2), but what the
//! object is is not established, so the entry keeps its
//! fn_ name.
//!
//! Task MO (2026-12-29): the seven zero byte stores at
//! +4..+10 are written explicitly, as the C writes
//! them — MJ snapshot 3 measured the store loop at
//! 1.8931x the C leg (emulator counts); the loop cost
//! four instructions per byte where the C pays one
//! store. The volatile store sequence is unchanged.

#![no_std]

extern "C" {
    fn ext_081ecd40(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fdb00(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global key byte for the allocator-style callee.
const GLOBAL_BYTE: u32 = 0x14230E60;
/// Header offsets in the obtained object (mechanical).
const HDR_BYTE_OFF_0: u32 = 0;
const HDR_BYTE_OFF_1: u32 = 1;
const HDR_HALF_OFF_2: u32 = 2;

/// Volatile byte read at a raw address (the global byte
/// is raw memory at a fixed address).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_081f2e9c(value: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let first = unsafe { ext_081fdb00(value, fwd1, fwd2, fwd3) };
    unsafe { ext_08309260(0x083393DC, 0x06023E34, 0x08, first) };
    let key = read_u8(GLOBAL_BYTE);
    let object = unsafe { ext_081f4214(0x5B, 0x0E15, 0x0B, key) };
    if object == 0 {
        return 0;
    }
    write_u8(object.wrapping_add(HDR_BYTE_OFF_0), 0);
    write_u8(object.wrapping_add(HDR_BYTE_OFF_1), 2);
    write_u16(object.wrapping_add(HDR_HALF_OFF_2), value as u16);
    write_u8(object.wrapping_add(4), 0);
    write_u8(object.wrapping_add(5), 0);
    write_u8(object.wrapping_add(6), 0);
    write_u8(object.wrapping_add(7), 0);
    write_u8(object.wrapping_add(8), 0);
    write_u8(object.wrapping_add(9), 0);
    write_u8(object.wrapping_add(10), 0);
    // OC Phase 1 (NX R1 F12): stock tail-branches to
    // 0x081ecd40 with (object, the global byte re-read,
    // 0xB, the byte as first read).
    let key2 = read_u8(GLOBAL_BYTE);
    unsafe { ext_081ecd40(object, key2, 0x0B, key) }
}
