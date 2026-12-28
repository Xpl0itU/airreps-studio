//! S865 stock function at 0x081d1138 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/app_fn_081d1138.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081d0730(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d0f54(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d1138(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 8-byte buffer, 4-aligned here ([u32; 2]);
    // its second word is the callee's slot argument.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write(bp.add(4) as *mut u32, 0x01078000);
        let slot = (bp as u32).wrapping_add(4);
        let mut cnt: u32 = 0x3D;
        loop {
            let v = ext_081d0730(2, 0x6B, slot, 4);
            if (v & 0xFF) == 0 {
                break;
            }
            cnt = cnt.wrapping_sub(1) & 0xFF;
            if cnt == 0 {
                let t = ext_08309e10(0x08339318, 0x0600428D, 0, 4);
                ext_081d0f54(t, 0x0600428D, 0, 4);
                break;
            }
        }
        1
    }
}
