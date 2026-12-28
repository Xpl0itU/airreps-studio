//! S865 stock function at 0x0825a4d0 — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_0825a4d0.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! buffer at frame +816 +4 is formatted by a callee
//! with the constant 0x0830AD1B and length 0xBC, a
//! logging callee runs on the first argument, and a
//! final callee on the first argument, the buffer and
//! 0xBC returns the result; the middle two arguments
//! are unused), but the buffer's content is not
//! established, so the entry keeps its fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08259ef4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0825a4d0(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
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
    let buf = frame as u32 + 816 + 4;
    unsafe { ext_08309de0(buf, 0x0830AD1B, 0xBC, a3) };
    unsafe { ext_08309260(0x08339008, 0x060B6770, 1, a0) };
    unsafe { ext_08259ef4(a0, buf, 0xBC, a0) }
}
