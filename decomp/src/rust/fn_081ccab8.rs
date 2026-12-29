//! S865 stock function at 0x081ccab8 — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081ccab8.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — one-time registration per channel group: passes the frame slot at +1012 to ext_08309fb0, then, per group (a0 <= 7: flag byte at 0x142092D1, code 1, name 0x081CC8E1; a0-8 <= 3: flag byte at 0x142092D3, code 2, name 0x081CC875; else flag byte at 0x142092CF, code 9, name 0x081CC815), when the flag byte is zero it registers via ext_081cc4e8 and ext_081cc444 and sets the flag byte; finally reports through ext_0830a390 with the re-read frame slot and the register state the taken path left. The frame address escapes to ext_08309fb0, so the frame is materialised exactly as in the C.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_frame_word, write_byte, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cc444(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cc4e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309fb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a390(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ccab8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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
    write_frame_word(bp, 1008, a0);
    write_frame_word(bp, 1012, a1);
    write_frame_word(bp, 1016, 0);
    write_frame_word(bp, 1020, 0);
    unsafe { ext_08309fb0((bp as u32) + 1012, a1, a2, a3) };
    let mut r1 = a1;
    let mut r3 = a3;
    if a0 <= 7 {
        let flag_addr = 0x142092D1u32;
        r3 = read_byte(flag_addr);
        if r3 == 0 {
            r1 = 0x081CC8E1;
            unsafe { ext_081cc4e8(1, r1, a2, r3) };
            unsafe { ext_081cc444(1, r1, a2, r3) };
            r3 = 1;
            write_byte(flag_addr, 1);
        }
    } else if a0.wrapping_sub(8) <= 3 {
        let flag_addr = 0x142092D3u32;
        r3 = read_byte(flag_addr);
        if r3 == 0 {
            r1 = 0x081CC875;
            unsafe { ext_081cc4e8(2, r1, a2, r3) };
            unsafe { ext_081cc444(2, r1, a2, r3) };
            r3 = 1;
            write_byte(flag_addr, 1);
        }
    } else {
        let flag_addr = 0x142092CFu32;
        r3 = read_byte(flag_addr);
        if r3 == 0 {
            r1 = 0x081CC815;
            unsafe { ext_081cc4e8(9, r1, a2, r3) };
            unsafe { ext_081cc444(9, r1, a2, r3) };
            r3 = 1;
            write_byte(flag_addr, 1);
        }
    }
    let slot = read_frame_word(bp, 1012);
    unsafe { ext_0830a390(slot, r1, a2, r3) }
}
