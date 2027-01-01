//! S865 stock function at 0x082b54c4 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/082b/app_fn_082b54c4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a sibling of append_byte_fill_tail_fields__0829bda2
//! over the same globals block: a callee pass over the
//! length-prefixed buffer at the second argument, the
//! marker byte 0x14 at its current end, then four
//! halfwords copied from the record reached through the
//! globals word at 0x14242404 + 296 — the source pointer
//! reloaded before each copy, exactly as the C renders
//! it), but what the record carries is not established, so
//! the entry keeps its fn_ name. Returns the second
//! argument.

#![no_std]

extern "C" {
    fn ext_082cf634(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block base.
const G: u32 = 0x14242404;
/// Offset of the source-pointer word in the globals
/// block; it is reloaded before every copy.
const SRC_PTR_OFF: u32 = 296;

/// Volatile word read at a raw address (the globals
/// block and the caller buffer are raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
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
pub extern "C" fn fn_082b54c4(fwd0: u32, buffer: u32, _unused2: u32, _unused3: u32) -> u32 {
    let globals = read_u32(G);
    unsafe { ext_082cf634(fwd0, 0, 9, buffer) };
    let length = read_u16(buffer) as u32;
    write_u8(buffer.wrapping_add(length), 0x14);
    let dst = buffer.wrapping_add(length);
    // The source pointer is reloaded from the globals
    // block before each copy, exactly as the C renders
    // it.
    let mut last = 0u32;
    for k in 0..4u32 {
        let src = read_u32(globals.wrapping_add(SRC_PTR_OFF));
        let value = read_u16(src.wrapping_add(2 + 2 * k));
        write_u16(dst.wrapping_add(1 + 2 * k), value);
        last = value as u32;
    }
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_082d11a0(buffer, 2, last, dst) }
}
