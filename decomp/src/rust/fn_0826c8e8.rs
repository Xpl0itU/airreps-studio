//! S865 stock function at 0x0826c8e8 — Rust port (Task IR),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ
//! readability rewrite in `src/app/0826/app_fn_0826c8e8.c`.
//!
//! Naming: no descriptive entry name — the function's
//! domain role is not legible from its source (an earlier
//! descriptive name rested on a misread source and was
//! withdrawn; see RESULTS-IR §5).
//!
//! What it does (traced from the body): after a setup
//! callee forwarded all four arguments and a reporting
//! callee, it reads the mode word at 0x1424142C. Mode 2
//! takes the main path only when the packet's first
//! halfword is 0x0C03; other modes take it when the mode
//! word is nonzero. Off the main path, the packet halfword
//! goes to a log callee and its result is forwarded to a
//! close callee, whose result is returned. On the main
//! path it builds a 20-byte local block (volatile-zeroed):
//! the four arguments as words at +0..+12, the packet's
//! first two bytes combined as a halfword over +8, the
//! byte at packet + 2 at +10, and the packet address + 3
//! as an unaligned word at +11 (plain stores, as in the C;
//! the word is stored by byte reconstruction per the v2
//! standard); a worker callee runs on block + 8 and its
//! result is forwarded to the close callee and returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[no_mangle]
pub extern "C" fn fn_0826c8e8(pkt: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    unsafe {
        ext_082832d0(pkt, word1, word2, word3);
        ext_081fc2e4(0x0830F7B1, 0x06042624, 0, word3);
    }
    let mode = read_word(0x1424142C);
    let main_path = if mode == 2 {
        read_halfword(pkt) == 0x0C03
    } else {
        mode != 0
    };
    if !main_path {
        let head = read_halfword(pkt) as u32;
        let logged = unsafe { ext_081fc33c(0x0830F7B1, 0x060425DF, 2, head) };
        // OZ P1-L5B fix (ASM-AUDIT-P1K4 §4.2): stock makes
        // the final call by BL + return; the tail
        // expression compiled to a sibling call. Bind the
        // result and take a volatile post-call reload
        // (P1-H form).
        let res = unsafe { ext_082832ec(logged, 0x060425DF, 2, head) };
        let _ = read_word(0x1424142C);
        return res;
    }
    let byte1 = read_byte(pkt.wrapping_add(1));
    let byte0 = read_byte(pkt);
    let byte2 = read_byte(pkt.wrapping_add(2));
    let combined = byte0 | (byte1 << 8);
    let tail_ptr = pkt.wrapping_add(3);
    // The C's 20-byte local block.
    let mut abuf = core::mem::MaybeUninit::<[u32; 5]>::uninit();
    let buf_ptr = abuf.as_mut_ptr() as *mut u8;
    // MS2 dead-work removal (LX §3.4 precedent): the
    // C's word stores at +8 (word2) and +12 (word3) are
    // fully overwritten below before the block's
    // address escapes to a callee, and the zeroing is
    // observable only at +15..+19, the bytes no later
    // store touches. The final block contents are the
    // C's, byte for byte.
    unsafe {
        core::ptr::write(buf_ptr as *mut u32, pkt);
        core::ptr::write(buf_ptr.add(4) as *mut u32, word1);
        core::ptr::write(buf_ptr.add(8) as *mut u16, combined as u16);
        core::ptr::write(buf_ptr.add(10), byte2 as u8);
        core::ptr::write_unaligned(buf_ptr.add(11) as *mut u32, tail_ptr);
        core::ptr::write_unaligned(buf_ptr.add(15) as *mut u32, 0);
        core::ptr::write(buf_ptr.add(19), 0u8);
    }
    let buf_addr = buf_ptr as u32;
    let produced = unsafe { ext_0826bfb0(buf_addr.wrapping_add(8), 0, 0, byte2) };
    // OZ P1-L5B fix (ASM-AUDIT-P1K4 §4.2): same P1-H form
    // on the main path's final call.
    let res = unsafe { ext_082832ec(produced, 0, 0, byte2) };
    let _ = read_word(0x1424142C);
    res
}
