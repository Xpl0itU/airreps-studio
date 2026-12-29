//! S865 stock function at 0x081cc4e8 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc4e8.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — registers a handler-style entry: rejects (returns ~1) when the low byte of a0 exceeds 0x24 or a1 is zero; otherwise passes the frame slot at +1004 to ext_08309fb0, sets the NVIC-style bit for a0 at index (a0>>5)+0x60, stores a1 into the table at 0x1420905C + (a0<<2), reports through ext_0830a390 with the re-read frame slot, and returns 0. The frame address escapes to the first callee, so the frame is materialised exactly as in the C.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsr, read_frame_word, write_frame_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309fb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a390(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const NVIC_BASE: u32 = 0xE000E100;
const TABLE: u32 = 0x1420905C;

#[no_mangle]
pub extern "C" fn fn_081cc4e8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte local frame, its first 1024
    // bytes zeroed by the chain-honest volatile loop.
    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    write_frame_word(bp, 1000, a0);
    write_frame_word(bp, 1004, a1);
    write_frame_word(bp, 1008, 0);
    write_frame_word(bp, 1012, 0);
    write_frame_word(bp, 1016, 0);
    write_frame_word(bp, 1020, 0);
    let low = a0 & 0xFF;
    if low > 0x24 || a1 == 0 {
        return !1u32;
    }
    unsafe { ext_08309fb0((bp as u32) + 1004, a1, a2, a3) };
    let index = arm_lsr(a0, 5).wrapping_add(0x60);
    let bit = 1u32 << (low & 0x1F);
    write_word(NVIC_BASE + (index << 2), bit);
    let slot = read_frame_word(bp, 1004);
    write_word(TABLE + (a0 << 2), a1);
    unsafe { ext_0830a390(slot, a1, NVIC_BASE, TABLE) };
    0
}
