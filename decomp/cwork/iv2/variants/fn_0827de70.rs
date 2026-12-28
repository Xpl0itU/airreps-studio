//! S865 stock function at 0x0827de70 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0827/app_fn_0827de70.c`.
//!
//! What it does (traced from the body): a fixed setup
//! sequence over the caller's object. Two callees run with
//! all four arguments; a third runs four times over the
//! sub-objects at object + 0x24/+0x28 (second slot 0) and
//! +0x2C/+0x30 (second slot 1). Three guarded blocks then
//! follow the words at object + 60, +52 and +56: each
//! nonzero word triggers a reporting callee (word − 0x1C,
//! with tags 0x65B/0x65F/0x663) and replaces the tracked
//! fourth argument (the C rewrite's r3 flow, tracked here
//! as tracked_tail) with that tag. A final callee runs on
//! object + 0x24 with the tracked tail, bit 0x4000 of the
//! halfword at object + 20 is cleared, and the final
//! callee's result is returned.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827cfdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827d050(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827de4c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0827de70(obj: u32, word1: u32, word2: u32, ctx: u32) -> u32 {
    // FFI setup sequence: the unsafe boundary, as in the C.
    // The chain binds each ext_ name to the stock callee.
    unsafe {
        ext_0827cfdc(obj, word1, word2, ctx);
        ext_0827d050(obj, word1, word2, ctx);
        ext_0827de4c(obj.wrapping_add(0x24), 0, word2, ctx);
        ext_0827de4c(obj.wrapping_add(0x28), 0, word2, ctx);
        ext_0827de4c(obj.wrapping_add(0x2C), 1, word2, ctx);
        ext_0827de4c(obj.wrapping_add(0x30), 1, word2, ctx);
    }
    // The tracked fourth argument the three guarded blocks
    // may replace, as the C rewrite tracks it.
    let mut tracked_tail = ctx;
    // Volatile word read at +60 and its guarded call: the
    // unsafe boundary.
    let word60 = unsafe { core::ptr::read_volatile(obj.wrapping_add(60) as *const u32) };
    if word60 != 0 {
        unsafe {
            ext_082824b0(1, word60.wrapping_sub(0x1C), 0x0832CD8E, 0x65B);
        }
        tracked_tail = 0x65B;
    }
    // Volatile word read at +52 and its guarded call: the
    // unsafe boundary.
    let word52 = unsafe { core::ptr::read_volatile(obj.wrapping_add(52) as *const u32) };
    if word52 != 0 {
        unsafe {
            ext_082824b0(0, word52.wrapping_sub(0x1C), 0x0832CD8E, 0x65F);
        }
        tracked_tail = 0x65F;
    }
    // Volatile word read at +56 and its guarded call: the
    // unsafe boundary.
    let word56 = unsafe { core::ptr::read_volatile(obj.wrapping_add(56) as *const u32) };
    if word56 != 0 {
        unsafe {
            ext_082824b0(0, word56.wrapping_sub(0x1C), 0x0832CD8E, 0x663);
        }
        tracked_tail = 0x663;
    }
    // FFI final call and the volatile halfword bit clear:
    // the unsafe boundary.
    unsafe {
        let produced = ext_082665c0(obj.wrapping_add(0x24), 0, 0x38, tracked_tail);
        let half = core::ptr::read_volatile(obj.wrapping_add(20) as *const u16);
        core::ptr::write_volatile(
            obj.wrapping_add(20) as *mut u16,
            half & !0x4000u16,
        );
        produced
    }
}
