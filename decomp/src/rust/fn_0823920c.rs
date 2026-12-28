//! S865 stock function at 0x0823920c — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0823/app_fn_0823920c.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, its three initial stores are the C's
//! plain stores in one scoped block, the remaining
//! accesses go through the shared JD helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR7
//! / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the frame carries the first three arguments at
//! +1000/+1004/+1008; a null first argument or a zero
//! byte at its +52 returns ~0; the count word at frame
//! +1004 is zeroed and its address passed to one of two
//! callees chosen by the word at the first argument
//! +56, with the object's +0x30/+0x24/+0x28 addresses;
//! the count is read back, the size fields at +36/+40/
//! +48 and the count are each rounded up to a multiple
//! of four in the C's order and stored back, and their
//! total is stored through the second argument), but
//! the object's layout roles are not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082ee9b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082ee9d8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823920c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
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
    // Plain frame stores (plain in the C), in its order.
    unsafe {
        core::ptr::write(frame.add(1000) as *mut u32, a0);
        core::ptr::write(frame.add(1004) as *mut u32, a1);
        core::ptr::write(frame.add(1008) as *mut u32, a2);
    }
    if a0 == 0 {
        return 0xFFFFFFFF;
    }
    if read_byte(a0 + 52) == 0 {
        return 0xFFFFFFFF;
    }
    write_word(base + 1004, 0);
    let slot = base + 1000 + 4;
    if read_word(a0 + 56) != 0 {
        unsafe { ext_082ee9b8(slot, a0 + 0x30, a0 + 0x24, a0 + 0x28) };
    } else {
        unsafe { ext_082ee9d8(slot, a0 + 0x30, a0 + 0x24, a0 + 0x28) };
    }
    let cnt = read_word(base + 1004);
    let f36 = read_word(a0 + 36);
    let f40 = read_word(a0 + 40);
    let f48 = read_word(a0 + 48);
    let a1v = (cnt + 3) & !3;
    write_word(a0 + 44, a1v);
    let b = (f48 + 3) & !3;
    write_word(a0 + 48, b);
    let c = (f36 + 3) & !3;
    let d = (f40 + 3) & !3;
    write_word(a0 + 36, c);
    write_word(a0 + 40, d);
    write_word(a1, b + c + a1v + d);
    0
}
