//! S865 stock function at 0x08218d80 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0821/app_fn_08218d80.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a decision tree over the bytes at a0 + 127/+124/+125
//! and the halfword at +124 picks a code — 0x46, 0x44 or
//! 0 — the three bytes are staged into the frame at +1000/+1004/+1008 as the log call's payload,
//! and the code is both logged and returned), but what
//! the bytes classify is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.


#[no_mangle]
pub extern "C" fn fn_08218d80(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile accesses to the frame and the caller record: the unsafe boundary
    // (the frame is the chain's frame model). Only the
    // first 1024 bytes of the frame are zeroed, as in
    // the C.
    unsafe {
        let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
        let bp = frame.as_mut_ptr() as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let ub = |off: u32| core::ptr::read_volatile(a0.wrapping_add(off) as *const u8) as u32;
        let b127 = ub(127);
        let b124 = ub(124);
        let b125 = ub(125);
        let code = if b127 == 0x44 {
            0x46
        } else if b127 == 0x46 {
            0x44
        } else if b124 == 1 {
            0x46
        } else if b124 & 0xFD == 0 {
            0x44
        } else {
            let h = core::ptr::read_volatile(a0.wrapping_add(124) as *const u16) as u32;
            if h == 0x1FF {
                0x46
            } else if h == 0xFF {
                0x44
            } else if b124 >= 5 {
                0
            } else if b125 == 1 {
                0x46
            } else if b125 == 0 {
                0x44
            } else {
                0
            }
        };
        core::ptr::write_volatile(bp.add(1004) as *mut u32, b124);
        core::ptr::write_volatile(bp.add(1008) as *mut u32, b125);
        core::ptr::write_volatile(bp.add(1000) as *mut u32, b127);
        ext_08309260(0x08339484, 0x0607BFE2, 4, code);
        code
    }
}
