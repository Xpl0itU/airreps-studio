//! S865 stock function at 0x08266a08 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/0826/app_fn_08266a08.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081cf610(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08261b1c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08266a08(in_word0: u32, in_word1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop.
    // The two frame slots at +1008/+1012 are plain
    // (non-volatile) in the original and stay plain here.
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
        core::ptr::write(fp.add(1008) as *mut u32, in_word0);
        core::ptr::write(fp.add(1012) as *mut u32, in_word1);
        let b = core::ptr::read_volatile(0x1424051A as *const u8) as u32;
        if b == 0 {
            let t = ext_081cf610(8, fp.add(1015) as u32, 1, b);
            if t == 0 {
                core::ptr::write_volatile(0x1424051A as *mut u8, 1);
                let fb = core::ptr::read_volatile(fp.add(1015) as *const u8) as u32;
                core::ptr::write_volatile(0x0428F000 as *mut u32, fb);
                return core::ptr::read_volatile(fp.add(1015) as *const u8) as u32;
            }
            ext_08261b1c(0x08329B3A, 0x60, 0x08329B7D, 0x08312F05);
        }
        core::ptr::read_volatile(0x0428F000 as *const u32)
    }
}
