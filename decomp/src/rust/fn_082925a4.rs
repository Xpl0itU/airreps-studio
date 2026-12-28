//! S865 stock function at 0x082925a4 — Rust port (Task
//! IR8) of the Task IJ readability rewrite in
//! `src/app/0829/app_fn_082925a4.c`. Written to the Task
//! IX idiom standard v2: every field byte is read and
//! written through the shared JD volatile helpers, with
//! each reload the C performs kept as its own read (the
//! packed bytes at a0 +28/+30/+63 are re-read between
//! their two field merges, and the source bytes are
//! re-read where the rewrite re-reads them), each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (fields from the record a callee returns are packed
//! into bytes at a0 +28 and a0 +63, nibble by nibble; a
//! second record is gated on the low bit of its byte at
//! +8, tested by the render through a shift into the
//! sign bit, here the plain bit test the rewrite
//! states), but the records' meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword, write_byte, write_byte_wide, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827c944(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082914ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829179c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082925a4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    if a0 == 0 || a1 == 0 {
        unsafe { ext_081fc33c(0x0830F7E3, 0x06032AC7, 0, a3) };
        return 0x03FFFFF1;
    }
    let v = unsafe { ext_082914ac(a1, 0, a2, a3) };
    if v == 0 {
        unsafe { ext_081fc33c(0x0830F7E3, 0x06032A81, 0, a3) };
        return 0x03FFFFF1;
    }
    unsafe { ext_08309de0(a0 + 0xA, v + 0x24, 0x12, a3) };
    let b64 = read_byte(v + 64);
    let c28 = read_byte(a0 + 28);
    write_byte(a0 + 28, ((c28 & !7) | (b64 & 7)) as u8);
    let b64b = read_byte(v + 64);
    let c28b = read_byte(a0 + 28);
    write_byte(a0 + 28, ((c28b & !0x78) | (((b64b >> 3) << 3) & 0x78)) as u8);
    write_byte_wide(a0 + 29, read_byte(v + 65));
    let b66 = read_byte(v + 66);
    let c30 = read_byte(a0 + 30);
    let t30 = (c30 & !0xF) | (b66 & 0xF);
    write_byte(a0 + 30, t30 as u8);
    let b67 = read_byte(v + 67);
    let c30b = (t30 & !0xF0) | ((b67 << 4) & 0xF0);
    write_byte(a0 + 30, c30b as u8);
    write_byte_wide(a0 + 31, read_byte(v + 67));
    write_halfword(a0 + 32, read_halfword(v + 68));
    write_byte(a0 + 34, 0);
    let v2 = unsafe { ext_0827c944(a0, v, b66, c30b) };
    let mut s5 = unsafe { ext_0829179c(v2, v, b66, c30b) };
    unsafe { ext_081fc33c(0x0830F7E3, 0x060326D2, 1, s5) };
    if s5 == 0 {
        return 0;
    }
    let b8 = read_byte(s5 + 8);
    unsafe { ext_081fc33c(0x0830F7E3, 0x060326D2, 1, b8 & 1) };
    let b8b = read_byte(s5 + 8);
    if (b8b & 1) == 0 {
        return 0;
    }
    write_byte(a0 + 34, (b8b & 1) as u8);
    s5 = unsafe { ext_082914ac(a1, 1, b8b << 31, b8b & 1) };
    unsafe { ext_081fc33c(0x0830F7E3, 0x06032695, 1, s5) };
    if s5 == 0 {
        return 0;
    }
    unsafe { ext_081fc33c(0x0830F7E3, 0x06032695, 1, s5) };
    let b92 = read_byte(s5 + 92);
    let c63 = read_byte(a0 + 63);
    write_byte(a0 + 63, ((c63 & !7) | (b92 & 7)) as u8);
    let b92b = read_byte(s5 + 92);
    let c63b = read_byte(a0 + 63);
    let bit = (b92b >> 3) & 1;
    write_byte(a0 + 63, ((c63b & !8) | ((bit << 3) & 8)) as u8);
    write_byte_wide(a0 + 64, read_byte(s5 + 93));
    write_byte_wide(a0 + 65, read_byte(s5 + 94));
    write_byte_wide(a0 + 66, read_byte(s5 + 95));
    unsafe { ext_081fc33c(0x0830F7E3, 0x060324A0, 5, b92 & 7) };
    unsafe { ext_0827c944(a0 + 0x23, s5, 5, b92 & 7) };
    0
}
