//! S865 stock function at 0x083445d8 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0834/ring_buffer_push_word.c` (entry under
//! its Task IT clean name). Written to the Task IX idiom
//! standard v2: scoped volatile helpers, control flow in
//! safe code, the wrap mask and the two failure returns
//! as named constants. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR6 / adjudication-ir6.json).
//!
//! Understanding: full — a 32-slot ring buffer of words.
//! Header byte 0 is the read index, byte 1 the write
//! index; the slots start at buf + 4. Stores the word at
//! the write slot, advances the write index modulo 32
//! and returns the new write index. Returns 0xFFFFFFFF
//! on a null buffer and 0xFFFFFFFE when the next write
//! index would meet the read index (full).

#![no_std]

/// Write/read indices wrap at 32 slots.
const INDEX_MASK: u32 = 0x1F;
/// Return on a null buffer pointer (the C's
/// 0xFFFFFFFF).
const ERR_NULL: u32 = 0xFFFF_FFFF;
/// Return when the buffer is full (the C's 0xFFFFFFFE).
const ERR_FULL: u32 = 0xFFFF_FFFE;

/// One volatile byte read from the caller-owned buffer
/// header.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write to the buffer header.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

/// One volatile word write to a buffer slot.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn ring_buffer_push_word__083445d8(buf: u32, word: u32, _a2: u32, _a3: u32) -> u32 {
    if buf == 0 {
        return ERR_NULL;
    }
    let write_idx = unsafe { read_byte(buf.wrapping_add(1)) } as u32;
    let next_idx = (write_idx + 1) & INDEX_MASK;
    let read_idx = unsafe { read_byte(buf) } as u32;
    if read_idx == next_idx {
        return ERR_FULL;
    }
    let slot = buf.wrapping_add(write_idx << 2).wrapping_add(4);
    unsafe { write_word(slot, word) };
    unsafe { write_byte(buf.wrapping_add(1), next_idx as u8) };
    next_idx
}
