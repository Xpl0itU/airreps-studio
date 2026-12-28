//! S865 stock function at 0x082a2698 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a2698.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! accepted code set as a `matches!` pattern, each FFI
//! call in its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the code halfword at the object's self-relative
//! +4 must be one of six accepted values, else the code
//! is reported and the call ends; a callee resolves the
//! code to a second object, into which the source's
//! byte at +6 and halfword at +2 are stamped at +5/+6,
//! and the outcome is reported to two callees), but the
//! codes' meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

/// One volatile halfword write.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

#[no_mangle]
pub extern "C" fn fn_082a2698(obj: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let base = obj.wrapping_add(unsafe { read_half(obj) } as u32);
    let code = unsafe { read_half(base.wrapping_add(4)) } as u32;
    let matched = matches!(code, 0x206E | 0xFE05 | 0x206F | 0xFE06 | 0xFE38 | 0xFE39);
    if !matched {
        unsafe { ext_08309150(obj, a1, 0xFE39, code) };
        return 0;
    }
    let v = unsafe { ext_082abdb2(code, 3, code, code) };
    if v == 0 {
        return 1;
    }
    let dst = v.wrapping_add(unsafe { read_half(v) } as u32);
    let b6 = unsafe { read_byte(base.wrapping_add(6)) };
    unsafe { write_byte(dst.wrapping_add(5), b6) };
    let h2 = unsafe { read_half(base.wrapping_add(2)) } as u32;
    unsafe { write_half(dst.wrapping_add(6), h2 as u16) };
    unsafe { ext_08309150(obj, 3, h2, dst) };
    unsafe { ext_082abc2c(v, 3, h2, dst) };
    0
}
