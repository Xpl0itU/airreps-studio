//! S865 stock function at 0x08365cf4 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ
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

#[no_mangle]
pub extern "C" fn fn_08365cf4(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile read of the divisor byte: the unsafe
    // boundary, as in the C.
    let divisor = unsafe { core::ptr::read_volatile(0x1420891D as *const u8) } as u32;
    let quotient_byte = sdiv(value, divisor) & 0xFF;
    // Volatile reads of the cap byte and the two mode
    // bytes: the unsafe boundary.
    let (cap, mode1, mode0) = unsafe {
        (
            core::ptr::read_volatile(0x14208924 as *const u8) as u32,
            core::ptr::read_volatile((0x14245EE4 + 1) as *const u8) as u32,
            core::ptr::read_volatile(0x14245EE4 as *const u8) as u32,
        )
    };
    let mut index = if cap >= quotient_byte { quotient_byte } else { cap };
    if mode0 != 0 && mode1 == 2 && divisor > 1 {
        // Volatile read of the alternate divisor byte: the
        // unsafe boundary.
        let alt = unsafe { core::ptr::read_volatile(0x14208925 as *const u8) } as u32 >> 2;
        index = sdiv(value, alt) & 0xFF;
    }
    // Volatile table-base reads, the indexed halfword
    // read, and its store: the unsafe boundary.
    let picked = unsafe {
        let table = core::ptr::read_volatile(0x14241D8C as *const u32);
        let out = core::ptr::read_volatile(0x14208948 as *const u32);
        let picked = core::ptr::read_volatile(table.wrapping_add(index << 1) as *const u16) as u32;
        core::ptr::write_volatile(out.wrapping_add(20) as *mut u16, picked as u16);
        if mode1 <= 1 {
            core::ptr::write_volatile(out.wrapping_add(36) as *mut u8, 0xF7u8);
        }
        picked
    };
    // Volatile second-table read and the two register
    // writes: the unsafe boundary.
    unsafe {
        let table2 = core::ptr::read_volatile(0x14241D50 as *const u32);
        let half = core::ptr::read_volatile(table2.wrapping_add(index << 1) as *const u16) as u32;
        core::ptr::write_volatile(0xB1000034 as *mut u32, half | (half << 16));
        let word = core::ptr::read_volatile(0xB1000000 as *const u32);
        core::ptr::write_volatile(0xB1000000 as *mut u32, (word & !0x30) | 0x20);
    }
    picked
}
