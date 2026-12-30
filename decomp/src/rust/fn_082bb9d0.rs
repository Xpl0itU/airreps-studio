//! S865 stock function at 0x082bb9d0 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/082b/app_fn_082bb9d0.c`.
//!
//! What it does (traced from the body): runs a setup callee
//! on the object, then a query callee with mode 2. If the
//! object's byte at +5 is 1 and the byte at +128 is also 1,
//! or if byte +5 is not 1 but the byte at +116 is 1, it
//! runs the query callee again with mode 1 (and the byte
//! at +5 as the fourth argument) and returns the object
//! pointer. On the other paths it returns the mode-2
//! query's result.

#![no_std]

extern "C" {
    fn ext_082bb9ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0e64(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bb96c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bb986(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082bb9d0(obj: u32, word1: u32, word2: u32, ctx: u32) -> u32 {
    // FFI setup and mode-2 query calls: the unsafe
    // boundary, as in the C. The chain binds each ext_
    // name to the stock callee.
    let queried = unsafe {
        ext_082bb9ac(obj, word1, word2, ctx);
        ext_082d0e64(obj, 0x02, word2, ctx)
    };
    // Volatile read of the object's mode byte at +5: the
    // unsafe boundary.
    let mode_byte = unsafe { core::ptr::read_volatile(obj.wrapping_add(5) as *const u8) } as u32;
    if mode_byte == 1 {
        // Volatile read of the object's byte at +128: the
        // unsafe boundary.
        let far_byte = unsafe { core::ptr::read_volatile(obj.wrapping_add(128) as *const u8) } as u32;
        if far_byte != 1 {
            return queried;
        }
    } else {
        // Volatile read of the object's byte at +116: the
        // unsafe boundary.
        let mid_byte = unsafe { core::ptr::read_volatile(obj.wrapping_add(116) as *const u8) } as u32;
        if mid_byte != 1 {
            return queried;
        }
    }
    // FFI mode-1 query call: the unsafe boundary.
    unsafe {
        ext_082d0e64(obj, 0x01, word2, mode_byte);
    }
    // SAFETY: FFI call to the chain-bound callee (stock's exit
    // tail call: clears the gating byte, then runs the shared
    // continuation; only obj is read by either target).
    unsafe {
        if mode_byte == 1 {
            ext_082bb986(obj, obj, word2, mode_byte)
        } else {
            ext_082bb96c(obj, obj, word2, mode_byte)
        }
    }
}
