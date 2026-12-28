//! S865 stock function at 0x0820c358 — Rust port (Task IR)
//! of the Task IJ readability rewrite in
//! `src/app/0820/app_fn_0820c358.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_082665c0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0826f6b4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_08309260(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_08309de0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0820c358(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // The C's 24-byte stack buffer, 4-aligned here by
    // construction ([u32; 6]); only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut buf = core::mem::MaybeUninit::<[u32; 6]>::uninit();
    let bp = buf.as_mut_ptr() as *mut u8;
    // FFI calls: the chain binds each ext_ name to the
    // stock callee; calling them is the unsafe boundary.
    // Buffer accesses mirror the C's volatile/plain mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(24) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let bufaddr = bp as u32;
        core::ptr::write(bp.add(15), a1 as u8);
        ext_082665c0(bufaddr.wrapping_add(0x14), 0, 0x1C, a3);
        ext_08309260(0x08338924, 0x06070B73, 1, a1 & 0xFF);
        if a0 == 0 {
            return 0x03FFFFF1;
        }
        core::ptr::write(bp.add(18), 0x1B);
        core::ptr::write(bp.add(19), 0x33);
        core::ptr::write(bp.add(20), 0);
        ext_08309de0(bufaddr.wrapping_add(0x15), bufaddr.wrapping_add(0x0F), 1, 0x33);
        core::ptr::write(bp.add(16) as *mut u16, 4u16);
        let b = core::ptr::read(bp.add(15)) as u32;
        core::ptr::write(bp as *mut u32, b);
        ext_08309260(0x08338924, 0x06070BC6, 2, a0);
        ext_0826f6b4(a0, bufaddr.wrapping_add(0x10), 2, a0)
    }
}
