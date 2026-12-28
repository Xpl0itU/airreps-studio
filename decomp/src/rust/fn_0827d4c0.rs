//! S865 stock function at 0x0827d4c0 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/0827/app_fn_0827d4c0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_0827c2b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281af0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281b34(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281b4c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's always_inline helper, kept as a helper under
// the same always_inline discipline (the orphan-section
// tripwire in the chain refuses a surviving out-of-line
// copy). FFI calls: the chain binds each ext_ name to
// the stock callee. Field loads through self_ptr are
// reloaded at exactly the points the C reloads them.
#[inline(always)]
fn b34pair(self_ptr: u32, r8v: u32, a1v: u32, r2v: u32, r3v: u32) {
    unsafe {
        let g1 = core::ptr::read_volatile((self_ptr + 52) as *const u32);
        ext_08281b34(g1.wrapping_sub(4), a1v, r2v, r3v);
        let g2 = core::ptr::read_volatile((self_ptr + 52) as *const u32);
        ext_08281b34(g2.wrapping_sub(6),
                     r8v.wrapping_sub(g1) & 0xFFFF, r2v, r3v);
    }
}

#[no_mangle]
pub extern "C" fn fn_0827d4c0(self_ptr: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame is a static _frame[2048]; the port
    // uses the pilot's stack frame ([u32; 512] here,
    // first 1024 bytes zeroed with the C's volatile
    // loop) — the chain relativises frame addresses, as
    // for every other frame port in the pilot.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut p = fp;
        while p < fp.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
        let mut r1v = a1;
        let mut r2v = a2;
        let mut r3v = a3;
        let f56 = core::ptr::read_volatile((self_ptr + 56) as *const u32);
        if f56 != 0 {
            let flag = if core::ptr::read_volatile((f56 - 2) as *const u8) != 0 {
                1u32
            } else {
                0u32
            };
            core::ptr::write_volatile(fp.add(988) as *mut u8, flag as u8);
            let t1 = ext_08281b4c(f56.wrapping_sub(4), r1v, r2v, flag);
            core::ptr::write_volatile(fp.add(984) as *mut u32, t1);
            core::ptr::write_volatile(fp.add(980) as *mut u32,
                core::ptr::read_volatile((self_ptr + 56) as *const u32));
            let res = ext_0827c2b0(self_ptr, 0x36,
                                   fp.add(976) as u32 + 4,
                                   core::ptr::read_volatile(
                                       (self_ptr + 56) as *const u32));
            if res == 0x03FFFFF2 {
                return res;
            }
            if res != 0 {
                ext_082824b0(0,
                             core::ptr::read_volatile(
                                 (self_ptr + 56) as *const u32)
                                 .wrapping_sub(0x1C),
                             0x0832CCED, 0x314);
                r1v = core::ptr::read_volatile((self_ptr + 56) as *const u32)
                    .wrapping_sub(0x1C);
                r2v = 0x0832CCED;
            } else {
                r1v = 0x36;
                r2v = fp.add(976) as u32 + 4;
            }
            r3v = 0;
            core::ptr::write_volatile((self_ptr + 56) as *mut u32, 0);
        }
        let cur = core::ptr::read_volatile((self_ptr + 52) as *const u32);
        if cur == 0 {
            return cur;
        }
        let mut r7 = ext_08281b4c(cur.wrapping_sub(4), r1v, r2v, r3v);
        let cur2 = core::ptr::read_volatile((self_ptr + 52) as *const u32);
        let t2 = ext_08281b4c(cur2.wrapping_sub(6), r1v, r2v, r3v);
        let mut r8 = cur2.wrapping_add(t2);
        loop {
            if r7 == 0 {
                ext_082824b0(r7,
                             core::ptr::read_volatile(
                                 (self_ptr + 52) as *const u32)
                                 .wrapping_sub(0x1C),
                             0x0832CCED, 0x358);
                core::ptr::write_volatile((self_ptr + 52) as *mut u32, r7);
                return r7;
            }
            let h = core::ptr::read_volatile((self_ptr + 70) as *const u16) as u32;
            let s = r7.wrapping_add(4);
            let (len, mode) = if h >= s {
                (r7, 2u32)
            } else {
                (h.wrapping_sub(4) & 0xFFFF, 3u32)
            };
            let r9 = ext_08281af0(0, len.wrapping_add(9), r2v, s);
            let r10 = r9.wrapping_add(9);
            if r9 == 0 {
                b34pair(self_ptr, r8, r7, r2v, s);
                return 0x03FFFFF2;
            }
            ext_08309de0(r10, r8, len, s);
            core::ptr::write_volatile((r9 + 8) as *mut u8, mode as u8);
            let fb = core::ptr::read_volatile(
                (core::ptr::read_volatile((self_ptr + 52) as *const u32) - 2)
                    as *const u8);
            core::ptr::write_volatile((r9 + 7) as *mut u8, fb);
            ext_08281b34(r9.wrapping_add(5), len, len, fb as u32);
            core::ptr::write_volatile(fp.add(980) as *mut u32, r10);
            core::ptr::write_volatile(fp.add(984) as *mut u32, len);
            let fb2 = core::ptr::read_volatile(
                (core::ptr::read_volatile((self_ptr + 52) as *const u32) - 2)
                    as *const u8);
            let flag2 = if fb2 != 0 { 1u32 } else { 0u32 };
            core::ptr::write_volatile(fp.add(988) as *mut u8, flag2 as u8);
            let res2 = ext_0827c2b0(self_ptr, 0x36, fp.add(976) as u32 + 4,
                                    flag2);
            let diff = r7.wrapping_sub(len) & 0xFFFF;
            r7 = diff;
            r8 = r8.wrapping_add(len);
            let r5 = res2;
            r2v = fp.add(976) as u32 + 4;
            if res2 == 0 {
                continue;
            }
            if res2 == 0x03FFFFF2 {
                core::ptr::write_volatile((self_ptr + 56) as *mut u32, r10);
                b34pair(self_ptr, r8, diff, r2v, flag2);
                return r5;
            }
            ext_082824b0(0, r9.wrapping_sub(0x13), 0x0832CCED, 0x34F);
            ext_082824b0(0,
                         core::ptr::read_volatile(
                             (self_ptr + 52) as *const u32)
                             .wrapping_sub(0x1C),
                         0x0832CCED, 0x350);
            core::ptr::write_volatile((self_ptr + 52) as *mut u32, 0);
            return r5;
        }
    }
}
