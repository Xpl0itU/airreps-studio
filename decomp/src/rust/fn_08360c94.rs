//! S865 stock function at 0x08360c94 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_08360c94.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, its three initial stores are the C's
//! plain stores in one scoped block, frame slots then
//! go through the shared JD frame helpers, the
//! remaining accesses through the shared JD helpers
//! (every re-read the C makes is a re-read here), each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR7
//! / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! descriptor at the third argument supplies a word at
//! +64 and halfwords at +68/+54; the word is staged
//! through the frame slot the callee receives, a signed
//! test on (the word at the second argument minus that
//! word) << 4 selects whether the halfword at the first
//! argument +16 takes the descriptor's +10 halfword
//! through a pointer at +32, incremented, with the
//! staged word adjusted by the +54 halfword << 2 under
//! a high-nibble mask; the callee's return is then
//! range-split three ways into quotient/remainder byte
//! fields packed at the first argument +0/+1 with exact
//! masks; the +54 halfword and the pointed-to record's
//! word and bytes +4/+5/+6 are copied to the first
//! argument +2/+9/+13/+14/+15; the mode byte at +40
//! picks the final callee's second argument, in mode 2
//! through a signed test on the halfword difference
//! << 16; a flag bit at +8 is set last), but the
//! descriptor's semantics are not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_halfword, read_halfword_wide, read_word, write_byte, write_frame_halfword,
    write_frame_word, write_halfword, write_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e764(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08360c94(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let base = frame as u32;
    // Plain frame stores (plain in the C), in its order.
    unsafe {
        core::ptr::write(frame.add(1000) as *mut u32, a0);
        core::ptr::write(frame.add(1004) as *mut u32, a1);
        core::ptr::write(frame.add(1008) as *mut u32, a2);
    }
    let w64 = read_word(a2 + 64);
    write_frame_halfword(frame, 1004, read_halfword(a2 + 68));
    write_frame_word(frame, 1000, w64);
    let p32 = read_word(a2 + 32);
    let h10 = read_halfword_wide(p32 + 10);
    let diff = read_word(a1).wrapping_sub(w64);
    let v2: u32;
    let v3: u32;
    if ((diff << 4) as i32) >= 0 {
        let nb = h10 + 1;
        write_halfword(a0 + 16, nb as u16);
        let h54 = read_halfword_wide(a2 + 54);
        v3 = (w64 + (h54 << 2)) & !0xF0000000;
        write_frame_word(frame, 1000, v3);
        v2 = h54;
    } else {
        write_halfword(a0 + 16, h10 as u16);
        v2 = h10;
        v3 = w64;
    }
    let e = unsafe { ext_0835e764(a1, base + 1000, v2, v3) };
    if e > 0x0003BFC3 {
        if e > 0x004AFED4 {
            write_byte(a0, 0);
            let b = read_byte(a0 + 1) & !0x1F;
            write_byte(a0 + 1, b as u8);
        } else {
            let rem = e - 0x00258000 * (e / 0x00258000);
            let q8 = rem / 0x0000012C;
            write_byte(a0, q8 as u8);
            let byte1 = (((q8 >> 8) & 0x1F) | 0x20) | (((e > 0x00258000) as u32) << 6);
            let b = read_byte(a0 + 1) & !0x7F;
            write_byte(a0 + 1, (byte1 | b) as u8);
        }
    } else {
        let b1 = read_byte(a0 + 1) & 0xC0;
        let q = e / 0x1E;
        write_byte(a0, q as u8);
        write_byte(a0 + 1, (((q >> 8) & 0x1F) | b1) as u8);
    }
    write_halfword(a0 + 2, read_halfword(a2 + 54));
    write_word(a0 + 9, read_word(read_word(a2 + 32)));
    write_byte(a0 + 13, read_byte(read_word(a2 + 32) + 4) as u8);
    write_byte(a0 + 14, read_byte(read_word(a2 + 32) + 5) as u8);
    write_byte(a0 + 15, read_byte(read_word(a2 + 32) + 6) as u8);
    let mode = read_byte(a2 + 40);
    let res = if mode == 2 {
        let d = read_halfword_wide(a0 + 16).wrapping_sub(read_halfword_wide(a2 + 46));
        let dsh = d << 16;
        if (dsh as i32) >= 0 {
            unsafe { ext_08342ba0(a0 + 4, a2 + 0x29, 5, dsh) }
        } else {
            unsafe { ext_08342ba0(a0 + 4, read_word(a2 + 32) + 0xC, 5, dsh) }
        }
    } else {
        unsafe { ext_08342ba0(a0 + 4, read_word(a2 + 32) + 0xC, 5, mode) }
    };
    let b8 = read_byte(a0 + 8);
    write_byte(a0 + 8, ((b8 & !0xE0) | ((1 << 5) & 0xE0)) as u8);
    res
}
