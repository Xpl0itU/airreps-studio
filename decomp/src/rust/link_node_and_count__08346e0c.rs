//! S865 stock function at 0x08346e0c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0834/app_fn_08346e0c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers with named offsets, FFI calls in their own
//! scoped blocks, control flow in safe code).
//!
//! Understanding: full (mechanics) — links the node
//! at the first argument into the list owned by the
//! object the factory callee returns for the third
//! argument: the node is self-linked, spliced after
//! the object's current head, the object's counter
//! at +12 is incremented, a per-class counter in the
//! table at 0x04024B74 (indexed by the third
//! argument's low halfword, when ≤ 8) is incremented
//! and reported to the second callee, and the node's
//! fields at +16/+20 are stamped before returning
//! node + 0x18.

#![no_std]

extern "C" {
    fn ext_08345c6a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08345c7a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083661f8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Per-class counter table, indexed by class ≤ 8.
const COUNTERS: u32 = 0x04024B74;
// Field offsets: the node's link words and stamps,
// the object's head word and counter.
const NEXT_OFF_4: u32 = 4;
const LINK_OFF_8: u32 = 8;
const COUNTER_OFF_12: u32 = 12;
const STAMP_OFF_16: u32 = 16;
const STAMP_OFF_20: u32 = 20;

/// Volatile word read at a raw address (the node, the
/// list object and the counter table are raw memory of
/// unprovable extent).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn link_node_and_count__08346e0c(node: u32, fwd1: u32, class_word: u32, stamp: u32) -> u32 {
    // FFI call: the unsafe boundary.
    let obj = unsafe { ext_083661f8(class_word, fwd1, class_word, stamp) };
    let header = obj.wrapping_add(NEXT_OFF_4);
    write_u32(node.wrapping_add(LINK_OFF_8), 0);
    write_u32(node, node);
    write_u32(node.wrapping_add(NEXT_OFF_4), node);
    write_u32(node.wrapping_add(COUNTER_OFF_12), header);
    unsafe { ext_08345c6a(obj, fwd1, class_word, 0) };
    let counter = read_u32(obj.wrapping_add(COUNTER_OFF_12));
    write_u32(obj.wrapping_add(COUNTER_OFF_12), counter.wrapping_add(1));
    let head = read_u32(obj.wrapping_add(NEXT_OFF_4));
    write_u32(node, head);
    write_u32(node.wrapping_add(NEXT_OFF_4), header);
    write_u32(head.wrapping_add(NEXT_OFF_4), node);
    let class = class_word & 0xFFFF;
    write_u32(obj.wrapping_add(NEXT_OFF_4), node);
    let (mut report_arg1, mut report_arg2) = (fwd1, class_word);
    if class <= 8 {
        let slot = COUNTERS.wrapping_add(class << 2);
        let count = read_u32(slot).wrapping_add(1);
        write_u32(slot, count);
        report_arg1 = COUNTERS;
        report_arg2 = count;
    }
    let merged = class_word | (fwd1 << 16);
    unsafe { ext_08345c7a(obj, report_arg1, report_arg2, class) };
    write_u32(node.wrapping_add(STAMP_OFF_16), stamp);
    write_u32(node.wrapping_add(STAMP_OFF_20), merged);
    node.wrapping_add(0x18)
}
