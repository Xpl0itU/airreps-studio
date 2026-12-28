//! S865 stock function at 0x082aeae2 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082aeae2.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers with named offsets, FFI calls in their own
//! scoped blocks, control flow in safe code).
//!
//! Understanding: full (mechanics) — resolves a
//! record through the lookup callee, reads its mode
//! bytes at +158/+159 to pick a mode and argument for
//! the buffer callee, then appends a tagged tail at
//! the returned buffer's length-prefixed end: tag
//! 0x11 with two payload bytes when the mode byte's
//! 4-bit is set (re-read after the call), else tag
//! 0x0D with one payload byte, and submits the buffer.

#![no_std]

extern "C" {
    fn ext_082cf5e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The record's mode bytes.
const MODE_OFF_158: u32 = 158;
const FLAGS_OFF_159: u32 = 159;

/// Volatile byte read at a raw address (the resolved
/// record's mode bytes, read through the C's volatile
/// discipline — including the re-read after the buffer
/// call, as in the C).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address (the
/// buffer's length prefix).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn append_tag_and_submit__082aeae2(lookup_key: u32, payload_first: u32, payload_second: u32, fwd3: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    let rec = unsafe { ext_082d0ab0(lookup_key, payload_first, payload_second, fwd3) };
    let mode_byte = read_u8(rec.wrapping_add(MODE_OFF_158));
    let mut mode = 2u32;
    let mut extra = 0u32;
    if mode_byte != 0 {
        let flags = read_u8(rec.wrapping_add(FLAGS_OFF_159));
        extra = flags;
        if (flags & 4) != 0 {
            mode = 3;
        }
    }
    let buf = unsafe { ext_082cf5e8(lookup_key, fwd3, mode, extra) };
    if buf == 0 {
        return 0;
    }
    let len = read_u16(buf);
    let end = buf.wrapping_add(len);
    // The mode bytes are re-read here, as in the C:
    // the buffer callee may have changed them.
    let full = if read_u8(rec.wrapping_add(MODE_OFF_158)) != 0 {
        (read_u8(rec.wrapping_add(FLAGS_OFF_159)) & 4) != 0
    } else {
        false
    };
    let tag = if full {
        write_u8(end, 0x11);
        write_u8(end.wrapping_add(1), payload_first as u8);
        write_u8(end.wrapping_add(2), payload_second as u8);
        0x11
    } else {
        write_u8(end, 0x0D);
        write_u8(end.wrapping_add(1), payload_second as u8);
        0x0D
    };
    unsafe { ext_082d11a0(buf, 2, tag, end) };
    1
}
