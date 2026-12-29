//! S865 stock function at 0x082ee9f8 — Rust port (Task IR4
//! batch 1), refactored and renamed under Task IV (name:
//! Task IS2 decision for this record). Original: the Task
//! IJ2 readability rewrite in
//! `src/app/082e/app_fn_082ee9f8.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped volatile helpers
//! with named offsets).
//!
//! What it does (traced from the body): when both pointer
//! arguments are non-null and word-aligned, writes a fixed
//! descriptor into the block: halfwords 0xFFFF and 2 at +0
//! and +2, a self-relative pointer (block + 0x68) at +8,
//! the second argument at +12, and zeroed words at
//! +16..+28. Returns the block, or 0 on a bad argument.
//!
//! Task MO (2026-12-29): the three zeroed words are
//! stored explicitly, as the C stores them — MJ
//! snapshot 3 measured the 3-iteration store loop at
//! 2.0147x the C leg (emulator counts); the loop cost
//! five instructions per word where the C pays one
//! store. The volatile store sequence is unchanged.

#![no_std]

// Descriptor field offsets (the layout is written once,
// in this order; roles beyond position are
// unestablished, so the names stay mechanical).
const HALF_0: u32 = 0;
const HALF_2: u32 = 2;
const WORD_8: u32 = 8;
const WORD_12: u32 = 12;
// The three zeroed words sit at consecutive word
// offsets from +16 (Task JU: computed arithmetically —
// a materialised offset table landed in .rodata, which
// the package path refuses).
/// The self-relative pointer stored at +8.
const SELF_REL_68: u32 = 0x68;

/// Volatile halfword store at a raw address (the
/// caller-supplied block is a raw address of
/// unprovable extent).
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn init_buffer_descriptor__082ee9f8(block: u32, peer: u32, _unused2: u32, _unused3: u32) -> u32 {
    if block == 0 || (block & 3) != 0 || peer == 0 || (peer & 3) != 0 {
        return 0;
    }
    write_u16(block + HALF_0, 0xFFFF);
    write_u16(block + HALF_2, 2);
    write_u32(block + WORD_8, block.wrapping_add(SELF_REL_68));
    write_u32(block + WORD_12, peer);
    write_u32(block + 16, 0);
    write_u32(block + 20, 0);
    write_u32(block + 24, 0);
    block
}
