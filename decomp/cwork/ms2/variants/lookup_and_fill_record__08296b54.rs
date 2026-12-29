//! S865 stock function at 0x08296b54 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0829/app_fn_08296b54.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped volatile helpers
//! with named offsets, control flow in safe code).
//!
//! What it does (traced from the body; the port's original
//! name evidence): looks a record up through the lookup
//! helper keyed on (mode, value + 0x13); a mode above 1
//! first triggers a diagnostic report, and a failed lookup
//! reports and returns 0. When mode is 1, fills fields of
//! the found record: the key halfword at +4, the mode byte
//! at +16 and +17, zero bytes at +6 and +7. Returns the
//! record pointer.

#![no_std]

extern "C" {
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082822e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Record field offsets (the layout is the C's write
// order; roles beyond position are unestablished, so
// the names stay mechanical).
const HALF_4: u32 = 4;
const BYTE_6: u32 = 6;
const BYTE_7: u32 = 7;
const BYTE_16: u32 = 16;
const BYTE_17: u32 = 17;

/// Volatile halfword store at a raw address (the found
/// record is a raw address of unprovable extent).
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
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
pub extern "C" fn lookup_and_fill_record__08296b54(mode: u32, value: u32, _unused2: u32, _unused3: u32) -> u32 {
    if mode > 1 {
        unsafe { ext_081fc7fc(0, 0x060E343A + 0x56, 0x060E343A, 0x33) };
    }
    let key = value.wrapping_add(0x13);
    let record = unsafe { ext_082822e4(mode, key, 0x0832E66E, 0x36) };
    if record == 0 {
        unsafe { ext_081fc33c(0x0830F84D, 0x06050B7B, 0, 0x36) };
        return 0;
    }
    if mode == 1 {
        // Merged stores (MS2 shrink): mode is 1 in this
        // branch, so the byte pairs at +6/+7 (0, 0) and
        // +16/+17 (mode, mode) are the halfwords 0x0000
        // and 0x0101 — the same bytes in the same order
        // of effect, stored wide as in the C's own wide
        // shapes elsewhere (ME §2.4 form).
        write_u32(record.wrapping_add(HALF_4), key & 0xFFFF);
        write_u16(record.wrapping_add(BYTE_16), 0x0101);
    }
    record
}
