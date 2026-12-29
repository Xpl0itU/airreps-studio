//! S865 stock function at 0x08239dc0 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_08239dc0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (guarded by the object at the first argument existing
//! and its byte at +25 equalling 3: fields are copied from
//! the object reached through the pointer at +28 into the
//! first object's slots at +44/+48; when the flag byte at
//! +24 is set the word at +68 lands at +84 directly,
//! otherwise a clamped range starting at the word at +92
//! with length the unsigned minimum of the +68 word and
//! the word at +80 is handed to the callee and the +80
//! word is reduced by the taken length), but what the
//! objects or the range represent is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_083056c4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Field offsets in the first object (mechanical: the
/// layout is the C's, roles beyond the traced mechanics
/// are not established).
const SELF_FLAG_BYTE_OFF: u32 = 24;
const SELF_TAG_BYTE_OFF: u32 = 25;
const SELF_LINK_PTR_OFF: u32 = 28;
const SELF_BYTE_OFF_44: u32 = 44;
const SELF_WORD_OFF_48: u32 = 48;
const SELF_LENGTH_WORD_OFF: u32 = 80;
const SELF_WORD_OFF_84: u32 = 84;
const SELF_START_WORD_OFF: u32 = 92;
/// Field offsets in the linked object.
const LINK_BYTE_OFF_58: u32 = 58;
const LINK_WORD_OFF_60: u32 = 60;
const LINK_WORD_OFF_68: u32 = 68;

/// Volatile byte read at a raw address (the caller
/// objects are raw memory of unprovable extent).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_08239dc0(object: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    if object == 0 {
        return 0xFFFFFFFF;
    }
    if read_u8(object.wrapping_add(SELF_TAG_BYTE_OFF)) != 3 {
        return 0xFFFFFFFF;
    }
    let linked = read_u32(object.wrapping_add(SELF_LINK_PTR_OFF));
    let flag = read_u8(object.wrapping_add(SELF_FLAG_BYTE_OFF));
    let byte_at_58 = read_u8(linked.wrapping_add(LINK_BYTE_OFF_58));
    let word_at_68 = read_u32(linked.wrapping_add(LINK_WORD_OFF_68));
    write_u8(object.wrapping_add(SELF_BYTE_OFF_44), byte_at_58 as u8);
    let word_at_60 = read_u32(linked.wrapping_add(LINK_WORD_OFF_60));
    write_u32(object.wrapping_add(SELF_WORD_OFF_48), word_at_60);
    if flag != 0 {
        write_u32(object.wrapping_add(SELF_WORD_OFF_84), word_at_68);
        return 0;
    }
    let length = read_u32(object.wrapping_add(SELF_LENGTH_WORD_OFF));
    let start = read_u32(object.wrapping_add(SELF_START_WORD_OFF));
    let take = word_at_68.min(length); // MS-G restatement of the if/else min
    unsafe {
        ext_083056c4(
            start,
            start.wrapping_add(take),
            length.wrapping_sub(take),
            word_at_60,
        )
    };
    let current = read_u32(object.wrapping_add(SELF_LENGTH_WORD_OFF));
    write_u32(
        object.wrapping_add(SELF_LENGTH_WORD_OFF),
        current.wrapping_sub(take),
    );
    0
}
