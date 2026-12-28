//! S865 stock function at 0x0824b16c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0824/app_fn_0824b16c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a one-shot initialisation guarded by the flag byte at
//! 0x1423AE24: a log call fires only when the flag is
//! already set; three 6-byte constant strings are copied
//! into the frame record at +992, a callee validates the
//! first slot over an 0x12 range, and the flag is set only
//! when that validation returns zero), but what the
//! strings or the flag represent is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08255668(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One-shot flag byte.
const FLAG: u32 = 0x1423AE24;

#[no_mangle]
pub extern "C" fn fn_0824b16c(_a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame record
    // and the flag byte: the unsafe boundary (fixed
    // address; the frame is the chain's frame model).
    // Only the first 1024 bytes of the frame are zeroed,
    // as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        if core::ptr::read_volatile(FLAG as *const u8) != 0 {
            ext_08309260(0x08339008, 0x060A5E07, 0, a3);
        }
        let rec = (bp as u32).wrapping_add(992);
        ext_08309de0(rec.wrapping_add(4), 0x1423AE32, 6, a3);
        ext_08309de0(rec.wrapping_add(10), 0x1423AE7E, 6, a3);
        ext_08309de0(rec.wrapping_add(16), 0x1423AECA, 6, a3);
        let res = ext_08255668(0x16, 0, rec.wrapping_add(4), 0x12);
        if res == 0 {
            core::ptr::write_volatile(FLAG as *mut u8, 1);
        }
        res
    }
}
