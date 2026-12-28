//! S865 stock function at 0x0823ba54 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_0823ba54.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_0823b1b4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0823b1bc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0823b92c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0823b9a6(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823ba54(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's _frame[2048] stack area, 4-aligned here by
    // construction ([u32; 512]); the first 1024 bytes are
    // zeroed with the same volatile loop the C uses, and
    // every slot access below is a raw-pointer access into
    // it, exactly as the C does. FFI calls: the chain binds
    // each ext_ name to the stock callee.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut p = fp;
        while p < fp.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
        let ctx = fp.add(920) as u32;
        ext_0823b1b4(ctx, a1, a2, a3);
        core::ptr::write_volatile(fp.add(920) as *mut u32, 0);
        core::ptr::write_volatile(fp.add(924) as *mut u32, 0);
        let mut v: u32 = 0x67452301;
        core::ptr::write_volatile(fp.add(928) as *mut u32, v);
        v = v.wrapping_add(0x88888888);
        core::ptr::write_volatile(fp.add(932) as *mut u32, v);
        v = v.wrapping_add(0xA9000000);
        v = v.wrapping_sub(0x0012C000);
        v = v.wrapping_sub(0x00000E8B);
        core::ptr::write_volatile(fp.add(936) as *mut u32, v);
        v = v.wrapping_sub(0x88888888);
        core::ptr::write_volatile(fp.add(940) as *mut u32, v);
        let mut t = ext_0823b92c(ctx, a0, a1, v);
        let mut last = a0;
        if t == 0 {
            t = ext_0823b9a6(ctx, a2, a1, v);
            last = a2;
        }
        ext_0823b1bc(ctx, last, a1, v);
        t
    }
}
