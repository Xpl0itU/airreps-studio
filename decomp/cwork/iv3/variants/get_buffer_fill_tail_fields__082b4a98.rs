//! S865 stock function at 0x082b4a98 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/get_buffer_fill_tail_fields__082b4a98.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json). Rewritten to idiom standard
//! v2 under Task IV3 (scoped volatile helpers, control
//! flow in safe code).
//!
//! Understanding: full (mechanics) — obtains a buffer
//! from the allocator callee, computes its tail at
//! base + 2 + leading halfword, and fills the tail
//! fields from the caller's struct: the second
//! argument's byte at +1, the halfword reached by
//! double indirection through the struct's +424 word
//! at +2, and the struct's bytes at +273/+274 at
//! +4/+5, then forwards through the submit callee.

#![no_std]

extern "C" {
    fn ext_082abf16(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082af3ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Caller-struct field offsets (sparse layout, so the
// offsets survive as named constants per v2 §3).
const OBJ_WORD_424: u32 = 424;
const OBJ_BYTE_273: u32 = 273;
const OBJ_BYTE_274: u32 = 274;
// Tail field offsets.
const TAIL_BYTE_1: u32 = 1;
const TAIL_HALF_2: u32 = 2;
const TAIL_BYTE_4: u32 = 4;
const TAIL_BYTE_5: u32 = 5;

/// Volatile halfword read at a raw address (the
/// obtained buffer and the caller's struct are raw
/// addresses of unprovable extent).
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn get_buffer_fill_tail_fields__082b4a98(
    obj: u32,
    tail_byte: u32,
    ctx2: u32,
    ctx3: u32,
) -> u32 {
    let buf = unsafe { ext_082abf16(6, 0x0C, ctx2, ctx3) };
    if buf == 0 {
        return 0;
    }
    let len = read_u16(buf) as u32;
    let tail = buf + 2 + len;
    write_u8(tail + TAIL_BYTE_1, tail_byte as u8);
    let inner = read_u32(obj + OBJ_WORD_424);
    let value = read_u16(inner as u32);
    write_u16(tail + TAIL_HALF_2, value);
    let b273 = read_u8(obj + OBJ_BYTE_273);
    write_u8(tail + TAIL_BYTE_4, b273);
    let b274 = read_u8(obj + OBJ_BYTE_274);
    write_u8(tail + TAIL_BYTE_5, b274);
    unsafe { ext_082af3ec(buf, obj, b274 as u32, tail) };
    1
}
