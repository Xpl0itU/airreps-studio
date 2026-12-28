//! S865 stock function at 0x08218f68 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_08218f68.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block (the buffer at frame +848
//! is initialised by the first callee and passed to the
//! two later ones; nothing else touches the frame),
//! each FFI call in its own unsafe block, control flow
//! in safe code. The lookup callee's size argument is
//! the tracked local `arg2` — 0x3DA when the oversize
//! log ran, else 0xA0 — exactly as the C rewrite tracks
//! it. Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! buffer is initialised, a lookup over it runs with a
//! size that grows when the third argument exceeds
//! 0x20, and on the lookup's success a follow-up callee
//! consumes the buffer's +0x20 tail and 1 is returned),
//! but the buffer's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820e48e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e4aa(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f760(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08218f68(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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
    let buf = frame as u32 + 848;
    unsafe { ext_0820e48e(buf, 0, 0x000000A0, a3) };
    let mut arg2 = 0x000000A0u32;
    if a2 > 0x00000020 {
        unsafe { ext_08267e20(0x0607C2E2 + 0x00000047, 0x0607C2E2, 0x000003DA, a3) };
        arg2 = 0x000003DA;
    }
    if a0 == 0 || a1 == 0 {
        return 0;
    }
    let v = unsafe { ext_0821f760(a0, buf, arg2, a3) };
    if v != 0 {
        return 0;
    }
    unsafe { ext_0820e4aa(a1, buf + 0x00000020, a2, a3) };
    1
}
