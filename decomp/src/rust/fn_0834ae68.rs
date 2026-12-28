//! S865 stock function at 0x0834ae68 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/0834/app_fn_0834ae68.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0834ae10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0834ae68(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; frame + 1000 and frame +
    // 1008 are passed to the second callee, and the slot
    // at frame + 1008 is the return value.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        core::ptr::write_volatile(bp.add(996) as *mut u32, a0);
        let t = ext_0835e52c(a0, a1, a2, a3);
        core::ptr::write_volatile(bp.add(1004) as *mut u16, 0);
        core::ptr::write_volatile(bp.add(1000) as *mut u32, t);
        let b = core::ptr::read_volatile(0x0402445C as *const u8) as u32;
        let w = core::ptr::read_volatile(bp.add(996) as *const u32);
        let u = ext_0834ae10(
            frame_addr.wrapping_add(992).wrapping_add(0x10),
            frame_addr.wrapping_add(992).wrapping_add(8),
            w,
            b,
        );
        if u == 0 {
            let slot = core::ptr::read_volatile(bp.add(1008) as *const u32);
            let slot = ((slot & !0xF0000000) & !0x3) + 4;
            core::ptr::write_volatile(bp.add(1008) as *mut u32, slot);
        }
        core::ptr::read_volatile(bp.add(1008) as *const u32)
    }
}
