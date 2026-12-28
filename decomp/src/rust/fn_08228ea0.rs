//! S865 stock function at 0x08228ea0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0822/app_fn_08228ea0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a mode byte dispatch: mode 2 forwards to a
//! callee, modes 0/1 build a cleared frame record and
//! descriptor and run an init sequence, and both paths
//! converge on a shared epilogue), but the mode's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_0822644c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082fd5d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Mode byte cell (read at +1) and its neighbours.
const MODE: u32 = 0x142352CD;
const FLAG_A: u32 = 0x142352C0;
const FLAG_B: u32 = 0x142352C1;

#[no_mangle]
pub extern "C" fn fn_08228ea0(_a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame: record at +808,
    // descriptor at +792, staged byte at +892. The
    // frame is part of the chain's frame model, so it
    // stays a raw buffer; only the first 1024 bytes
    // are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame and
    // the fixed cells: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let mode = core::ptr::read_volatile(MODE as *const u8) as u32;
        if mode > 1 {
            if mode == 2 {
                ext_082fd5d0(0, a1, a2, mode - 1);
            }
        } else {
            let rec = frame_addr.wrapping_add(808);
            ext_082665c0(rec, 0, 0xC0, mode);
            let flag = core::ptr::read_volatile(FLAG_A as *const u8) as u32;
            core::ptr::write_volatile(bp.add(892), flag as u8);
            ext_08309260(0x08338908, 0x0608EEE0, 1, flag);
            core::ptr::write_volatile(bp.add(796) as *mut u32, 0);
            core::ptr::write_volatile(bp.add(800) as *mut u32, 0);
            core::ptr::write_volatile(bp.add(792) as *mut u32, rec);
            ext_0822644c(1, 0, 0, 0x15);
            core::ptr::write_volatile(FLAG_A as *mut u8, 0);
        }
        core::ptr::write_volatile(FLAG_B as *mut u8, 0);
        let mode_now = core::ptr::read_volatile(MODE as *const u8) as u32;
        ext_08309260(0x08338908, 0x0608EF1F, 1, mode_now);
        0
    }
}
