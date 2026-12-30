//! S865 stock function at 0x0826378c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0826/app_fn_0826378c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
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
    fn ext_08263764(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Flag bytes consulted by the mode handling.
const FLAG_HI: u32 = 0x142404B0;
const FLAG_LO: u32 = 0x142404AF;

/// Volatile byte read at a raw address (the flag bytes
/// are raw memory at fixed addresses; discarded reads
/// are observable and kept).
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_0826378c(_unused0: u32, value: u32, mode: u32, gate: u32) -> u32 {
    // The two leading reads are discarded in the C;
    // volatile reads are observable, so they are kept.
    let _ = read_u8(FLAG_HI);
    let _ = read_u8(FLAG_LO);
    let mut result = unsafe { ext_08309260(0x08338C18, 0x060C004C, 5, value) };
    if mode == 1 {
        if value == 0x40 {
            let flag = read_u8(FLAG_LO) as u32;
            if flag == 1 {
                return unsafe { ext_08263764(result, 0x060C004C, 5, flag) };
            }
        }
        return result;
    }
    if mode == 2 {
        let flag = read_u8(FLAG_HI) as u32;
        if flag != 0 && ((gate != 0 && value == 0x40) || (gate == 0 && value == 0x20)) {
            let logged = unsafe { ext_08309260(0x08338C18, 0x060C00C4, 1, value) };
            result = unsafe { ext_082630c0(logged, 0x060C00C4, 1, value) };
        }
        write_u8(FLAG_HI, 0);
    }
    result
}
