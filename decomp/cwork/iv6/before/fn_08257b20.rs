//! S865 stock function at 0x08257b20 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08257b20.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0820c97c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e03c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e158(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08257594(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08257794(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08257b20(a0: u32, byte_arg: u32, out_ptr: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame; a record is built inside it
    // at frame + 952 and its addresses reach five callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix. Two frame accesses are
    // unaligned in the C (the word read at frame + 961 and
    // the word store at frame + 969, plus the halfword at
    // frame + 965); they use the unaligned helpers, as in
    // the Task IR ports — the frame is private to this
    // call except through the record addresses passed out.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let rec = frame_addr.wrapping_add(952);
        core::ptr::write_volatile(bp.add(960) as *mut u32, 0);
        let t0 = ext_082665c0(rec.wrapping_add(0x0C), 0, 0x0D, ctx);
        core::ptr::write_volatile(bp.add(980), 0x50);
        core::ptr::write_volatile(bp.add(984) as *mut u32, 0xC8);
        core::ptr::write_volatile(bp.add(988) as *mut u32, 0x11);
        core::ptr::write_volatile(bp.add(960), 1);
        ext_08257794(t0, 0, 0xC8, 0x11);
        ext_0820e03c(rec.wrapping_add(0x09), 0, 0x00030D40, 0x11);
        core::ptr::write_volatile(
            bp.add(996) as *mut u32,
            rec.wrapping_add(0x08),
        );
        core::ptr::write_volatile(
            bp.add(956) as *mut u32,
            core::ptr::read_volatile(bp.add(965) as *const u16) as u32,
        );
        core::ptr::write_volatile(
            bp.add(952) as *mut u32,
            core::ptr::read_unaligned(bp.add(961) as *const u32),
        );
        core::ptr::write_unaligned(bp.add(969) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(973), byte_arg as u8);
        ext_08309260(0x08338F98, 0x060B3E30, 0x03, a0);
        let u = ext_0820c97c(rec.wrapping_add(0x1C), 0x060B3E30, 0x03, a0);
        if u == 0 {
            let w2 = ext_0820e158(rec.wrapping_add(0x09), out_ptr, 0x03, a0);
            if w2 == 0 {
                ext_08309260(0x08338F98, 0x060B3ED2, 0x01, out_ptr);
                return 0;
            }
            core::ptr::write_volatile(out_ptr as *mut u32, u);
            return u;
        }
        let t1 = ext_0830a300(0x08338F98, 0x060B3E80, 0x01, u);
        core::ptr::write_volatile(out_ptr as *mut u32, 0);
        if u == 0x03FFFFFA {
            ext_08257594(t1, 0x060B3E80, 0x01, 0x03FFFFFA);
            return 9;
        }
        1
    }
}
