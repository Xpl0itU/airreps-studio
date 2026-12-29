//! S865 stock function at 0x081e672c — Rust port (Task
//! NB-S2, Programme NB Stage 2) of the Task NB1
//! C-semantic keep in `src/app/081e/app_fn_081e672c.c`.
//! Written to the Task IX idiom standard v2: the frame
//! is a `MaybeUninit` buffer whose first 1024 bytes are
//! zeroed by an explicit volatile loop in one scoped
//! block (the C zeroes exactly those bytes of its
//! 2048-byte frame), all memory access goes through
//! the shared JD volatile helpers, each FFI call sits
//! in its own scoped block, and control flow lives in
//! safe code. No chain-refused idiom is used.
//!
//! Understanding: partial — the mechanics are traced.
//! The entry concatenates its two string arguments
//! into the frame buffer at +920, folds the bytes into
//! a rolling hash (seed 0xF8C9, multiplier 0x5C6B7),
//! publishes the hash through the fourth argument when
//! non-null, and allocates a 20-byte scratch buffer.
//! It then walks the typed table reached through the
//! per-index record at the global 0x14230370 (record
//! word +16 is the entry array, the word at the
//! record's first word +24 is the entry count, entries
//! are 5 bytes: type, byte, halfword, byte) looking for
//! a type-0xFC entry whose trailing byte equals the
//! hash's low byte; for each candidate it builds two
//! strings through ext_081e85e0 (the frame word at +904
//! is rewritten before each build) and compares them
//! against the two arguments with ext_081cb170. The
//! result is the matching entry's index, or -1 when the
//! walk is exhausted; the scratch buffer is freed on
//! both exits. The strings' and table's meaning is not
//! established, so the entry keeps its fn_ name.
//!
//! Proof route: the formed chain yields zero comparable
//! cases for this record (the GJ ceiling — the seeder
//! cannot form the 600-entry typed table), so the gate
//! is the NB1 harvested-entry-state differential: the
//! same 3 genuine-SoC boot snapshots plus the same 6
//! modelled-callee variants NB1 proved the C on, run
//! through `decomp/cwork/tools/nb2_run.py` (see
//! RESULTS-NBS2 / adjudication-nbs2.json).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_frame_byte, read_frame_word, read_halfword_wide, read_word, write_frame_byte,
    write_frame_word, write_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cb170(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e5f40(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e6234(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e6238(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e85e0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global cell holding the typed table's base pointer.
const TABLE_GLOBAL: u32 = 0x14230370;
/// Per-index record stride in the table.
const RECORD_STRIDE: u32 = 0x1C;
/// Frame offsets (mechanical): the descriptor word the
/// build callee reads, the hash-byte cell, the string
/// buffer, and the saved-register area.
const DESC_WORD_OFF: usize = 904;
const HASH_BYTE_OFF: usize = 916;
const BUFFER_OFF: usize = 920;
const SAVED_OFF: usize = 988;
/// Rolling-hash seed and multiplier.
const HASH_SEED: u32 = 0xF8C9;
const HASH_MULT: u32 = 0x5C6B7;
/// Scratch allocation size; also the length bias added
/// to the second and third build lengths.
const ALLOC_SIZE: u32 = 0x14;
/// Entry type byte that candidates must carry.
const ENTRY_TYPE_MATCH: u32 = 0xFC;
/// Entry stride in the typed table.
const ENTRY_STRIDE: u32 = 5;

#[no_mangle]
pub extern "C" fn fn_081e672c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude — exactly those bytes,
    // no more, no less. The frame address escapes only
    // as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let fbase = frame as u32;
    // The C's prologue stores its (zero-initialised)
    // saved-register variables into the frame's saved
    // area; every stored value is 0.
    let mut saved_off = SAVED_OFF;
    while saved_off < 1024 {
        write_frame_word(frame, saved_off, 0);
        saved_off += 4;
    }
    let table = read_word(TABLE_GLOBAL);
    let record = table.wrapping_add(a0.wrapping_mul(RECORD_STRIDE));
    let record_head = read_word(record);
    let buffer = fbase + BUFFER_OFF as u32;

    // Concatenate the two argument strings into the
    // frame buffer (neither NUL is copied; one NUL
    // terminates the concatenation).
    let mut len = 0u32;
    loop {
        let b = read_byte(a1.wrapping_add(len));
        if b == 0 {
            break;
        }
        write_frame_byte(frame, BUFFER_OFF + len as usize, b as u8);
        len = len.wrapping_add(1);
    }
    let mut src = a2;
    loop {
        let b = read_byte(src);
        if b == 0 {
            break;
        }
        write_frame_byte(frame, BUFFER_OFF + len as usize, b as u8);
        len = len.wrapping_add(1);
        src = src.wrapping_add(1);
    }
    write_frame_byte(frame, BUFFER_OFF + len as usize, 0);

    // Rolling hash over the concatenated bytes.
    let mut hash = 0u32;
    let mut mult = HASH_SEED;
    let mut pos = 0u32;
    while pos < len {
        hash = mult
            .wrapping_mul(hash)
            .wrapping_add(read_frame_byte(frame, BUFFER_OFF + pos as usize));
        mult = mult.wrapping_mul(HASH_MULT);
        pos = pos.wrapping_add(1);
    }
    if a3 != 0 {
        write_word(a3, hash);
    }
    let scratch = unsafe { ext_081e6234(ALLOC_SIZE, len, len, a3) };
    if scratch == 0 {
        unsafe { ext_081e5f40(0x0830EA15, 0, len, a3) };
        return 0xFFFF_FFFE;
    }
    write_frame_word(frame, HASH_BYTE_OFF, hash & 0xFF);

    // The walk. arg1/arg2/arg3 track the argument
    // registers the C hands to the final free call on
    // every path: they start as the allocation call's
    // trailing arguments and are rewritten at exactly
    // the points the C rewrites them.
    let mut arg1 = len;
    let mut arg2 = len;
    let mut arg3 = a3;
    let mut index = 0u32;
    let result = 'walk: loop {
        let count = read_word(record_head.wrapping_add(24));
        if index >= count {
            break 'walk 0xFFFF_FFFF;
        }
        let array = read_word(record.wrapping_add(16));
        arg2 = array;
        let off = index.wrapping_mul(ENTRY_STRIDE);
        let entry = array.wrapping_add(off);
        arg3 = entry;
        index = index.wrapping_add(1);
        if read_byte(entry) != ENTRY_TYPE_MATCH {
            continue 'walk;
        }
        arg1 = read_frame_word(frame, HASH_BYTE_OFF);
        if read_byte(entry.wrapping_add(4)) != arg1 {
            continue 'walk;
        }
        write_frame_word(frame, DESC_WORD_OFF, ALLOC_SIZE);
        arg1 = read_byte(entry.wrapping_add(1));
        arg2 = read_halfword_wide(entry.wrapping_add(2));
        arg3 = scratch;
        unsafe { ext_081e85e0(a0, arg1, arg2, arg3) };
        let entry2 = read_word(record.wrapping_add(16)).wrapping_add(off);
        arg2 = read_halfword_wide(entry2.wrapping_add(2));
        arg1 = read_byte(entry2.wrapping_add(1));
        arg3 = read_byte(scratch.wrapping_add(6));
        write_frame_word(frame, DESC_WORD_OFF, arg3);
        arg2 = arg2.wrapping_add(ALLOC_SIZE);
        arg3 = buffer;
        unsafe { ext_081e85e0(a0, arg1, arg2, arg3) };
        arg1 = a1;
        if unsafe { ext_081cb170(buffer, arg1, arg2, arg3) } != 0 {
            continue 'walk;
        }
        arg3 = read_word(record.wrapping_add(16));
        arg2 = read_byte(scratch.wrapping_add(6));
        let entry3 = arg3.wrapping_add(off);
        arg2 = arg2.wrapping_add(ALLOC_SIZE);
        let half3 = read_halfword_wide(entry3.wrapping_add(2));
        arg3 = read_byte(scratch.wrapping_add(7));
        arg1 = read_byte(entry3.wrapping_add(1));
        write_frame_word(frame, DESC_WORD_OFF, arg3);
        arg2 = arg2.wrapping_add(half3);
        arg3 = buffer;
        unsafe { ext_081e85e0(a0, arg1, arg2, arg3) };
        arg1 = a2;
        if unsafe { ext_081cb170(buffer, arg1, arg2, arg3) } != 0 {
            continue 'walk;
        }
        break 'walk index.wrapping_sub(1);
    };
    unsafe { ext_081e6238(scratch, arg1, arg2, arg3) };
    result
}
