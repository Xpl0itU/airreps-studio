//! S865 stock function at 0x0835833c — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/app_fn_0835833c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_0834bc10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834c2fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e4e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e6f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e814(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ea44(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0835833c(obj: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's frame is a static _frame[2048]; the port
    // uses the pilot's stack frame ([u32; 512] here,
    // first 1024 bytes zeroed with the C's volatile
    // loop) — the chain relativises frame addresses, as
    // for every other frame port in the pilot. FFI
    // calls: the chain binds each ext_ name to the
    // stock callee.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut p = fp;
        while p < fp.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
        let fb = fp.add(960) as u32;
        let mut r0v = obj;
        let mut r2v = a2;
        let mut r3v = core::ptr::read_volatile((obj + 347) as *const u8) as u32;
        let enter = (r3v != 0)
            || ((core::ptr::read_volatile((obj + 52) as *const i8)) < 0);
        if enter {
            let b46 = core::ptr::read_volatile((obj + 46) as *const u8) as u32;
            if b46 == 0 {
                return r0v;
            }
            let p16 = core::ptr::read_volatile((obj + 16) as *const u32);
            let h10 = core::ptr::read_volatile((p16 + 10) as *const u16) as u32;
            core::ptr::write_volatile(fp.add(964) as *mut u32, b46);
            core::ptr::write_volatile(fp.add(960) as *mut u32,
                core::ptr::read_volatile((obj + 44) as *const u8) as u32);
            r2v = core::ptr::read_volatile(obj as *const u8) as u32;
            r0v = ext_0835e4e0(0x060CD8D9, 4, r2v, h10);
            r3v = h10;
        }
        let p16b = core::ptr::read_volatile((obj + 16) as *const u32);
        r0v = ext_0835e814(p16b.wrapping_add(0x6C), fb.wrapping_add(8),
                           r2v, r3v);
        let self40 = obj.wrapping_add(0x40);
        r0v = ext_0835ea44(self40, fb.wrapping_add(8), fb.wrapping_add(16),
                           r3v);
        let cell = core::ptr::read_volatile(fp.add(976) as *const u32);
        if cell > 4 {
            return r0v;
        }
        if core::ptr::read_volatile((obj + 44) as *const u8) != 0 {
            return r0v;
        }
        let p16c = core::ptr::read_volatile((obj + 16) as *const u32);
        let w112 = core::ptr::read_volatile((p16c + 112) as *const u32);
        let h108 = core::ptr::read_volatile((p16c + 108) as *const u16) as u32;
        core::ptr::write_volatile(fp.add(996) as *mut u16, h108 as u16);
        core::ptr::write_volatile(fp.add(992) as *mut u32, w112);
        core::ptr::write_volatile(fp.add(1000) as *mut u32, 2);
        core::ptr::write_volatile(fp.add(1004) as *mut u16, 0x4E2);
        r0v = ext_0835ea44(self40, fb.wrapping_add(32), fb.wrapping_add(24),
                           0x4E2);
        r0v = ext_0834bc10(core::ptr::read_volatile(obj as *const u8) as u32,
                           fb.wrapping_add(32), fb.wrapping_add(24), 0x4E2);
        core::ptr::write_volatile(fp.add(960) as *mut u32,
            core::ptr::read_volatile(obj as *const u8) as u32);
        r0v = ext_0834c2fc(fb.wrapping_add(24), fb.wrapping_add(32), self40,
                           fb.wrapping_add(40));
        r0v = ext_0835e6f4(0x82, obj.wrapping_add(80), self40,
                           fb.wrapping_add(40));
        let h322 = core::ptr::read_volatile((obj + 322) as *const u16) as u32;
        core::ptr::write_volatile((obj + 44) as *mut u8, 1);
        if h322 > 1 {
            core::ptr::write_volatile((obj + 46) as *mut u8, 1);
            return r0v;
        }
        if core::ptr::read_volatile((obj + 1) as *const u8) == 8 {
            core::ptr::write_volatile((obj + 46) as *mut u8, 1);
        }
        r0v
    }
}
