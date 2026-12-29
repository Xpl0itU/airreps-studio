//! S865 stock function at 0x0827eeb0 — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0827/app_fn_0827eeb0.c`. Written to the Task
//! IX idiom standard v2: the frame stores and reads go
//! through the shared JD frame helpers, each FFI call
//! in its own unsafe block, control flow in safe code.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (three chained lookup calls resolve through the
//! frame slot at +8 against successive keys in a fixed
//! table; the frame head is stamped 0x10 and a transfer
//! callee runs over the slot; the word the callees left
//! at frame +8 is returned reduced modulo 1,000,000),
//! but the record's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281a9a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082830f6(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE: u32 = 0x14241571;

#[no_mangle]
pub extern "C" fn fn_0827eeb0(_a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // The C's 16-byte local frame, zeroed before use;
    // the slot at +8 is passed to the callees.
    let mut frame = core::mem::MaybeUninit::<[u8; 16]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(16) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let slot = (bp as u32) + 8;
    unsafe { ext_081fc2e4(0x0830F840, 0x06038819, 0, a3) };
    let mut v = unsafe { ext_08281a9a(slot, TABLE, 0x10, a3) };
    v = unsafe { ext_08281a9a(v, TABLE + 0x8A, 0x20, a3) };
    v = unsafe { ext_08281a9a(v, TABLE + 0x4A, 0x20, a3) };
    let _ = v;
    unsafe { ext_081fc2e4(0x0830F840, 0x060387F5, 0, a3) };
    unsafe { ext_081fc2e4(0x0830F840, 0x060387D3, 0, a3) };
    write_frame_word(bp, 0, 0x10);
    unsafe { ext_082830f6(TABLE - 0x10, 0x50, slot, slot) };
    unsafe { ext_081fc2e4(0x0830F840, 0x060387B0, 0, slot) };
    let w = read_frame_word(bp, 8);
    // The C's manual modulo: w - 0xF4240 * (w / 0xF4240).
    w % 0xF4240
}
