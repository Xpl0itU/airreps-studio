//! S865 stock function at 0x081f3aa4 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081f3aa4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081dd604(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_081ee06a(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_081f424a(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_081f4288(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_08309850(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0830a0c0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f3aa4(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    const G: u32 = 0x14206FE4;
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop.
    // The halfword accesses at obj+odd offsets are
    // unaligned-capable in the original; they are done
    // with read/write_unaligned here (same memory effect;
    // the harness observes memory, not access
    // granularity). FFI calls: the chain binds each ext_
    // name to the stock callee.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut p = fp;
        while p < fp.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
        let v0 = (core::ptr::read_volatile((G + 6) as *const u8) as u32) >> 4;
        let b5 = core::ptr::read_volatile((G + 5) as *const u8) as u32;
        core::ptr::write_volatile(fp.add(960) as *mut u32, b5);
        let hw = core::ptr::read_volatile((G + 12) as *const u16) as u32;
        let obj = ext_081f424a(v0, 0x5D, hw, 0x41);
        if obj == 0 {
            return 0;
        }
        let mut out = obj.wrapping_add(0x15);
        let mut prev2: u32 = 0;
        let mut prev3: u32 = 0x41;
        let mut b4 = core::ptr::read_volatile((G + 4) as *const u8) as u32;
        for i in 0..4u32 {
            let bit = (b4 >> i) & 1;
            let off = i << 1;
            let base2 = obj.wrapping_add(off);
            if bit != 0 {
                ext_081dd604(i, fp.add(972) as u32, bit, prev3);
                core::ptr::write_unaligned(
                    (base2 + 5) as *mut u16,
                    core::ptr::read_volatile(fp.add(974) as *const u16));
                core::ptr::write_unaligned(
                    (base2 + 13) as *mut u16,
                    core::ptr::read_volatile(fp.add(976) as *const u16));
                core::ptr::write_volatile(
                    out as *mut u8,
                    core::ptr::read_volatile(fp.add(982) as *const u8));
                core::ptr::write_unaligned(
                    (base2 + 25) as *mut u16,
                    core::ptr::read_volatile(fp.add(984) as *const u16));
                core::ptr::write_unaligned(
                    (base2 + 33) as *mut u16,
                    core::ptr::read_volatile(fp.add(978) as *const u16));
                core::ptr::write_unaligned(
                    (base2 + 41) as *mut u16,
                    core::ptr::read_volatile(fp.add(986) as *const u16));
                core::ptr::write_unaligned(
                    (base2 + 49) as *mut u16,
                    core::ptr::read_volatile(fp.add(988) as *const u16));
                core::ptr::write_volatile(
                    (out + 36) as *mut u8,
                    core::ptr::read_volatile(fp.add(990) as *const u8));
                core::ptr::write_volatile(
                    (out + 40) as *mut u8,
                    core::ptr::read_volatile(fp.add(972) as *const u8));
            } else {
                core::ptr::write_unaligned((base2 + 5) as *mut u16, 0);
                core::ptr::write_unaligned((base2 + 13) as *mut u16, 0);
                core::ptr::write_volatile(out as *mut u8, 0);
                core::ptr::write_unaligned((base2 + 25) as *mut u16, 0);
                core::ptr::write_unaligned((base2 + 33) as *mut u16, 0);
                core::ptr::write_unaligned((base2 + 41) as *mut u16, 0);
                core::ptr::write_unaligned((base2 + 49) as *mut u16, 0);
                core::ptr::write_volatile((out + 36) as *mut u8, 0);
                core::ptr::write_volatile((out + 40) as *mut u8, 0);
            }
            prev2 = bit;
            prev3 = base2;
            out = out.wrapping_add(1);
            b4 = core::ptr::read_volatile((G + 4) as *const u8) as u32;
        }
        core::ptr::write_volatile(obj as *mut u8, 0);
        ext_0830a0c0(0, fp.add(968) as u32, prev2, prev3);
        let fw = core::ptr::read_volatile(fp.add(968) as *const u32);
        core::ptr::write_unaligned((obj + 1) as *mut u32, fw);
        let b5b = core::ptr::read_volatile((G + 5) as *const u8) as u32;
        let mut ret = ext_081ee06a(obj, b5b, 0, fw);
        if ret != 0 {
            ret = ext_081f4288(obj, b5b, 0, fw);
        }
        let b20 = core::ptr::read_volatile((G + 20) as *const u8) as u32;
        if b20 != 0 {
            return ret;
        }
        let w = core::ptr::read_volatile(G as *const u32);
        if w == 0 {
            return ret;
        }
        core::ptr::write_volatile(fp.add(960) as *mut u32, 0);
        ext_08309850(w, 3, 0, 0);
        let w2 = core::ptr::read_volatile(G as *const u32);
        core::ptr::write_volatile(fp.add(960) as *mut u32, 0);
        ret = ext_08309850(w2, 5, 0, 0);
        core::ptr::write_volatile(G as *mut u32, 0);
        ret
    }
}
