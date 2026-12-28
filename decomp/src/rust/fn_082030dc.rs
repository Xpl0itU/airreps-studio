//! S865 stock function at 0x082030dc — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_082030dc.c`. Written to the Task
//! IX idiom standard v2: the fixed block at 0x14232034
//! is read and written through the shared JD volatile
//! helpers, the bit-test mask is the shared JD arm_lsl
//! value form (the render's sh_lsl(1, a0), as the
//! rewrite's header states; its carry cell is never
//! read here), each fixed FFI call in its own unsafe
//! block, and the two indirect calls go through
//! function pointers formed by transmute from the
//! loaded words (the call_table_handlers__0821fd24
//! precedent), each in its own unsafe block. Control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! list head's first word is masked by the
//! argument-named bit; an unset bit on a live head
//! reports and returns !0; otherwise the block is reset
//! and the head's handler chain is invoked indirectly,
//! a fresh table head is installed from the argument,
//! and the new head's +4 handler is invoked), but the
//! list's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, read_byte, read_word, write_byte, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082030b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const G: u32 = 0x14232034;

type Handler = extern "C" fn(u32, u32, u32, u32) -> u32;

#[no_mangle]
pub extern "C" fn fn_082030dc(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let head = read_word(G);
    let mut take = true;
    let mut w = 0u32;
    let mut mask = 0u32;
    if head != 0 {
        w = read_word(head);
        mask = arm_lsl(1, a0);
        take = (mask & w) != 0;
    }
    if head != 0 && !take {
        let t = unsafe { ext_082030b8(a0, a1, w, mask) };
        unsafe { ext_08309260(0x08338C50, 0x06062B05, 2, t) };
        unsafe { ext_08267e20(0x06062B05 + 0x56, 0x06062B05, 0x17F, t) };
        return 0xFFFFFFFF;
    }
    let b4 = read_byte(G + 4);
    let mut cur = a0;
    let mut a3v = 0xFFu32;
    if b4 != 0xFF {
        cur = unsafe { ext_08309260(0x08338C50, 0x06062BEB, 2, a0) };
        a3v = a0;
    }
    let p = read_word(G);
    write_word(G + 8, 0);
    write_word(G + 12, 0);
    write_byte(G + 4, 0xFF);
    let mut res5 = 0xFFu32;
    if p != 0 {
        res5 = unsafe { ext_082030b8(cur, p, 0, a3v) };
        let func = read_word(p + 8);
        if func != 0 {
            let handler: Handler = unsafe { core::mem::transmute(func) };
            unsafe { handler(res5, 0, 0, func) };
        }
    }
    let tbl = 0x0830FDD8 + ((a0 + (a0 << 1)) << 3);
    write_word(G, tbl);
    unsafe { ext_08309260(0x08338C50, 0x06062C44, 3, res5) };
    let q = read_word(G);
    let func2 = read_word(q + 4);
    let handler2: Handler = unsafe { core::mem::transmute(func2) };
    unsafe { handler2(res5, 0, 0, func2) };
    0
}
