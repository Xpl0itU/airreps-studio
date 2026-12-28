//! S865 stock function at 0x081f7560 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081f7560.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081f7474(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn pack_frame_record__081f7560(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]). The reads at frame + 1024
    // and above are the render's stack-passed argument
    // reads, transcribed verbatim, as are the record
    // stores below that line.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let f1008 = core::ptr::read_volatile(bp.add(1040) as *const u8) as u32;
        core::ptr::write_volatile(bp.add(1008) as *mut u32, f1008);
        let f1004 = core::ptr::read_volatile(bp.add(1036) as *const u8) as u32;
        core::ptr::write_volatile(bp.add(1004) as *mut u32, f1004);
        core::ptr::write_volatile(bp.add(1000) as *mut u32, 2);
        let f996 = core::ptr::read_volatile(bp.add(1032) as *const u16) as u32;
        core::ptr::write_volatile(bp.add(996) as *mut u32, f996);
        let f992 = core::ptr::read_volatile(bp.add(1028) as *const u8) as u32;
        core::ptr::write_volatile(bp.add(992) as *mut u32, f992);
        core::ptr::write_volatile(bp.add(984) as *mut u32, a3);
        let f988 = core::ptr::read_volatile(bp.add(1024) as *const u8) as u32;
        core::ptr::write_volatile(bp.add(988) as *mut u32, f988);
        ext_081f7474(a0, a1, a2, 1)
    }
}
