//! S865 stock function at 0x081ccf70 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ2 readability rewrite in
//! `src/app/081c/app_fn_081ccf70.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers,
//! FFI calls in their own scoped blocks, control flow
//! in safe code; the sh_lsl helper keeps the C's own
//! shape, as in the standing port).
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

/// Entry table base; entries are 16 bytes.
const ENTRY_TABLE: u32 = 0x040244E8;
/// The register word's address (and its base, passed
/// to the notify helpers).
const REGISTER_BASE: u32 = 0xA2130C00;
const REGISTER_WORD: u32 = 0xA2130C00 + 4;
/// The peer byte block, indexed by bit_index.
const PEER_BASE: u32 = 0x14209468;
/// The entry's flag byte is at +0 and the cleared
/// byte at +12.
const CLEARED_OFF_12: u32 = 12;

// The C's file-static carry cell for sh_lsl, mirrored so
// the helper's writes land exactly as in the C.
static mut SHC: i32 = 0;

/// Volatile byte read at a raw address (the entry
/// table's flag bytes, read through the C's volatile
/// discipline).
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

// The C's sh_lsl helper (always_inline there): the count
// is masked to 8 bits; the carry out goes to SHC. The
// volatile writes to the static cell are the one internal
// unsafe in this port — the cell is the C's own static,
// written only here.
#[inline(always)]
fn sh_lsl(v: u32, n_in: u32) -> u32 {
    let n = n_in & 0xFF;
    unsafe {
        if n == 0 {
            core::ptr::write_volatile(core::ptr::addr_of_mut!(SHC), -1);
            return v;
        }
        if n < 32 {
            core::ptr::write_volatile(
                core::ptr::addr_of_mut!(SHC),
                ((v >> (32 - n)) & 1) as i32,
            );
            return v << n;
        }
        core::ptr::write_volatile(core::ptr::addr_of_mut!(SHC), 0);
        0
    }
}

#[no_mangle]
pub extern "C" fn set_bit_in_register__081ccf70(bit_index: u32, ctx1: u32, ctx2: u32, ctx3: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    let index = unsafe { ext_081cd37e(bit_index, ctx1, ctx2, ctx3) };
    let valid = unsafe { ext_081ccebc(bit_index, ctx1, ctx2, ctx3) };
    if valid == 0 {
        return !1u32;
    }
    if index > 3 {
        return !1u32;
    }
    let entry = ENTRY_TABLE.wrapping_add(index << 4);
    let entry_flag = read_u8(entry);
    if entry_flag == 1 {
        return !2u32;
    }
    // FFI call: its own scoped block.
    unsafe { ext_082665c0(entry, 0, 0x10, entry_flag) };
    write_u8(entry.wrapping_add(CLEARED_OFF_12), 0);
    let reg_word = read_u32(REGISTER_WORD);
    let reg_word_set = sh_lsl(1, bit_index) | reg_word;
    write_u32(REGISTER_WORD, reg_word_set);
    // FFI call: its own scoped block.
    unsafe { ext_081cd39c(bit_index, reg_word, REGISTER_BASE, reg_word_set) };
    let peer_byte = read_u8(PEER_BASE.wrapping_add(bit_index));
    // FFI call: its own scoped block.
    unsafe { ext_081e10c8(peer_byte, reg_word, REGISTER_BASE, reg_word_set) };
    0
}
