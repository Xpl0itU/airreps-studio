//! S865 stock function at 0x082de19c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082de19c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a one-shot build guarded by the flag byte at
//! 0x04025B98 + 224: an object is obtained from the
//! callee, its record at +12 is filled byte by byte from
//! the two register blocks at 0xB0010188 and 0xB0010190,
//! fields from the length-prefixed buffer at a0 and the
//! callee's result are published into the globals block,
//! and the flag is set last), but what the record or the
//! object represents is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08308bd0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309180(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block base.
const BASE: u32 = 0x04025B98;
/// First register block.
const BLK1: u32 = 0xB0010188;
/// Second register block.
const BLK2: u32 = 0xB0010190;

#[no_mangle]
pub extern "C" fn fn_082de19c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the globals
    // block, the register blocks and the caller buffer:
    // the unsafe boundary (fixed addresses, caller
    // buffer).
    unsafe {
        let ub = |p: u32| core::ptr::read_volatile(p as *const u8) as u32;
        let flag = ub(BASE.wrapping_add(224));
        if flag != 0 {
            return a0;
        }
        let end = (core::ptr::read_volatile(a0 as *const u16) as u32).wrapping_add(a0);
        let u = ext_08309180(0x40, a1, a2, a3);
        let rec = core::ptr::read_volatile(u.wrapping_add(12) as *const u32);
        // The C's byte-by-byte fills, in its order: six
        // bytes from BLK1 into rec + 6.., then five from
        // BLK2 into rec + 0.., with rec + 5 the constant 1.
        for i in 0..6u32 {
            core::ptr::write_volatile(
                rec.wrapping_add(6).wrapping_add(i) as *mut u8,
                ub(BLK1.wrapping_add(i)) as u8,
            );
        }
        for i in 0..5u32 {
            core::ptr::write_volatile(
                rec.wrapping_add(i) as *mut u8,
                ub(BLK2.wrapping_add(i)) as u8,
            );
        }
        core::ptr::write_volatile(rec.wrapping_add(5) as *mut u8, 1);
        core::ptr::write_volatile(BASE.wrapping_add(228) as *mut u32, u);
        core::ptr::write_volatile(
            BASE.wrapping_add(236) as *mut u32,
            core::ptr::read_volatile(end.wrapping_add(4) as *const u32),
        );
        let b1 = ub(end.wrapping_add(1));
        core::ptr::write_volatile(BASE.wrapping_add(225) as *mut u8, b1 as u8);
        let b4 = ub(BLK2.wrapping_add(4));
        let w = ext_08308bd0(ub(u), b4, b4, b1);
        core::ptr::write_volatile(
            BASE.wrapping_add(256) as *mut u16,
            core::ptr::read_volatile(end.wrapping_add(2) as *const u16),
        );
        core::ptr::write_volatile(
            BASE.wrapping_add(254) as *mut u16,
            core::ptr::read_volatile(end.wrapping_add(8) as *const u16),
        );
        core::ptr::write_volatile(BASE.wrapping_add(250) as *mut u16, flag as u16);
        core::ptr::write_volatile(BASE.wrapping_add(240) as *mut u32, w);
        core::ptr::write_volatile(BASE.wrapping_add(244) as *mut u32, w);
        core::ptr::write_volatile(BASE.wrapping_add(252) as *mut u16, flag as u16);
        let p = core::ptr::read_volatile(BASE.wrapping_add(228) as *const u32);
        core::ptr::write_volatile(p.wrapping_add(28) as *mut u8, 1);
        let p2 = core::ptr::read_volatile(BASE.wrapping_add(228) as *const u32);
        core::ptr::write_volatile(p2.wrapping_add(50) as *mut u16, flag as u16);
        let p3 = core::ptr::read_volatile(BASE.wrapping_add(228) as *const u32);
        core::ptr::write_volatile(p3.wrapping_add(24) as *mut u16, flag as u16);
        core::ptr::write_volatile(BASE.wrapping_add(224) as *mut u8, 1);
        w
    }
}
