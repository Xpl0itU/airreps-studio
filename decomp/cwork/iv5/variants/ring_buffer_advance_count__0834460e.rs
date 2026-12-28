//! S865 stock function at 0x0834460e — Rust port (Task IR4
//! batch 1), refactored and renamed under Task IV (name:
//! Task IS2 decision for this record). Original: the Task
//! IJ3 readability rewrite in
//! `src/app/0834/app_fn_0834460e.c`. Rewritten to idiom
//! standard v2 under Task IV5 (scoped volatile helpers,
//! control flow in safe code).
//!
//! What it does (traced from the body): the caller's
//! buffer holds a ring head byte at +0 and the next-slot
//! byte at +1. If the two are equal the ring is untouched
//! and the result is !2. Otherwise the head advances by
//! the count the C's IT-arm arithmetic derives from
//! (0 - (head + 1)) — reproduced operation for operation
//! below — the new head byte is stored back, and when
//! `out` is non-null the word at buffer + head*4 + 4 is
//! copied to *out. Returns the count, or -1 for a null
//! buffer.

#![no_std]

/// Offset of the next-slot byte from the head byte.
const NEXT_BYTE_OFF: u32 = 1;
/// Offset of the slot word from the slot's base
/// (buffer + head*4).
const SLOT_WORD_OFF: u32 = 4;

/// Volatile byte read at a raw address (the caller's
/// buffer is raw memory of unprovable extent).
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
pub extern "C" fn ring_buffer_advance_count__0834460e(buffer: u32, out: u32, _unused2: u32, _unused3: u32) -> u32 {
    if buffer == 0 {
        return 0xFFFFFFFF;
    }
    let head = read_u8(buffer);
    let next = read_u8(buffer.wrapping_add(NEXT_BYTE_OFF));
    if next == head {
        return !2;
    }
    let stepped = head.wrapping_add(1);
    let neg = 0u32.wrapping_sub(stepped);
    let mut count = stepped & 0x1F;
    if (neg as i32) >= 0 {
        count = 0u32.wrapping_sub(neg & 0x1F);
    }
    count &= 0xFF;
    if out != 0 {
        let slot = buffer.wrapping_add(head << 2);
        let word = read_u32(slot.wrapping_add(SLOT_WORD_OFF));
        write_u32(out, word);
    }
    write_u8(buffer, count as u8);
    count
}
