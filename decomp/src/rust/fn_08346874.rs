//! S865 stock function at 0x08346874 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0834/app_fn_08346874.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, accesses through scoped volatile
//! helpers, each FFI call in its own unsafe block. The
//! bit expression reproduces the ARM register-shift
//! semantics explicitly (a shift of 32 or more yields
//! 0), as in the standing register-shift ports — the C
//! writes it as 1 << (a0 & 0xFF). Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a claim routine over a 32-slot table: when the
//! slot's bit is already set in the mask word, the
//! call is a no-op for the matching owner or a logged
//! conflict return; otherwise the first claim callee
//! runs with the saved-argument slot, the slot and the
//! per-slot byte are stored, the bit is published into
//! the register block and OR-ed into the mask word,
//! and the second claim callee closes with the saved
//! word, the old mask and the register base; an index
//! above 0x1F first takes a log call whose result
//! becomes the return value on the already-claimed
//! arms), but the table's meaning is not established,
//! so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08345bb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08345bb6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366848(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The mask word, the slot table, the per-slot byte
/// table and the register block.
const MASK_WORD: u32 = 0x04024B70;
const SLOT_TABLE: u32 = 0x142087BC;
const BYTE_TABLE: u32 = 0x1420883C;
const REG_BLOCK: u32 = 0xB0010000;

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile word write.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn fn_08346874(index: u32, owner: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let frame_addr = frame as u32;

    unsafe { write_word(frame_addr.wrapping_add(988), owner) };
    let shift = index & 0xFF;
    let bit = if shift >= 32 { 0 } else { 1u32 << shift };
    let mut ret = index;
    if index > 0x1F {
        ret = unsafe { ext_08366848(0x0832E881, 0x0832E894, 0x37C, a3) };
    }
    let w = unsafe { read_word(MASK_WORD) };
    if (bit & w) != 0 {
        let cur = unsafe { read_word(SLOT_TABLE.wrapping_add(index << 2)) };
        if cur == owner {
            return ret;
        }
        return unsafe { ext_08366848(0x0832E881, 0x0832E894, 0x37E, cur) };
    }
    unsafe { ext_08345bb2(frame_addr.wrapping_add(988), owner, a2, a3) };
    unsafe { write_word(SLOT_TABLE.wrapping_add(index << 2), owner) };
    unsafe { write_byte(BYTE_TABLE.wrapping_add(index), a2 as u8) };
    unsafe { write_word(REG_BLOCK.wrapping_add(484), bit) };
    let w2 = unsafe { read_word(MASK_WORD) };
    let nb = bit | w2;
    unsafe { write_word(REG_BLOCK.wrapping_add(476), nb) };
    unsafe { write_word(MASK_WORD, nb) };
    let fw = unsafe { read_word(frame_addr.wrapping_add(988)) };
    unsafe { ext_08345bb6(fw, owner, w2, REG_BLOCK) }
}
