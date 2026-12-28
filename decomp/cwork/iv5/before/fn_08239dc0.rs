//! S865 stock function at 0x08239dc0 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_08239dc0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (guarded by the object at a0 existing and its byte at
//! +25 equalling 3: fields are copied from the object
//! reached through the pointer at +28 into a0's slots at
//! +44/+48; when the flag byte at +24 is set the word at
//! +68 lands at +84 directly, otherwise a clamped range
//! starting at the word at +92 with length the unsigned
//! minimum of the +68 word and the word at +80 is handed
//! to the callee and the +80 word is reduced by the taken
//! length), but what the objects or the range represent
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_083056c4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08239dc0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile accesses to the caller
    // objects: the unsafe boundary.
    unsafe {
        if a0 == 0 {
            return 0xFFFFFFFF;
        }
        if core::ptr::read_volatile(a0.wrapping_add(25) as *const u8) != 3 {
            return 0xFFFFFFFF;
        }
        let q = core::ptr::read_volatile(a0.wrapping_add(28) as *const u32);
        let flag = core::ptr::read_volatile(a0.wrapping_add(24) as *const u8) as u32;
        let b58 = core::ptr::read_volatile(q.wrapping_add(58) as *const u8) as u32;
        let w68 = core::ptr::read_volatile(q.wrapping_add(68) as *const u32);
        core::ptr::write_volatile(a0.wrapping_add(44) as *mut u8, b58 as u8);
        let w60 = core::ptr::read_volatile(q.wrapping_add(60) as *const u32);
        core::ptr::write_volatile(a0.wrapping_add(48) as *mut u32, w60);
        if flag != 0 {
            core::ptr::write_volatile(a0.wrapping_add(84) as *mut u32, w68);
            return 0;
        }
        let lo = core::ptr::read_volatile(a0.wrapping_add(80) as *const u32);
        let hi = core::ptr::read_volatile(a0.wrapping_add(92) as *const u32);
        let take = if w68 >= lo { lo } else { w68 };
        ext_083056c4(
            hi,
            hi.wrapping_add(take),
            lo.wrapping_sub(take),
            w60,
        );
        let cur = core::ptr::read_volatile(a0.wrapping_add(80) as *const u32);
        core::ptr::write_volatile(a0.wrapping_add(80) as *mut u32, cur.wrapping_sub(take));
        0
    }
}
