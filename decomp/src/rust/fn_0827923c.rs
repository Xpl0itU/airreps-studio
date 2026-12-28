//! S865 stock function at 0x0827923c — Rust port (Task IR6)
//! of the Task IJ readability rewrite in
//! `src/app/0827/app_fn_0827923c.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the first callee validates the second argument
//! (0x03FFFFF1 on failure); the byte at the fixed record
//! +1 is announced, re-read and stored at the head of
//! the first argument, whose address + 1 is published
//! into the record at +12; a nonzero word in the second
//! fixed block at +48 then triggers a registration
//! call), but the records' roles are not established,
//! so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082752bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281ef2(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The two fixed blocks and the failure code.
const REC_ADDR: u32 = 0x142086D0;
const TABLE2: u32 = 0x14241518;
const FAIL_CODE: u32 = 0x03FFFFF1;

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

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile word write.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn fn_0827923c(out: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_082752bc(a1, a1, a2, a3) };
    if v == 0 {
        return FAIL_CODE;
    }
    let b = unsafe { read_byte(REC_ADDR.wrapping_add(1)) } as u32;
    unsafe { ext_081fc2e4(0x0830F803, 0x060462E7, 1, b) };
    let b2 = unsafe { read_byte(REC_ADDR.wrapping_add(1)) };
    unsafe { write_byte(out, b2) };
    unsafe { write_word(REC_ADDR.wrapping_add(12), out.wrapping_add(1)) };
    let w = unsafe { read_word(TABLE2.wrapping_add(48)) };
    if w != 0 {
        unsafe { ext_08281ef2(w, 0x0827902D, REC_ADDR, TABLE2) };
    }
    0
}
