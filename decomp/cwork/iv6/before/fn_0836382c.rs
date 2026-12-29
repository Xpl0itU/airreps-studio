//! S865 stock function at 0x0836382c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_0836382c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (pulse pairs on control bits of the
//! peripheral at 0xB0010000, a 21-bit product computed
//! from the caller's byte at +22 and programmed into
//! the registers at +1328/+1332, then enable bits and
//! two flag bytes), but the peripheral program's
//! purpose is not established, so the entry keeps its
//! fn_ name.

#![no_std]

/// Peripheral register block base.
const BASE: u32 = 0xB0010000;
/// Field mask for the two programmed registers.
const FIELD: u32 = 0x001FFFFF;

/// One control register, addressed by byte offset.
#[inline(always)]
fn reg(off: usize) -> *mut u32 {
    (BASE as *mut u8).wrapping_add(off) as *mut u32
}

/// Set a control bit, then clear it again — the C's
/// pulse pairs, in its order.
#[inline(always)]
unsafe fn pulse(off: usize, bit: u32) {
    let r = reg(off);
    core::ptr::write_volatile(r, core::ptr::read_volatile(r) | bit);
    core::ptr::write_volatile(r, core::ptr::read_volatile(r) & !bit);
}

/// Set a control bit and leave it set.
#[inline(always)]
unsafe fn set_bit(off: usize, bit: u32) {
    let r = reg(off);
    core::ptr::write_volatile(r, core::ptr::read_volatile(r) | bit);
}

#[no_mangle]
pub extern "C" fn fn_0836382c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses to the peripheral registers
    // and the caller's byte: the unsafe boundary
    // (memory-mapped registers are genuinely raw).
    unsafe {
        pulse(1372, 0x02);
        pulse(1416, 0x20);
        pulse(1416, 0x80);
        let b = core::ptr::read_volatile((a0 as *const u8).add(22)) as u32;
        let prod = ((b.wrapping_sub(1) & FIELD) * 0x4E2) & FIELD;
        let r = reg(1328);
        core::ptr::write_volatile(r, (core::ptr::read_volatile(r) & !FIELD) | prod);
        let v = core::ptr::read_volatile(reg(1328));
        let r = reg(1332);
        let next = (v + 0xC8) & FIELD;
        core::ptr::write_volatile(r, (core::ptr::read_volatile(r) & !FIELD) | next);
        set_bit(1416, 0x02);
        set_bit(1368, 0x02);
        set_bit(1372, 0x01);
        core::ptr::write_volatile((BASE as *mut u8).add(1310), 1);
        core::ptr::write_volatile((BASE as *mut u8).add(1311), 1);
        a0
    }
}
