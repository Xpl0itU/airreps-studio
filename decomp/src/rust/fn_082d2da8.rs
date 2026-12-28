//! S865 stock function at 0x082d2da8 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082d2da8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (two symmetric halves over the object at a1: while the
//! halfword at +8 is nonzero, a pending word at +12 is
//! flushed through a callee (with a log call when set) and
//! the halfword cleared on success; then, while the byte
//! at +16 is set, the word at +36 is flushed the same way
//! through the other callee with the byte at +32, and the
//! byte cleared on success; both halves reload the fields
//! they test), but what the object or the flushes
//! represent is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d189e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082d2da8(a0: u32, obj: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the object: the
    // unsafe boundary (caller buffer).
    unsafe {
        if core::ptr::read_volatile(obj.wrapping_add(8) as *const u16) != 0 {
            let w = core::ptr::read_volatile(obj.wrapping_add(12) as *const u32);
            if w != 0 {
                ext_08267dd4(0x0832E881, 0x08330730, 0x0365, w);
            }
            let v = ext_08309bb0(
                core::ptr::read_volatile(obj.wrapping_add(8) as *const u16) as u32,
                1,
                a2,
                w,
            );
            core::ptr::write_volatile(obj.wrapping_add(12) as *mut u32, v);
            if v == 0 {
                return 0;
            }
            core::ptr::write_volatile(obj.wrapping_add(8) as *mut u16, 0);
        }
        if core::ptr::read_volatile(obj.wrapping_add(16) as *const u8) == 0 {
            return 1;
        }
        let w2 = core::ptr::read_volatile(obj.wrapping_add(36) as *const u32);
        if w2 != 0 {
            ext_08267dd4(0x0832E881, 0x08330730, 0x036F, w2);
        }
        let v2 = ext_082d189e(
            a0,
            core::ptr::read_volatile(obj.wrapping_add(32) as *const u8) as u32,
            a2,
            w2,
        );
        core::ptr::write_volatile(obj.wrapping_add(36) as *mut u32, v2);
        if v2 == 0 {
            return 0;
        }
        core::ptr::write_volatile(obj.wrapping_add(16) as *mut u8, 0);
        1
    }
}
