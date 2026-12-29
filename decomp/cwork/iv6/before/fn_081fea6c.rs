//! S865 stock function at 0x081fea6c — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081fea6c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081fd5b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fea68(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fec5c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081feca4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fed7c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff084(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820204c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f908(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221220(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08275060(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081fea6c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the word at frame + 984 and
    // the record built at frame + 992 are visible to
    // callees, exactly as in the C.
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
        core::ptr::write_volatile(0x14231F40 as *mut u32, a1);
        let o = ext_081fd5b8(a0, a1, a2, a3);
        let w4 = core::ptr::read_volatile(o.wrapping_add(4) as *const u32);
        core::ptr::write_volatile(bp.add(984) as *mut u32, w4);
        ext_08309260(0x08338C50, 0x0605EEF6, 2, a1);
        let u = ext_0821f908(a0, a1, 2, a1);
        let v = ext_0820204c(u, a1, 2, a1);
        if v != 2 {
            let w = ext_08221220(v, a1, 2, a1);
            if w == 0 {
                return 0xD;
            }
        }
        let mut obj = ext_081fed7c(1, a0, 2, a1);
        let mut arg2: u32 = 2;
        let mut arg3: u32 = a1;
        if obj == 0 {
            core::ptr::write_volatile(bp.add(992) as *mut u32, 0);
            core::ptr::write_volatile(bp.add(996) as *mut u16, 0);
            obj = ext_081fed7c(1, frame_addr.wrapping_add(992), 2, a1);
            if obj == 0 {
                obj = ext_081feca4(0, frame_addr.wrapping_add(992), 2, a1);
                if obj == 0 {
                    return 0xD;
                }
                ext_08309260(0x08338C50, 0x0605EF4A, 0, a1);
                let b18 = core::ptr::read_volatile(obj.wrapping_add(18) as *const u8) as u32;
                if b18 == 3 {
                    ext_08275060(obj.wrapping_add(0xC), 0x0605EF4A, 0, b18);
                }
                ext_081fec5c(0, obj, 0, b18);
            }
            ext_0820c1fc(obj, 0, 0x34, a1);
            ext_0820c1e6(obj.wrapping_add(0xC), a0, 6, a1);
            let b36 = core::ptr::read_volatile(obj.wrapping_add(36) as *const u8) as u32;
            let nb = b36 | 0x20;
            core::ptr::write_volatile(obj.wrapping_add(36) as *mut u8, nb as u8);
            arg2 = 6;
            arg3 = nb;
        }
        let t = ext_081fea68(a0, a1, arg2, arg3);
        if t == 0 {
            let b36 = core::ptr::read_volatile(obj.wrapping_add(36) as *const u8) as u32;
            core::ptr::write_volatile(obj.wrapping_add(18) as *mut u8, 1);
            core::ptr::write_volatile(
                obj.wrapping_add(36) as *mut u8,
                (b36 & !0x20) as u8,
            );
            return 0xD;
        }
        ext_081ff084(0, 0, arg2, arg3);
        1
    }
}
