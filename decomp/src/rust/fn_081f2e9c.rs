//! S865 stock function at 0x081f2e9c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081f2e9c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a first callee's result is logged, a fixed-size object
//! is obtained from an allocator-style callee keyed by a
//! global byte, and on success the object's header is
//! initialised: zeroed bytes, a 2 at +1 and the low
//! halfword of a0 at +2), but what the object is is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081f4214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fdb00(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f2e9c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the allocated
    // object and the global byte: the unsafe boundary
    // (caller buffers, fixed address).
    unsafe {
        let u = ext_081fdb00(a0, a1, a2, a3);
        ext_08309260(0x083393DC, 0x06023E34, 0x08, u);
        let v = ext_081f4214(
            0x5B,
            0x0E15,
            0x0B,
            core::ptr::read_volatile(0x14230E60u32 as *const u8) as u32,
        );
        if v == 0 {
            return 0;
        }
        core::ptr::write_volatile(v as *mut u8, 0);
        core::ptr::write_volatile(v.wrapping_add(1) as *mut u8, 2);
        core::ptr::write_volatile(v.wrapping_add(2) as *mut u16, a0 as u16);
        for off in 4..11u32 {
            core::ptr::write_volatile(v.wrapping_add(off) as *mut u8, 0);
        }
        v
    }
}
