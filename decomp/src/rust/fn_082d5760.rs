//! S865 stock function at 0x082d5760 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/082d/app_fn_082d5760.c`. Written to the Task
//! IX idiom standard v2: the body is the C's own
//! straight-line sequence of 24 volatile byte stores
//! through a scoped helper, in the render's exact store
//! order (it is not sorted). An earlier table-iterating
//! form was refused by the chain: LLVM materialised the
//! const table with `__aeabi_memcpy4`, a refused symbol
//! class — the straight-line form is both the C's shape
//! and the chain-honest one. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are complete
//! (a fixed 24-byte initialisation pattern written into
//! the region of the fixed block at 0x04025B98 starting
//! at +0x103B, returning 1), but the pattern's meaning
//! is not established, so the entry keeps its fn_ name.

#![no_std]

/// The fixed block the pattern is written into.
const BLOCK_BASE: u32 = 0x04025B98;

/// One volatile byte write (a pattern byte).
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn fn_082d5760(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let b = BLOCK_BASE;
    unsafe {
        write_byte(b.wrapping_add(0x103B), 0);
        write_byte(b.wrapping_add(0x103C), 0);
        write_byte(b.wrapping_add(0x103D), 0);
        write_byte(b.wrapping_add(0x103E), 0);
        write_byte(b.wrapping_add(0x1040), 0);
        write_byte(b.wrapping_add(0x1041), 0);
        write_byte(b.wrapping_add(0x1042), 0);
        write_byte(b.wrapping_add(0x103F), 0);
        write_byte(b.wrapping_add(0x1044), 0xFF);
        write_byte(b.wrapping_add(0x1045), 0xFF);
        write_byte(b.wrapping_add(0x1043), 0xFF);
        write_byte(b.wrapping_add(0x1046), 0x7F);
        write_byte(b.wrapping_add(0x1048), 0);
        write_byte(b.wrapping_add(0x1049), 0);
        write_byte(b.wrapping_add(0x104A), 0);
        write_byte(b.wrapping_add(0x1047), 0);
        write_byte(b.wrapping_add(0x1058), 0);
        write_byte(b.wrapping_add(0x1057), 1);
        write_byte(b.wrapping_add(0x106D), 0);
        write_byte(b.wrapping_add(0x106E), 0);
        write_byte(b.wrapping_add(0x106F), 0);
        write_byte(b.wrapping_add(0x1070), 0);
        write_byte(b.wrapping_add(0x1081), 1);
        write_byte(b.wrapping_add(0x1082), 0);
    }
    1
}
