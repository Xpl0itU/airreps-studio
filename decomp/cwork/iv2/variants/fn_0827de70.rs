//! S865 stock function at 0x0827de70 — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ2
//! readability rewrite in `src/app/0827/app_fn_0827de70.c`.
//!
//! What it does (traced from the body): a fixed setup
//! sequence over the caller's object. Two callees run with
//! all four arguments; a third runs four times over the
//! sub-objects at object + 0x24/+0x28 (second slot 0) and
//! +0x2C/+0x30 (second slot 1). Three guarded blocks then
//! follow the words at object + 60, +52 and +56: each
//! nonzero word triggers a reporting callee (word − 0x1C,
//! with tags 0x65B/0x65F/0x663) and replaces the tracked
//! fourth argument (the C rewrite's r3 flow, tracked here
//! as tracked_tail) with that tag. A final callee runs on
//! object + 0x24 with the tracked tail, bit 0x4000 of the
//! halfword at object + 20 is cleared, and the final
//! callee's result is returned.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827cfdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827d050(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827de4c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

#[inline(always)]
fn write_halfword(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

// One guarded reporting block: when the word at
// obj + offset is nonzero, run the reporting callee with
// the block's first slot and tag, and return the tag as
// the new tracked tail; otherwise return the tail
// unchanged.
#[inline(always)]
fn guarded_report(obj: u32, offset: u32, first_slot: u32, tag: u32, tail: u32) -> u32 {
    let word = read_word(obj.wrapping_add(offset));
    if word == 0 {
        return tail;
    }
    unsafe { ext_082824b0(first_slot, word.wrapping_sub(0x1C), 0x0832CD8E, tag) };
    tag
}

#[no_mangle]
pub extern "C" fn fn_0827de70(obj: u32, word1: u32, word2: u32, ctx: u32) -> u32 {
    // The setup sequence: one scoped block for the call
    // group, in the C's order.
    unsafe {
        ext_0827cfdc(obj, word1, word2, ctx);
        ext_0827d050(obj, word1, word2, ctx);
        ext_0827de4c(obj.wrapping_add(0x24), 0, word2, ctx);
        ext_0827de4c(obj.wrapping_add(0x28), 0, word2, ctx);
        ext_0827de4c(obj.wrapping_add(0x2C), 1, word2, ctx);
        ext_0827de4c(obj.wrapping_add(0x30), 1, word2, ctx);
    }
    // The tracked fourth argument the three guarded blocks
    // may replace, as the C rewrite tracks it.
    let mut tracked_tail = ctx;
    tracked_tail = guarded_report(obj, 60, 1, 0x65B, tracked_tail);
    tracked_tail = guarded_report(obj, 52, 0, 0x65F, tracked_tail);
    tracked_tail = guarded_report(obj, 56, 0, 0x663, tracked_tail);
    let produced = unsafe { ext_082665c0(obj.wrapping_add(0x24), 0, 0x38, tracked_tail) };
    let half = read_halfword(obj.wrapping_add(20));
    write_halfword(obj.wrapping_add(20), half & !0x4000u16);
    produced
}
