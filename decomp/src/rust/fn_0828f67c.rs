//! S865 stock function at 0x0828f67c — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_0828f67c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828e7c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f420(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f67c(obj: u32, value: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop.
    // FFI calls: the chain binds each ext_ name to the
    // stock callee.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut p = fp;
        while p < fp.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
        let b45 = core::ptr::read_volatile((obj + 45) as *const u8) as u32;
        let b41 = core::ptr::read_volatile((obj + 41) as *const u8) as u32;
        let b65 = core::ptr::read_volatile((obj + 65) as *const u8) as u32;
        if b45 != 1 || b65 == 0 || (b41 != 2 && b41 != 4) {
            ext_081fc310(0x0830F7D5, 0x06035040, 3, b45);
            return 0x03FFFFF1;
        }
        if b41 == 2 {
            let hw = core::ptr::read_volatile((0x14241904u32 + 8) as *const u16);
            core::ptr::write_volatile((obj + 66) as *mut u16, hw);
        }
        core::ptr::write_volatile(fp.add(996) as *mut u32, value);
        let hw2 = core::ptr::read_volatile((obj + 66) as *const u16) as u32;
        core::ptr::write_volatile(fp.add(992) as *mut u32, hw2);
        ext_081fc310(0x0830F7D5, 0x06034FD4, 3, b41);
        core::ptr::write_volatile((obj + 66) as *mut u16, value as u16);
        let t = ext_0828e7c0(obj.wrapping_add(0x30), 0x06034FD4, 3, b41);
        core::ptr::write_volatile(fp.add(1004) as *mut u8, t as u8);
        core::ptr::write_volatile(fp.add(1006) as *mut u16, value as u16);
        ext_0828f420(obj, 0xD, fp.add(992) as u32 + 12, b41)
    }
}
