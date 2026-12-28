//! S865 stock function at 0x0825a02c — Rust port (Task IR7)
//! of the Task IJ readability rewrite in
//! `src/app/0825/app_fn_0825a02c.c`. Written to the Task
//! IX idiom standard v2: the 22-byte local block is a
//! `MaybeUninit` buffer filled by the C's own copy
//! sequence (volatile word reads from the constant
//! block, plain word stores, per the fn_081e95cc
//! precedent) and only then used through
//! `assume_init_mut`; volatile byte reads go through
//! the shared JD helpers, each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! callee's result selects one of two paths that fill
//! the flag bytes at block offsets 9/10/14/15 from the
//! four bytes at the second argument: 1 when the tested
//! byte is nonzero, else 2, with one flag overwritten
//! by 4 when the middle callee does not return 2; the
//! byte at the second argument + 4 lands at offset 19,
//! offset 20 takes 1 when the byte at +5 is nonzero,
//! else 2 or 4 from the low bits of offsets 10|15, and
//! a final callee receives the block, length 0x16 and
//! that last value), but the block's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fe100(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08225ed0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08259ef4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The constant block the C copies into its frame.
const TEMPLATE: u32 = 0x0830ACB4;

#[no_mangle]
pub extern "C" fn fn_0825a02c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_08225ed0(a0, a1, a2, a3) };
    // The C's 22-byte local block, built by copying the
    // constant block at TEMPLATE: volatile word reads,
    // plain stores, in the C's order (two 8-byte steps,
    // then a word and a halfword). Every byte is written
    // before the buffer is read.
    let mut storage = core::mem::MaybeUninit::<[u8; 22]>::uninit();
    let base = storage.as_mut_ptr() as *mut u8;
    let mut lastw1 = 0u32;
    for i in 0..2usize {
        let s = TEMPLATE + (i as u32) * 8;
        let w0 = read_word(s);
        lastw1 = read_word(s + 4);
        unsafe {
            core::ptr::write(base.add(i * 8) as *mut u32, w0);
            core::ptr::write(base.add(i * 8 + 4) as *mut u32, lastw1);
        }
    }
    let tailw = read_word(TEMPLATE + 16);
    unsafe {
        core::ptr::write(base.add(16) as *mut u32, tailw);
        core::ptr::write(base.add(20) as *mut u16, read_halfword(TEMPLATE + 20));
    }
    let buf = unsafe { storage.assume_init_mut() };
    let b0 = read_byte(a1);
    let b1 = read_byte(a1 + 1);
    let b2 = read_byte(a1 + 2);
    let b3 = read_byte(a1 + 3);
    if v == 1 {
        buf[9] = b0 as u8;
        buf[14] = b2 as u8;
        let f1 = if b1 != 0 { 1 } else { 2 };
        let mut f2 = if b3 != 0 { 1 } else { 2 };
        buf[10] = f1 as u8;
        let r = unsafe { ext_081fe100(tailw, f1, b2, b3) };
        if r != 2 {
            f2 = 4;
        }
        buf[15] = f2 as u8;
    } else {
        let mut f2 = if b3 != 0 { 1 } else { 2 };
        buf[9] = b2 as u8;
        let r = unsafe { ext_081fe100(tailw, lastw1, b2, b3) };
        buf[14] = b0 as u8;
        if r != 2 {
            f2 = 4;
        }
        let f3 = if b1 != 0 { 1 } else { 2 };
        buf[10] = f2 as u8;
        buf[15] = f3 as u8;
    }
    buf[19] = read_byte(a1 + 4) as u8;
    let b5 = read_byte(a1 + 5);
    let last = if b5 != 0 {
        1
    } else {
        let x = (buf[10] | buf[15]) as u32;
        if (x & 1) != 0 { 2 } else { 4 }
    };
    buf[20] = last as u8;
    unsafe { ext_08259ef4(a0, base as u32, 0x16, last) }
}
