//! S865 stock function at 0x081ccf70 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ2 readability rewrite in
//! `src/app/081c/app_fn_081ccf70.c`.
//!
//! What it does (traced from the body): two getter helpers
//! yield an entry index and a validity flag (both receive
//! all four arguments; `bit_index` is also the bit number
//! and an address offset below). An invalid flag or an
//! index above 3 returns !1. The entry at 0x040244E8 +
//! index*16 must not already hold flag byte 1 (else !2);
//! its byte at +12 is cleared, then bit `bit_index` is set
//! in the register word at 0xA2130C04 via the C's sh_lsl
//! carry helper, and the two notify helpers receive the
//! old and new register words.

#![no_std]

extern "C" {
    fn ext_081cd37e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cd39c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ccebc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e10c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's sh_lsl helper (always_inline there): the count
// is masked to 8 bits; the carry out goes to the cell the
// caller passes. The C keeps that cell in a file-local
// static (`_shc`) that nothing ever reads; Task JU passes
// a stack local from the entry function instead, so this
// object carries no .bss section. The volatile writes to
// the cell are the one internal unsafe in this port,
// written only here.
#[inline(always)]
fn sh_lsl(v: u32, n_in: u32, cell: *mut i32) -> u32 {
    let n = n_in & 0xFF;
    unsafe {
        if n == 0 {
            core::ptr::write_volatile(cell, -1);
            return v;
        }
        if n < 32 {
            core::ptr::write_volatile(
                cell,
                ((v >> (32 - n)) & 1) as i32,
            );
            return v << n;
        }
        core::ptr::write_volatile(cell, 0);
        0
    }
}

#[no_mangle]
pub extern "C" fn set_bit_in_register__081ccf70(bit_index: u32, ctx1: u32, ctx2: u32, ctx3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let index = ext_081cd37e(bit_index, ctx1, ctx2, ctx3);
        let valid = ext_081ccebc(bit_index, ctx1, ctx2, ctx3);
        if valid == 0 {
            return !1u32;
        }
        if index > 3 {
            return !1u32;
        }
        let entry = 0x040244E8u32.wrapping_add(index << 4);
        let entry_flag = core::ptr::read_volatile(entry as *const u8) as u32;
        if entry_flag == 1 {
            return !2u32;
        }
        ext_082665c0(entry, 0, 0x10, entry_flag);
        core::ptr::write_volatile(entry.wrapping_add(12) as *mut u8, 0u8);
        let reg_word = core::ptr::read_volatile((0xA2130C00u32 + 4) as *const u32);
        let mut shc: i32 = 0;
        let reg_word_set = sh_lsl(1, bit_index, &mut shc) | reg_word;
        core::ptr::write_volatile((0xA2130C00u32 + 4) as *mut u32, reg_word_set);
        ext_081cd39c(bit_index, reg_word, 0xA2130C00, reg_word_set);
        let peer_byte = core::ptr::read_volatile((0x14209468u32).wrapping_add(bit_index) as *const u8) as u32;
        ext_081e10c8(peer_byte, reg_word, 0xA2130C00, reg_word_set);
        0
    }
}
