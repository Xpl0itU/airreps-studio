//! S865 stock function at 0x0826378c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0826/app_fn_0826378c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (two discarded volatile reads of the flag
//! bytes at 0x142404AF/B0, a log call, then mode
//! handling on the third argument: mode 1 returns
//! after a conditional extra read, mode 2 conditionally
//! forwards through a second callee and clears the
//! 0x142404B0 flag), but the modes' meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082630c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Flag bytes consulted by the mode handling.
const FLAG_HI: u32 = 0x142404B0;
const FLAG_LO: u32 = 0x142404AF;

#[no_mangle]
pub extern "C" fn fn_0826378c(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the flag
    // bytes: the unsafe boundary. The two leading
    // reads are discarded in the C; volatile reads are
    // observable, so they are kept.
    unsafe {
        let _ = core::ptr::read_volatile(FLAG_HI as *const u8);
        let _ = core::ptr::read_volatile(FLAG_LO as *const u8);
        let mut ret = ext_08309260(0x08338C18, 0x060C004C, 5, a1);
        if a2 == 1 {
            if a1 == 0x40 {
                let _ = core::ptr::read_volatile(FLAG_LO as *const u8);
            }
            return ret;
        }
        if a2 == 2 {
            let flag = core::ptr::read_volatile(FLAG_HI as *const u8) as u32;
            if flag != 0 && ((a3 != 0 && a1 == 0x40) || (a3 == 0 && a1 == 0x20)) {
                let t = ext_08309260(0x08338C18, 0x060C00C4, 1, a1);
                ret = ext_082630c0(t, 0x060C00C4, 1, a1);
            }
            core::ptr::write_volatile(FLAG_HI as *mut u8, 0);
        }
        ret
    }
}
