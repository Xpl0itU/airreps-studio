//! S865 stock function at 0x082d4cc8 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d4cc8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (initialises the structure at 0x04297350: a callee
//! clears 0x3D0 bytes, two link pairs at +212/+216 and
//! +220/+224 are made self-referential, then six nodes at
//! a 0x2C stride are threaded into the list whose head
//! word is at +212 — each step writes the new node into
//! the previous head's +4 and re-reads the head word
//! exactly as the C does), but what the structure is is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Structure base.
const BASE: u32 = 0x04297350;

#[no_mangle]
pub extern "C" fn fn_082d4cc8(_a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI call and volatile accesses to the fixed
    // structure and the nodes threaded through it: the
    // unsafe boundary (fixed addresses).
    unsafe {
        let wd = |off: u32| core::ptr::read_volatile(BASE.wrapping_add(off) as *const u32);
        let st = |off: u32, val: u32| {
            core::ptr::write_volatile(BASE.wrapping_add(off) as *mut u32, val)
        };
        ext_082665c0(BASE, 0, 0x3D0, a3);
        let link = BASE.wrapping_add(0xD4);
        st(212, link);
        st(216, link);
        let link2 = BASE.wrapping_add(0xDC);
        st(220, link2);
        st(224, link2);
        let mut cur = BASE;
        let mut i = 7u32;
        loop {
            i = i.wrapping_sub(1) & 0xFF;
            let slot = cur.wrapping_add(0x1C);
            if i == 0 {
                break;
            }
            cur = cur.wrapping_add(0x2C);
            core::ptr::write_volatile(slot.wrapping_add(16) as *mut u32, cur);
            core::ptr::write_volatile(slot.wrapping_add(20) as *mut u32, cur);
            let head = wd(212);
            core::ptr::write_volatile(slot.wrapping_add(16) as *mut u32, head);
            core::ptr::write_volatile(slot.wrapping_add(20) as *mut u32, link);
            core::ptr::write_volatile(head.wrapping_add(4) as *mut u32, cur);
            st(212, cur);
            cur = slot;
        }
        BASE
    }
}
