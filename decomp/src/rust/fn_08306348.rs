//! S865 stock function at 0x08306348 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0830/app_fn_08306348.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a descriptor is assembled in the frame around +896..+1016 with two 0x7FFFFFFF
//! sentinels and the constant 0xFFFF0208, a word is
//! read from its tail slot, the callee runs over the
//! descriptor with the global at 0x14208D8C, and the
//! byte at the descriptor's head slot is cleared),
//! but the descriptor's role is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08308220(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// Global passed as the callee's first argument.
const GLOBAL_CELL: u32 = 0x14208D8C;

#[no_mangle]
pub extern "C" fn fn_08306348(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile accesses to the frame and the global cell: the unsafe boundary
    // (fixed addresses; the frame is the chain's frame
    // model). Only the first 1024 bytes are zeroed, as
    // in the C.
    unsafe {
        let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
        let bp = frame.as_mut_ptr() as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let tail = frame_addr + 1012;
        core::ptr::write_volatile(bp.add(904) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(920) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(924) as *mut u32, 0x7FFFFFFF);
        core::ptr::write_volatile(bp.add(912) as *mut u32, 0x7FFFFFFF);
        let w = core::ptr::read_volatile(tail as *const u32);
        let next = tail + 4;
        core::ptr::write_volatile(bp.add(916) as *mut u32, 0xFFFF0208);
        core::ptr::write_volatile(bp.add(900) as *mut u32, next);
        let global = core::ptr::read_volatile(GLOBAL_CELL as *const u32);
        let v = ext_08308220(global, frame_addr + 904, w, next);
        let slot = core::ptr::read_volatile(bp.add(904) as *const u32);
        core::ptr::write_volatile(slot as *mut u8, 0);
        v
    }
}
