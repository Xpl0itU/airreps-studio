//! S865 stock function at 0x082cc010 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/082c/app_fn_082cc010.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers,
//! control flow in safe code).
//!
//! What it does (traced from the body): when the gate
//! byte at out_block + 808 is 1, mirrors it to +809,
//! derives a byte from the record (the byte at
//! record + halfword(record), shifted right 1) into
//! out_block + 811, and — when that byte exceeds 0x7B —
//! also reads the byte past the record end
//! (record + halfword + 1) into out_block + 812 and
//! returns the end pointer; otherwise returns `record`.
//! With the gate byte unset it returns `record` at once.

#![no_std]

// Offsets into the output block (the gate, its mirror,
// the derived byte and the tail byte) and into the
// record (its leading halfword is the offset of the
// derived byte).
const GATE_OFF_808: u32 = 808;
const MIRROR_OFF_809: u32 = 809;
const DERIVED_OFF_811: u32 = 811;
const TAIL_OFF_812: u32 = 812;
/// The derived byte must exceed this for the tail
/// byte to be read.
const TAIL_THRESHOLD: u32 = 0x7B;

/// Volatile byte read at a raw address (the record and
/// the output block are caller memory, read through
/// the C's volatile discipline).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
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
pub extern "C" fn fn_082cc010(record: u32, out_block: u32, _unused2: u32, _unused3: u32) -> u32 {
    let gate = read_u8(out_block.wrapping_add(GATE_OFF_808));
    if gate != 1 {
        return record;
    }
    write_u8(out_block.wrapping_add(MIRROR_OFF_809), gate as u8);
    let offset = read_u16(record);
    let derived = read_u8(offset.wrapping_add(record)) >> 1;
    write_u8(out_block.wrapping_add(DERIVED_OFF_811), derived as u8);
    let mut result = record;
    let mut tail: u32 = 0;
    if derived > TAIL_THRESHOLD {
        result = record.wrapping_add(read_u16(record));
        tail = read_u8(result.wrapping_add(1));
    }
    write_u8(out_block.wrapping_add(TAIL_OFF_812), tail as u8);
    result
}
