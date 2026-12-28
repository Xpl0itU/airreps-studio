//! S865 stock function at 0x0833bed8 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0833/app_fn_0833bed8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_0833fe90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833ff10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08340170(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833bed8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the render reads its
    // stack-passed arguments from frame + 1024 and above
    // and builds a record below that line — every read
    // and store transcribed verbatim rather than modelled.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let ptr = core::ptr::read_volatile(0x14240554 as *const u32);
        let state_byte = core::ptr::read_volatile((ptr as *mut u8).add(28)) as u32;
        if state_byte == 1 {
            return a0;
        }
        let r = ext_0833ff10(a0, a1, a2, state_byte);
        if r < 0x4B8 {
            ext_0833fe90(0x08329C3E, 0x08329B92, 0x7A6, state_byte);
        }
        let v1028 = core::ptr::read_volatile(bp.add(1028) as *const u32);
        core::ptr::write_volatile(bp.add(992) as *mut u32, v1028);
        let w = core::ptr::read_volatile(bp.add(1024) as *const u32);
        let self_ref = frame_addr.wrapping_add(984).wrapping_add(0x34);
        core::ptr::write_volatile(bp.add(984) as *mut u32, self_ref);
        core::ptr::write_volatile(bp.add(988) as *mut u32, w);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, self_ref);
        let v1032 = core::ptr::read_volatile(bp.add(1032) as *const u32);
        ext_08340170(a0, a1, a3, v1032)
    }
}
