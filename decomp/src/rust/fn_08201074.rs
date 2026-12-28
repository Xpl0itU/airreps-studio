//! S865 stock function at 0x08201074 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_08201074.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081ff8f0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0820c1e6(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0821f59c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_08221b84(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_08309260(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08201074(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    const G: u32 = 0x14231F4C;
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop;
    // every access below is a raw-pointer access, exactly
    // as the C does. FFI calls: the chain binds each ext_
    // name to the stock callee.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut p = fp;
        while p < fp.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
        let t = ext_08221b84(a0, a1, a2, a3);
        let w1 = core::ptr::read_volatile(G as *const u32);
        let b1 = core::ptr::read_volatile((w1 + 1) as *const u8) as u32;
        core::ptr::write_volatile(fp.add(980) as *mut u32, a0);
        core::ptr::write_volatile(fp.add(984) as *mut u32, b1);
        let w2 = core::ptr::read_volatile(0x14231F50 as *const u32);
        let b0 = core::ptr::read_volatile(w2 as *const u8) as u32;
        core::ptr::write_volatile(fp.add(976) as *mut u32, b0);
        let mut ret = ext_08309260(0x08338C50, 0x060610CD, 4, t);
        if a0 > 3 {
            return ret;
        }
        core::ptr::write_volatile(fp.add(996) as *mut u32, 0);
        core::ptr::write_volatile(fp.add(1000) as *mut u32, 0);
        core::ptr::write_volatile(fp.add(1004) as *mut u32, 0);
        let idx = a0.wrapping_add(1);
        let mut cnt: u32 = 1;
        let mut arg3 = a0.wrapping_sub(3);
        while cnt != idx {
            let u = ext_0821f59c(cnt, 0x060610CD, 4, arg3);
            if u == 0 {
                return 0;
            }
            let f976 = fp.add(976) as u32;
            ext_0820c1e6(f976.wrapping_add(0x14), u, 6, arg3);
            let w = core::ptr::read_volatile(G as *const u32);
            let w8 = core::ptr::read_volatile((w + 8) as *const u32);
            let masked = w8 & !0x100;
            core::ptr::write_volatile(fp.add(1004) as *mut u32, masked);
            cnt = cnt.wrapping_add(1);
            ret = ext_081ff8f0(f976.wrapping_add(0x14), u, 6, masked);
            arg3 = masked;
        }
        ret
    }
}
