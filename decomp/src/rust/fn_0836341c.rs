//! S865 stock function at 0x0836341c — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0836/app_fn_0836341c.c`. Written to the Task
//! IX idiom standard v2: the fixed table at 0x1424603C
//! is read and written through the shared JD volatile
//! helpers, the permutation network runs entirely in
//! safe code on locals, no FFI calls. The lanes keep
//! the C rewrite's own names (A..F) and swap order —
//! they are the render's tracked lanes, not registers.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! conditional-swap permutation network over five bit
//! lanes driven by a combined word built from the
//! table fields and the second argument, followed by a
//! small arithmetic tail with a conditional table-byte
//! fetch), but the network's purpose is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_word};

const TBASE: u32 = 0x1424603C;

#[no_mangle]
pub extern "C" fn fn_0836341c(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let h8 = read_halfword_wide(TBASE + 8);
    let b10 = read_byte(TBASE + 10);
    let b12 = read_byte(TBASE + 12);
    let b11 = read_byte(TBASE + 11);
    let x = ((a1 >> 7) & 0x1FF) ^ h8;
    let mut c = (b10 ^ (a1 >> 21)) + (a1 >> 2);
    let mut z = ((a1 >> 16) & 0x1F) ^ b12;
    if (a1 & 2) != 0 {
        z ^= 0x1F;
    }
    c &= 0x1F;
    let comb = x | (z << 9);
    let mut f = b11 ^ c;
    let mut a = f & 2;
    let mut b = f & 4;
    let mut cc = f & 1;
    let mut e = f & 8;
    let mut d = 0u32;
    if (comb & 0x2000) != 0 {
        d = a;
        a = b;
        b = d;
    }
    if (comb & 0x1000) != 0 {
        d = cc;
        cc = e;
        e = d;
    }
    if (comb & 0x800) != 0 {
        d = a;
        a = e;
        e = d;
    }
    if (comb & 0x400) != 0 {
        d = b;
    }
    f &= 0x10;
    if (comb & 0x400) != 0 {
        b = f;
        f = d;
    }
    if (comb & 0x200) != 0 {
        d = cc;
        cc = e;
        e = d;
    }
    if (comb & 0x100) != 0 {
        d = a;
        a = f;
        f = d;
    }
    if (comb & 0x80) != 0 {
        d = e;
        e = f;
        f = d;
    }
    if (comb & 0x40) != 0 {
        d = cc;
        cc = b;
        b = d;
    }
    if (comb & 0x20) != 0 {
        d = a;
        a = e;
        e = d;
    }
    if (comb & 0x10) != 0 {
        d = cc;
        cc = f;
        f = d;
    }
    if (comb & 0x08) != 0 {
        d = e;
        e = f;
        f = d;
    }
    if (comb & 0x04) != 0 {
        d = a;
        a = b;
        b = d;
    }
    if (comb & 0x02) != 0 {
        d = b;
        b = e;
        e = d;
    }
    if (comb & 1) != 0 {
        let tmp = cc;
        cc = a;
        a = tmp;
    }
    let mut mask = if cc != 0 { 1u32 } else { 0u32 };
    if a != 0 {
        mask |= 2;
    }
    if b != 0 {
        mask |= 4;
    }
    if e != 0 {
        mask |= 8;
    }
    if f != 0 {
        mask |= 0x10;
    }
    let total = ((a1 << 4) & 0x20) + ((a1 >> 7) << 4) + read_byte(TBASE + 13) + mask;
    let b93 = read_byte(TBASE + 93);
    write_word(TBASE, total);
    let mut rem = (total - 0x4F * (total / 0x4F)) << 1;
    if rem > 0x4F {
        rem -= 0x4F;
    }
    if b93 != 0 {
        let byte = read_byte(a0 + (rem >> 3) + 38);
        let sh = byte >> (rem & 7);
        if (sh & 1) == 0 {
            let r = total - b93 * (total / b93);
            rem = read_byte(TBASE + r + 14);
        }
    }
    rem & 0xFF
}
