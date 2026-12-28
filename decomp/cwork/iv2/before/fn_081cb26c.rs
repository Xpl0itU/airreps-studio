//! S865 stock function at 0x081cb26c — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/081c/app_fn_081cb26c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081cc530(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cc65c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ccc78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309030(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cb26c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; the two-word record at
    // frame + 992 is rebuilt per entry and passed to the
    // first per-entry callee.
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
        let mut ret = a0;
        let mut i: u32 = 0;
        while i != 3 {
            let c = core::ptr::read_volatile(0x14209056u32.wrapping_add(i) as *const u8) as u32;
            if c != 0 {
                let v = core::ptr::read_volatile(0x0830C21Cu32.wrapping_add(i) as *const u8) as u32;
                core::ptr::write_volatile(
                    0x1420904Cu32.wrapping_add(i) as *mut u8,
                    i as u8,
                );
                core::ptr::write_volatile(bp.add(992), 0x02);
                core::ptr::write_volatile(bp.add(996) as *mut u32, 0);
                ext_081cc65c(v, frame_addr.wrapping_add(992), c, 0);
                ext_081cc530(v, 0x081CB2D5, 0x1420904Cu32.wrapping_add(i), 0);
                ext_08309030(v, 0x081CB2D5, 0x1420904Cu32.wrapping_add(i), 0);
                let b = core::ptr::read_volatile(0x0830C23Bu32.wrapping_add(i) as *const u8) as u32;
                ret = ext_081ccc78(b, 0x081CB2D5, 0x1420904Cu32.wrapping_add(i), 0x0830C23B);
            }
            i += 1;
        }
        ret
    }
}
