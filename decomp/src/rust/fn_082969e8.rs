//! S865 stock function at 0x082969e8 — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0829/app_fn_082969e8.c`. Written to the Task
//! IX idiom standard v2: the frame is the C's
//! function-local static, modelled as a static backing
//! store; the copy loop and the fixed-cell accesses go
//! through the shared JD volatile helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. The rewrite tracks the argument registers
//! (r0v/r1v/r2v/r3v) where the copy loop and calls
//! leave values in them; the port keeps that tracking.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a fixed 26-byte template at 0x0832E51E is copied
//! into the frame at +980; when the flag byte at
//! 0x142419DC is clear, a registration callee runs and
//! the flag word at 0x142419D8 is stored, after which
//! the submit calls take that cell's address as their
//! last argument; the frame record is then announced
//! through two final callees; returns 0), but the
//! record's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword, read_word, write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc368(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08296ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829778c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082986b8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u8; 2048] = [0; 2048];

const TEMPLATE: u32 = 0x0832E51E;
const FLAG_CELL: u32 = 0x142419DC;

#[no_mangle]
pub extern "C" fn fn_082969e8(_a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    let frame = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        let mut zp = frame;
        while zp < frame.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    unsafe { ext_081fc2e4(0x0830F84D, 0x060506A6, 0, a3) };
    let mut dst = (frame as u32) + 976 + 4;
    let (mut r0v, mut r1v) = (0, 0);
    let mut s = TEMPLATE;
    while s != TEMPLATE + 0x18 {
        r0v = read_word(s);
        r1v = read_word(s + 4);
        write_word(dst, r0v);
        write_word(dst + 4, r1v);
        dst += 8;
        s += 8;
    }
    write_halfword(dst, read_halfword(TEMPLATE + 0x18));
    let r2v = dst;
    let mut r3v = FLAG_CELL;
    let flag = read_byte(FLAG_CELL);
    if flag == 0 {
        r0v = unsafe { ext_082986b8(r0v, r1v, r2v, r3v) };
        write_word(FLAG_CELL - 4, flag);
        r3v = FLAG_CELL - 4;
    }
    unsafe { ext_08296ab0(r0v, r1v, r2v, r3v) };
    let t = unsafe { ext_081fc368(1, (frame as u32) + 976 + 4, 0x1A, r3v) };
    unsafe { ext_0829778c(t, (frame as u32) + 976 + 4, 0x1A, r3v) };
    0
}
