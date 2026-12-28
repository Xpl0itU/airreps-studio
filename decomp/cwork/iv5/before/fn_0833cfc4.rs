//! S865 stock function at 0x0833cfc4 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0833/app_fn_0833cfc4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a pop-walk over the list whose cursor word is at
//! a1 + 4: each pop advances the cursor through the
//! current entry's +4 link, with the C's conditional
//! second hop when the popped link lands on the sentinel
//! (list head + 8); the first popped entry's key word at
//! +12 is the reference, each subsequent entry's key is
//! passed to a callee with a 0x24-strided address, and
//! the walk stops, returning the step count, when a key
//! equals the reference), but what the list holds is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0833cf48(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833cfc4(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the list: the
    // unsafe boundary (caller buffers).
    unsafe {
        let wd = |p: u32| core::ptr::read_volatile(p as *const u32);
        if wd(a1) == 0 {
            return 0;
        }
        let sentinel = a1.wrapping_add(8);
        // First pop step, exactly the C's sequence
        // including the conditional second hop via the
        // sentinel.
        let mut nxt = wd(wd(a1.wrapping_add(4)).wrapping_add(4));
        core::ptr::write_volatile(a1.wrapping_add(4) as *mut u32, nxt);
        if nxt == sentinel {
            nxt = wd(sentinel.wrapping_add(4));
            core::ptr::write_volatile(a1.wrapping_add(4) as *mut u32, nxt);
        }
        let refr = wd(wd(a1.wrapping_add(4)).wrapping_add(12));
        let mut i = 0u32;
        loop {
            // The same pop step inside the walk.
            let mut n2 = wd(wd(a1.wrapping_add(4)).wrapping_add(4));
            core::ptr::write_volatile(a1.wrapping_add(4) as *mut u32, n2);
            if n2 == sentinel {
                n2 = wd(sentinel.wrapping_add(4));
                core::ptr::write_volatile(a1.wrapping_add(4) as *mut u32, n2);
            }
            let key = wd(wd(a1.wrapping_add(4)).wrapping_add(12));
            ext_0833cf48(key, 0x24u32.wrapping_mul(i).wrapping_add(a0), 1, a2);
            i = i.wrapping_add(1);
            if refr == key {
                break;
            }
        }
        i
    }
}
