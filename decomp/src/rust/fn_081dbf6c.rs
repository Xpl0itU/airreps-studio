//! S865 stock function at 0x081dbf6c — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/081d/app_fn_081dbf6c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081db8ac(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_081db9f0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_081dba0c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_08309260(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081dbf6c(_a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    const G: u32 = 0x1420A6B4;
    // FFI calls: the chain binds each ext_ name to the
    // stock callee; calling them is the unsafe boundary.
    unsafe { ext_081dba0c(1, 0, a2, a3) };
    // Volatile byte load at G+16, as the C performs it.
    let b16 = unsafe { core::ptr::read_volatile((G + 16) as *const u8) } as u32;
    unsafe {
        ext_081db8ac(0, b16, a2, G);
        ext_081dba0c(1, 1, a2, G);
        ext_081db9f0(1, 1, a2, G);
    }
    let t = unsafe { ext_08309260(0x08338DBC, 0x0600F156, 0, G) };
    // Volatile loads/stores through fixed addresses,
    // mirroring the C's access pattern exactly.
    let flag = unsafe { core::ptr::read_volatile(0x1420A7DB as *const u8) } as u32;
    if flag & 1 == 0 {
        return t;
    }
    let v = unsafe { core::ptr::read_volatile(0x1420A39D as *const u8) } as u32;
    if v == 0 {
        // Load performed for its effect in the C; the
        // value is discarded there too.
        let _ = unsafe { core::ptr::read_volatile((0x1420A7DB + 1) as *const u8) };
        return 0;
    }
    unsafe {
        let base = core::ptr::read_volatile(0x14206D88 as *const u32);
        let w = core::ptr::read_volatile((base + 76) as *const u32);
        let out = w | (v << 20);
        core::ptr::write_volatile((base + 76) as *mut u32, out);
        out
    }
}
