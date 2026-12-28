//! S865 stock function at 0x0825d288 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/0825/app_fn_0825d288.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08240ac4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08240e98(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825d1f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn apply_mode_change__0825d288(new_mode: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    const MODE: u32 = 0x14207D1E;
    // FFI calls and the volatile mode-byte access: the
    // unsafe boundary.
    unsafe {
        let mode = core::ptr::read_volatile(MODE as *const u8) as u32;
        if new_mode != 0 && mode == 1 {
            return new_mode;
        }
        if new_mode == 0 && mode == 0 {
            return 0;
        }
        core::ptr::write_volatile(MODE as *mut u8, new_mode as u8);
        ext_08309260(0x08339008, 0x060B8FC6, 1, new_mode);
        ext_08240ac4(new_mode, 0x060B8FC6, 1, new_mode);
        ext_08240e98(new_mode, 0x060B8FC6, 1, new_mode);
        ext_0825d1f0(new_mode, 0x060B8FC6, 1, new_mode);
        0
    }
}
