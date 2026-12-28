//! S865 stock function at 0x08365cf4 — Rust port (Task IR3),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ
//! readability rewrite in `src/app/0836/app_fn_08365cf4.c`.
//!
//! What it does (traced from the body): a pure table-index
//! computation over fixed bytes. The divisor byte at
//! 0x1420891D divides the first argument with the C's
//! signed-division edge behaviour (see sdiv); the quotient
//! masked to a byte is capped by the byte at 0x14208924,
//! giving the selected index. When the bytes at 0x14245EE4
//! (+0 nonzero, +1 equal to 2) and the divisor above 1 all
//! hold, the index is recomputed with the byte at
//! 0x14208925 shifted right by 2 as the divisor. The
//! halfword at table[index] (table = the word at
//! 0x14241D8C) is stored at out + 20 (out = the word at
//! 0x14208948) and returned; when the +1 byte is at most 1,
//! 0xF7 is also stored at out + 36. The halfword at
//! table2[index] (table2 = the word at 0x14241D50) is
//! duplicated into both halves of the word at 0xB1000034,
//! and the word at 0xB1000000 is rewritten with bits 0x30
//! replaced by 0x20. Arguments 1..3 are unused.

#![no_std]

// The C's signed-division expression, copied with its
// divide-by-zero and overflow behaviour: 0 for a zero
// divisor, INT_MIN for INT_MIN / -1, else the plain
// signed quotient. The helper is total, so no Rust
// division panic path exists.
#[inline(always)]
fn sdiv(a: u32, d: u32) -> u32 {
    if d == 0 {
        return 0;
    }
    let (a, d) = (a as i32, d as i32);
    if a == i32::MIN && d == -1 {
        return i32::MIN as u32;
    }
    (a / d) as u32
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn write_byte(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[inline(always)]
fn write_word(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[inline(always)]
fn write_halfword(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_08365cf4(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let divisor = read_byte(0x1420891D);
    let quotient_byte = sdiv(value, divisor) & 0xFF;
    let cap = read_byte(0x14208924);
    let mode1 = read_byte(0x14245EE4 + 1);
    let mode0 = read_byte(0x14245EE4);
    let mut index = if cap >= quotient_byte { quotient_byte } else { cap };
    if mode0 != 0 && mode1 == 2 && divisor > 1 {
        let alt = read_byte(0x14208925) >> 2;
        index = sdiv(value, alt) & 0xFF;
    }
    let table = read_word(0x14241D8C);
    let out = read_word(0x14208948);
    let picked = read_halfword(table.wrapping_add(index << 1));
    write_halfword(out.wrapping_add(20), picked as u16);
    if mode1 <= 1 {
        write_byte(out.wrapping_add(36), 0xF7);
    }
    let table2 = read_word(0x14241D50);
    let half = read_halfword(table2.wrapping_add(index << 1));
    write_word(0xB1000034, half | (half << 16));
    let word = read_word(0xB1000000);
    write_word(0xB1000000, (word & !0x30) | 0x20);
    picked
}
