//! S865 stock function at 0x082d4cc8 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d4cc8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (initialises the structure at 0x04297350: a callee
//! clears 0x3D0 bytes, two link pairs at +212/+216 and
//! +220/+224 are made self-referential, then six nodes at
//! a 0x2C stride are threaded into the list whose head
//! word is at +212 — each step writes the new node into
//! the previous head's +4 and re-reads the head word
//! exactly as the C does), but what the structure is is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Structure base.
const BASE: u32 = 0x04297350;
/// Structure offsets (mechanical): the head word, the
/// two self-referential link slots.
const HEAD_OFF_212: u32 = 212;
const LINK_OFF_216: u32 = 216;
const LINK2_OFF_220: u32 = 220;
const LINK2_OFF_224: u32 = 224;
/// Node geometry: the 0x2C stride, the +0x1C slot step,
/// and the pair written inside each node.
const NODE_STRIDE: u32 = 0x2C;
const SLOT_STEP: u32 = 0x1C;
const NODE_WORD_OFF_16: u32 = 16;
const NODE_WORD_OFF_20: u32 = 20;
const HEAD_LINK_OFF: u32 = 4;

/// Volatile word read from the structure at `off`.
#[inline(always)]
fn read_word_at(off: u32) -> u32 {
    unsafe { core::ptr::read_volatile(BASE.wrapping_add(off) as *const u32) }
}

/// Volatile word store into the structure at `off`.
#[inline(always)]
fn write_word_at(off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(BASE.wrapping_add(off) as *mut u32, value) }
}

/// Volatile word read at a raw address.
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
pub extern "C" fn fn_082d4cc8(_unused0: u32, _unused1: u32, _unused2: u32, fwd3: u32) -> u32 {
    unsafe { ext_082665c0(BASE, 0, 0x3D0, fwd3) };
    let link = BASE.wrapping_add(HEAD_OFF_212);
    write_word_at(HEAD_OFF_212, link);
    write_word_at(LINK_OFF_216, link);
    let link2 = BASE.wrapping_add(LINK2_OFF_220);
    write_word_at(LINK2_OFF_220, link2);
    write_word_at(LINK2_OFF_224, link2);
    let mut cursor = BASE;
    let mut counter = 7u32;
    loop {
        counter = counter.wrapping_sub(1) & 0xFF;
        let slot = cursor.wrapping_add(SLOT_STEP);
        if counter == 0 {
            break;
        }
        cursor = cursor.wrapping_add(NODE_STRIDE);
        write_u32(slot.wrapping_add(NODE_WORD_OFF_16), cursor);
        write_u32(slot.wrapping_add(NODE_WORD_OFF_20), cursor);
        let head = read_word_at(HEAD_OFF_212);
        write_u32(slot.wrapping_add(NODE_WORD_OFF_16), head);
        write_u32(slot.wrapping_add(NODE_WORD_OFF_20), link);
        write_u32(head.wrapping_add(HEAD_LINK_OFF), cursor);
        write_word_at(HEAD_OFF_212, cursor);
        cursor = slot;
    }
    BASE
}
