//! S865 stock function at 0x0820e3c4 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_0820e3c4.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (mode 2 sets bit 0 of the flag byte beside the
//! halfword state slot, modes 0/1 clear it; the
//! halfword is announced to the notify callee; on the
//! mode <= 2 path the value is zeroed, the halfword
//! re-read and announced again, and the final callee's
//! arguments and the stored-back halfword use the
//! possibly-zeroed value), but the state slot's meaning
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0821bc78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The halfword state slot and the flag byte beside it.
const STATE_HALF: u32 = 0x14232D00;
const FLAG_BYTE: u32 = 0x14232D02;

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile halfword write.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

/// One volatile byte read-modify-write setting bit 0.
#[inline(always)]
unsafe fn set_flag_bit(addr: u32) {
    let b = core::ptr::read_volatile(addr as *const u8);
    core::ptr::write_volatile(addr as *mut u8, b | 1);
}

/// One volatile byte read-modify-write clearing bit 0.
#[inline(always)]
unsafe fn clear_flag_bit(addr: u32) {
    let b = core::ptr::read_volatile(addr as *const u8);
    core::ptr::write_volatile(addr as *mut u8, b & !1);
}

#[no_mangle]
pub extern "C" fn fn_0820e3c4(mode: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if mode == 2 {
        unsafe { set_flag_bit(FLAG_BYTE) };
    } else if mode <= 1 {
        unsafe { clear_flag_bit(FLAG_BYTE) };
    }
    let h = unsafe { read_half(STATE_HALF) } as u32;
    unsafe { ext_08309260(0x08339484, 0x06071D94, 2, h) };
    let mut val = mode;
    let mut last = h;
    if mode <= 2 {
        val = 0;
        last = unsafe { read_half(STATE_HALF) } as u32;
        unsafe { ext_08309260(0x08339484, 0x06071DD7, 2, last) };
    }
    let t = unsafe { ext_0821bc78(1, val, 2, last) };
    unsafe { write_half(STATE_HALF, val as u16) };
    t
}
