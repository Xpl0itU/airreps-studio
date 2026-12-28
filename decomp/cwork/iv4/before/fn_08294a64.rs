//! S865 stock function at 0x08294a64 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/0829/app_fn_08294a64.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285ea8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082943e8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08294a64(obj: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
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
        let d = obj.wrapping_sub(0x1C);
        ext_081fc2e4(0x0830F7C8, 0x0602A368, 1, d);
        if d == 0 {
            ext_081fc7fc(0, 0x060E2AE5 + 0x4E, 0x060E2AE5, 0x2DA);
        }
        let s = ext_08285ea8(d, 0x0602A368, 1, d);
        let b13 = core::ptr::read_volatile((obj + 13) as *const u8) as u32;
        core::ptr::write_volatile(fp.add(984) as *mut u32, 0);
        core::ptr::write_volatile(fp.add(988) as *mut u32, 0);
        core::ptr::write_volatile(fp.add(992) as *mut u32, 0);
        core::ptr::write_volatile(fp.add(996) as *mut u32, 0);
        let rec = fp.add(976) as u32 + 8;
        let mut arg3 = b13;
        if (b13 & 2) != 0 {
            let w8 = core::ptr::read_volatile((obj + 8) as *const u32);
            ext_08283798(rec, w8.wrapping_add(3), 0x10, b13);
            let w8b = core::ptr::read_volatile((obj + 8) as *const u32);
            ext_082824b0(0, w8b, 0x0832E1EF, 0x2E1);
            let b13b = core::ptr::read_volatile((obj + 13) as *const u8) as u32;
            core::ptr::write_volatile((obj + 8) as *mut u32, 0);
            arg3 = b13b & !2;
            core::ptr::write_volatile((obj + 13) as *mut u8, arg3 as u8);
        } else {
            let w8 = core::ptr::read_volatile((obj + 8) as *const u32);
            ext_08283798(rec, w8, 0x10, b13);
        }
        core::ptr::write_volatile(fp.add(976) as *mut u32, s);
        core::ptr::write_volatile(fp.add(980) as *mut u32, rec);
        let u = ext_082943e8(d, 1, fp.add(976) as u32, arg3);
        if u == 0 {
            core::ptr::write_volatile((obj + 4) as *mut u32, 0);
        }
        ext_081fc2e4(0x0830F7C8, 0x0602A331, 1, u);
        u
    }
}
