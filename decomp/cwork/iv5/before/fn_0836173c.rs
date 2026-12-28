//! S865 stock function at 0x0836173c — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0836/app_fn_0836173c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a predicate over the object at a0: the tag byte's bits
//! select between two field checks and a walk over the
//! linked list reached through the pointer at +564, from
//! index (tag byte) up to the count byte, clearing the
//! result if any visited node's byte at +1 has bit 0
//! clear), but what the predicate decides is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[no_mangle]
pub extern "C" fn fn_0836173c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile reads of the caller-supplied object and
    // its linked list: the unsafe boundary.
    unsafe {
        let tag = core::ptr::read_volatile(a0 as *const u8) as u32;
        if (tag & 6) == 6 {
            return 1;
        }
        if (tag & 0x11) != 0 {
            if core::ptr::read_volatile(a0.wrapping_add(224) as *const u32) != 0 {
                return 0;
            }
            if core::ptr::read_volatile(a0.wrapping_add(8) as *const u32) > 6 {
                return 1;
            }
            return if core::ptr::read_volatile(a0.wrapping_add(12) as *const u32) != 0 {
                1
            } else {
                0
            };
        }
        let list = core::ptr::read_volatile(a0.wrapping_add(564) as *const u32);
        let mut cur = core::ptr::read_volatile(list.wrapping_add(68) as *const u32);
        let cnt = core::ptr::read_volatile(list.wrapping_add(6) as *const u8) as u32;
        let mut i = tag;
        let mut ret = 1u32;
        loop {
            if cnt <= (i & 0xFF) {
                return ret;
            }
            let node_flag = core::ptr::read_volatile(cur.wrapping_add(1) as *const u8) as u32;
            cur = core::ptr::read_volatile(cur.wrapping_add(568) as *const u32);
            if (node_flag & 1) == 0 {
                ret = 0;
            }
            i = i.wrapping_add(1);
        }
    }
}
