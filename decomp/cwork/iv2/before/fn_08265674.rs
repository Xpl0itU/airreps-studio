//! S865 stock function at 0x08265674 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/0826/app_fn_08265674.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081f76f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08265674(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    const FLAG: u32 = 0x142404FC;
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
        core::ptr::write_volatile(fp.add(1015) as *mut u8, 0);
        let flag = core::ptr::read_volatile(FLAG as *const u8) as u32;
        if flag != 0 {
            return FLAG;
        }
        core::ptr::write_volatile(FLAG as *mut u8, 1);
        core::ptr::write_volatile(fp.add(1000) as *mut u32, 1);
        let f1000 = fp.add(1000) as u32;
        let t = ext_081f76f4(f1000.wrapping_add(0xF), flag, flag, a0);
        let back = core::ptr::read_volatile(fp.add(1015) as *const u8) as u32;
        core::ptr::write_volatile(fp.add(1000) as *mut u32, back);
        ext_08309260(0x083393F8, 0x060C15D8, 2, t)
    }
}
