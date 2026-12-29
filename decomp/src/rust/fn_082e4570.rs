//! S865 stock function at 0x082e4570 — Rust port (Task
//! IR9) of the Task IJ readability rewrite in
//! `src/app/082e/app_fn_082e4570.c`. Written to the Task
//! IX idiom standard v2: memory access through the
//! shared JD volatile helpers (frame accesses through
//! the frame helpers; the a3 +27 word store keeps the
//! C's access width), each FFI call in its own unsafe
//! block, control flow in safe code. The entry
//! divisions are the rewrite's own conditional
//! expressions (divisor zero yields zero), and the
//! repeated loads of the a2 +32 pointer are the
//! rewrite's fresh loads, kept in order. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a scale factor is derived from the second
//! argument's +128 word, combined with a halfword from
//! its +16 record and published at the fourth
//! argument's +16; a 48-byte working block is built in
//! the frame from the third argument's fields and
//! submitted through a chain of callees; the third
//! argument's +40 byte selects between two sources for
//! the value stored at its +50; trailing fields of the
//! fourth argument are filled from the third's record,
//! including a three-bit field merged into its +26
//! byte), but the record's meaning is not established,
//! so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_halfword_wide, read_word, write_byte, write_frame_halfword, write_frame_word,
    write_halfword, write_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309430(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309c90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309f80(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a240(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082e4570(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let w128 = read_word(a1 + 128);
    let x1 = if w128 >= 0x1E0 {
        1
    } else if w128 != 0 {
        0x1E0 / w128
    } else {
        0
    };
    let pp = read_word(a1 + 16);
    let h = read_halfword_wide(pp + 10);
    let sum = h.wrapping_add(x1);
    write_halfword(a3 + 16, sum as u16);
    // The C's 48-byte local frame, zeroed before use.
    let mut frame = core::mem::MaybeUninit::<[u8; 48]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(48) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let fbufaddr = bp as u32;
    unsafe { ext_08309430(a1, x1, fbufaddr + 16, sum) };
    let v = unsafe { ext_08309f80(a2 + 0x40, fbufaddr + 16, fbufaddr + 16, sum) };
    let h54 = read_halfword_wide(a2 + 54);
    let prod = h54.wrapping_mul(0x4E2);
    let q = if prod != 0 { v / prod } else { 0 };
    let mut q6 = (q.wrapping_add(1)) & 0xFFFF;
    let w64 = read_word(a2 + 64);
    write_frame_word(
        bp,
        32,
        (w64.wrapping_add(h54.wrapping_mul(q6) << 2)) & !0xF000_0000,
    );
    let h68 = read_halfword_wide(a2 + 68);
    write_frame_halfword(bp, 36, h68 as u16);
    let p32 = read_word(a2 + 32);
    write_frame_word(bp, 40, read_word(p32 + 24));
    let h20 = read_halfword_wide(p32 + 20);
    write_frame_halfword(bp, 44, h20 as u16);
    unsafe { ext_0830a240(fbufaddr + 32, fbufaddr + 40, fbufaddr + 24, h20) };
    let saved9 = unsafe { ext_08309f80(fbufaddr + 16, fbufaddr + 24, fbufaddr + 24, h20) };
    unsafe { ext_08309c90(saved9, a3 + 0x12, fbufaddr + 24, h20) };
    write_halfword(a3 + 20, h54 as u16);
    let p32b = read_word(a2 + 32);
    write_word(a3 + 27, read_word(p32b));
    let p32c = read_word(a2 + 32);
    write_byte(a3 + 31, read_byte(p32c + 4) as u8);
    let p32d = read_word(a2 + 32);
    write_byte(a3 + 32, read_byte(p32d + 5) as u8);
    let p32e = read_word(a2 + 32);
    write_byte(a3 + 33, read_byte(p32e + 6) as u8);
    let b40 = read_byte(a2 + 40);
    let t3 = if b40 == 2 {
        unsafe { ext_08309de0(a3 + 0x16, a2 + 0x29, 5, b40) };
        let h46 = read_halfword_wide(a2 + 46);
        h46.wrapping_add(0xA)
    } else {
        let p32f = read_word(a2 + 32);
        unsafe { ext_08309de0(a3 + 0x16, p32f + 0xC, 5, b40) };
        let p32g = read_word(a2 + 32);
        read_halfword_wide(p32g + 10).wrapping_add(q6)
    };
    write_halfword(a2 + 50, t3 as u16);
    let h37 = read_halfword_wide(a3 + 37);
    if h37 != 0 {
        write_byte(a2 + 48, 1);
    }
    write_frame_word(bp, 8, saved9);
    let p32h = read_word(a2 + 32);
    write_frame_word(bp, 4, read_halfword_wide(p32h + 10));
    let h50 = read_halfword_wide(a2 + 50);
    write_frame_word(bp, 0, h50);
    unsafe { ext_081fd344(1, 0x060D2171, 4, read_byte(a2 + 48)) };
    let b40b = read_byte(a2 + 40);
    let b26 = read_byte(a3 + 26);
    write_frame_word(bp, 4, b40b);
    write_frame_word(bp, 0, read_word(a3 + 22));
    let last = unsafe { ext_081fd344(1, 0x060D21D0, 3, b26 & 0x1F) };
    let p168 = read_word(a0 + 168);
    let b26b = read_byte(a3 + 26);
    let bb = read_byte(p168 + 32) >> 5;
    write_byte(a3 + 26, ((b26b & !0xE0) | ((bb << 5) & 0xE0)) as u8);
    let p32i = read_word(a2 + 32);
    q6 = q6.wrapping_add(read_halfword_wide(p32i + 10));
    write_halfword(a3 + 34, q6 as u16);
    last
}
