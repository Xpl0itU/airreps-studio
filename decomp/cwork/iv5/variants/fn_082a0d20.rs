//! S865 stock function at 0x082a0d20 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a0d20.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bb9d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2fdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global state block; the tested flag byte is at +131.
const STATE: u32 = 0x14242DCC;
const FLAG_BYTE_OFF_131: u32 = 131;
/// Offset added to the probed object for the check
/// callee.
const PROBE_OFF_0X2B0: u32 = 0x2B0;
/// The tag byte sits three bytes before the buffer end.
const TAG_BACK_OFF: u32 = 3;
/// Object offsets: the byte forwarded on the tail path
/// and the byte set at its end.
const BYTE_OFF_4: u32 = 4;
const BYTE_OFF_594: u32 = 594;

/// Volatile halfword read at a raw address (the caller
/// buffer and the probed object are raw memory).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_082a0d20(base: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let end = base.wrapping_add(read_u16(base));
    let tag = read_u8(end.wrapping_sub(TAG_BACK_OFF));
    let probed = unsafe { ext_082d0ab0(tag, fwd1, fwd2, end) };
    let probe_cell = probed.wrapping_add(PROBE_OFF_0X2B0);
    let mut check = unsafe { ext_082d2fdc(0x1B, probe_cell, fwd2, fwd3) };
    if check == 0 {
        check = unsafe { ext_082d2fdc(0x32, probe_cell, fwd2, fwd3) };
    }
    if check == 0 {
        check = unsafe { ext_082d2fdc(0x47, probe_cell, fwd2, fwd3) };
    }
    if check == 0 {
        check = unsafe { ext_082d2fdc(0x46, probe_cell, fwd2, fwd3) };
    }
    if check != 0 {
        unsafe { ext_08309150(base, probe_cell, fwd2, fwd3) };
        return 0;
    }
    let flag_byte = read_u8(STATE.wrapping_add(FLAG_BYTE_OFF_131));
    if flag_byte == 1 {
        unsafe { ext_081fd344(check, 0x060C46AE, check, flag_byte) };
        return 5;
    }
    let byte_at_4 = read_u8(probed.wrapping_add(BYTE_OFF_4));
    unsafe { ext_081fd344(check, 0x060C4717, 1, byte_at_4) };
    unsafe { ext_082bb9d0(probed, 0x060C4717, 1, byte_at_4) };
    unsafe { ext_082d0d90(probed, 0x32, base, byte_at_4) };
    write_u8(probed.wrapping_add(BYTE_OFF_594), 1);
    check
}
