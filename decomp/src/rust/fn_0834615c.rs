//! S865 stock function at 0x0834615c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0834/app_fn_0834615c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_083460a8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0834615c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the word at frame + 1024,
    // above its own saved slots, is the copy source —
    // that read is transcribed verbatim.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI call and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        if a3 > 0x14 {
            return a0;
        }
        let src = core::ptr::read_volatile(bp.add(1024) as *const u32);
        let end = src.wrapping_add(a3 << 2);
        let mut dst = frame_addr.wrapping_add(880).wrapping_add(0x28);
        let mut cur = src;
        while cur != end {
            let v = core::ptr::read_volatile(cur as *const u32);
            core::ptr::write_volatile(dst as *mut u32, v);
            cur = cur.wrapping_add(4);
            dst = dst.wrapping_add(4);
        }
        core::ptr::write_volatile(bp.add(912) as *mut u32, 0);
        let self_base = frame_addr.wrapping_add(880);
        core::ptr::write_volatile(bp.add(880) as *mut u32, self_base.wrapping_add(8));
        core::ptr::write_volatile(bp.add(904) as *mut u32, self_base.wrapping_add(0x28));
        core::ptr::write_volatile(bp.add(908) as *mut u32, a3 << 2);
        ext_083460a8(a0, a1, 0x11, a2)
    }
}
