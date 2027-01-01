//! S865 stock function at 0x082d5f30 — Rust port (Task IR3),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
//! readability rewrite in `src/app/082d/app_fn_082d5f30.c`.
//!
//! What it does (traced from the body): walks a chain from
//! the head word at 0x0402445C + 32 (node1 = head[28],
//! node2 = node1[4], value = node2[4]) and returns the
//! head. If value is nonzero and differs from node1[252],
//! it forwards value to a callee and clears node2'[4]
//! (chain reloaded after the call, as in the C). It then
//! reads a hardware halfword at 0xB0010000 + 1544: if none
//! of the 0x6004 bits are set, one callee runs with the
//! original slots; otherwise a probe callee runs and, on
//! nonzero, a reset callee, and the final callee's second
//! and third slots become 0 and 0x6004. A final callee
//! always runs with (head, slot1, slot2, halfword).
//! Arguments 0, 2 and 3 are unused; argument 1 is the
//! forwarded slot.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide as read_halfword, read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082d5efc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308f30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083091d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309320(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309970(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[no_mangle]
pub extern "C" fn fn_082d5f30(_unused0: u32, slot: u32, _unused2: u32, _unused3: u32) -> u32 {
    let head = read_word(0x0402445C + 32);
    let node1 = read_word(head.wrapping_add(28));
    let node2 = read_word(node1.wrapping_add(4));
    let value = read_word(node2.wrapping_add(4));
    if value != 0 {
        let tail = read_word(node1.wrapping_add(252));
        if tail != value {
            unsafe { ext_08309150(value, slot, node2, tail) };
            // Chain reloaded after the call, as in the C.
            let again1 = read_word(head.wrapping_add(28));
            let again2 = read_word(again1.wrapping_add(4));
            write_word(again2.wrapping_add(4), 0);
        }
    }
    let hw = read_halfword(0xB0010000 + 1544);
    let mut slot1 = slot;
    let mut slot2 = node2;
    if (0x6004 & hw) == 0 {
        unsafe { ext_08309970(head, slot, node2, hw) };
    } else {
        slot2 = 0x6004;
        let probe = unsafe {
            let again = read_word(head.wrapping_add(28));
            ext_08309320(again, slot, 0x6004, hw)
        };
        if probe != 0 {
            let again = read_word(head.wrapping_add(28));
            unsafe { ext_08308f30(again, 0, 0x6004, hw) };
            slot1 = 0;
        }
    }
    unsafe { ext_083091d0(head, slot1, slot2, hw) };
    // OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.3): stock's main
    // exit tail-calls the finaliser 0x82d5efc with r0 =
    // head and r1/r2/r3 = the closing call's arguments;
    // the port returned head. The finaliser reads r0.
    unsafe { ext_082d5efc(head, slot1, slot2, hw) }
}
