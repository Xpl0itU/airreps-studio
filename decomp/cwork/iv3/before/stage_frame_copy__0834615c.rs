//! S865 stock function at 0x0834615c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0834/app_fn_0834615c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — stages a copy in
//! the frame: when the count argument (a3) exceeds
//! 0x14 the entry value is returned untouched.
//! Otherwise that many words are copied from the
//! pointer held in the frame's stack-argument slot
//! (+1024) into the frame at +920, a descriptor is
//! built at frame + 880 (self + 8, the data pointer
//! at +904, the byte count at +908, zero at +912),
//! and the consumer callee runs with operation 0x11.

#![no_std]

extern "C" {
    fn ext_083460a8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn stage_frame_copy__0834615c(a0: u32, a1: u32, a2: u32, count: u32) -> u32 {
    // The C's 2048-byte frame: descriptor at +880,
    // staged copy at +920, source pointer in the
    // stack-argument slot at +1024. The frame is part
    // of the chain's frame model, so it stays a raw
    // buffer; only the first 1024 bytes are zeroed,
    // as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI call and volatile accesses to the frame and
    // the caller-supplied source: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        if count > 0x14 {
            return a0;
        }
        let src = core::ptr::read_volatile(bp.add(1024) as *const u32);
        let sp = src as *const u32;
        let dst = bp.add(920) as *mut u32;
        for i in 0..count as usize {
            let v = core::ptr::read_volatile(sp.add(i));
            core::ptr::write_volatile(dst.add(i), v);
        }
        core::ptr::write_volatile(bp.add(912) as *mut u32, 0);
        core::ptr::write_volatile(bp.add(880) as *mut u32, frame_addr.wrapping_add(888));
        core::ptr::write_volatile(bp.add(904) as *mut u32, frame_addr.wrapping_add(920));
        core::ptr::write_volatile(bp.add(908) as *mut u32, count << 2);
        ext_083460a8(a0, a1, 0x11, a2)
    }
}
