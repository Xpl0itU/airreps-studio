//! S865 stock function at 0x0822f010 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0822/app_fn_0822f010.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, accesses through the shared JD
//! helpers (the sign-extended byte read has no shared
//! form and is a private helper below), each FFI call
//! in its own unsafe block, control flow in safe code.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! record is built in the frame at +984 from the second
//! argument's dereferenced word and the bytes at the
//! third argument +2/+1, a log callee runs first, and
//! the first argument dispatches: 0/6 set the byte at
//! 0x14235508, 2 sets the byte at 0x14235509, 3 passes
//! frame slots +1000/+1004 to a callee that fills them,
//! reloads both words, logs the +1000 word, and returns
//! a final callee's result on the reloaded values and
//! the sign-extended byte at the third argument), but
//! the record's purpose is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08238cfc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08238d40(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile sign-extended byte read (the C's
/// `*(volatile int8_t *)` load). No shared JD helper has
/// this body; it is private to this port.
#[inline(always)]
fn read_sbyte(addr: u32) -> u32 {
    unsafe { (core::ptr::read_volatile(addr as *const i8) as i32) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_0822f010(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let base = frame as u32;
    let mut a1d = a1;
    if a1 != 0 {
        // The barrier keeps the dereference behind the
        // branch: if-converted into a predicated load
        // inside an IT block, the runner's modelled
        // unmapped-read path faults the Rust leg on a
        // band of a1 values the C twin (a plain cbz/ldr)
        // handles — NX F2's finding on this record.
        unsafe { core::arch::asm!("", in("r1") a1, options(nostack)) };
        a1d = read_word(a1);
    }
    let b2 = read_byte(a2 + 2);
    write_word(base + 984, b2);
    write_word(base + 988, a0);
    write_word(base + 992, a1d);
    let b1 = read_byte(a2 + 1);
    let t = unsafe { ext_08309260(0x08339190, 0x06091E56, 4, b1) };
    if a0 > 6 {
        return t;
    }
    match a0 {
        0 | 6 => {
            write_byte(0x14235508, 1);
            t
        }
        2 => {
            write_byte(0x14235509, 1);
            t
        }
        3 => {
            let mut sb = read_sbyte(a2);
            unsafe { ext_08238cfc(sb, base + 1000, base + 1004, b1) };
            let mut w20 = read_word(base + 1004);
            write_word(base + 984, w20);
            let w16 = read_word(base + 1000);
            unsafe { ext_08309260(0x08339190, 0x06091ECD, 2, w16) };
            w20 = read_word(base + 1004);
            sb = read_sbyte(a2);
            unsafe { ext_08238d40(sb, w20, 2, w16) }
        }
        _ => t,
    }
}
