//! S865 stock function at 0x0821ab20 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0821/app_fn_0821ab20.c`. Written to the Task
//! IX idiom standard v2: the C's frame is a
//! function-local STATIC, so the backing store is a
//! static here too (the pack_fields_and_send__0824511c
//! precedent) — the first 1024 bytes are zeroed by an
//! explicit volatile loop in one scoped block at every
//! entry, the result cell at frame +1014 is zeroed and
//! read back through the shared JD frame helpers
//! (read_frame_halfword takes its shared home with this
//! port), its address is passed to the callees as an
//! integer, each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! table search runs over the arguments; the second
//! argument's +8 code byte selects the follow-up: code
//! 1 reports the search result +1, codes 3 and 0 run a
//! second lookup chain, and the frame cell's halfword
//! — written by the callees through its address — is
//! the return value on every path), but the exchange's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_frame_halfword, write_frame_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820e86c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082186b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08219ee4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821a27a(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u8; 2048] = [0; 2048];

#[no_mangle]
pub extern "C" fn fn_0821ab20(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let frame = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    write_frame_halfword(frame, 1014, 0);
    let cell = frame as u32 + 1014;
    let t = unsafe { ext_0821a27a(a0, a1, a2, 0) };
    let code = read_byte(a1 + 8);
    if code == 1 {
        if t != 0 {
            unsafe { ext_0820e86c(4, t + 1, cell, code) };
        }
        return read_frame_halfword(frame, 1014);
    }
    if code == 3 || code == 0 {
        if t == 0 {
            let u = unsafe { ext_082186b8(0x0E, a1, a2, code) };
            if u != 0 {
                unsafe { ext_08219ee4(4, u + 4, cell, code) };
            }
        } else {
            unsafe { ext_08219ee4(4, t + 1, cell, code) };
        }
    }
    read_frame_halfword(frame, 1014)
}
