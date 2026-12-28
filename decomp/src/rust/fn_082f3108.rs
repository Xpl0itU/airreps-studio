//! S865 stock function at 0x082f3108 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082f/app_fn_082f3108.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

// The C's multiply expression verbatim: signed 32x16
// product, high word.
#[inline(always)]
fn mulhi(x: u32, h: i16) -> u32 {
    ((x as i32 as i64 * h as i64) >> 16) as u32
}

#[inline(always)]
fn asr1(v: u32) -> u32 {
    ((v as i32) >> 1) as u32
}

#[no_mangle]
pub extern "C" fn fn_082f3108(src: u32, dest: u32, accumulate: u32, _a3: u32) -> u32 {
    // Volatile accesses over the caller-supplied records
    // and the fixed coefficient tables: the unsafe
    // boundary. Fixed-point arithmetic only, transcribed
    // expression by expression.
    unsafe {
        let s = src as *mut u8;
        let d = dest as *mut u8;
        let c0 = core::ptr::read_volatile(0x0833632C as *const u32);
        let x0 = core::ptr::read_volatile(s as *const u32);
        let x60 = core::ptr::read_volatile(s.add(60) as *const u32);
        let s1 = (mulhi(x0, ((c0 >> 16) as u16) as i16) as i32)
            .wrapping_add(mulhi(x60, (c0 as u16) as i16) as i32) as u32;
        let d1 = mulhi(x0, (c0 as u16) as i16)
            .wrapping_sub(mulhi(x60, ((c0 >> 16) as u16) as i16));
        let c1 = core::ptr::read_volatile(0x08336330 as *const u32);
        let x12 = core::ptr::read_volatile(s.add(12) as *const u32);
        let x48 = core::ptr::read_volatile(s.add(48) as *const u32);
        let s2 = (mulhi(x12, ((c1 >> 16) as u16) as i16) as i32)
            .wrapping_add(mulhi(x48, (c1 as u16) as i16) as i32) as u32;
        let d2 = mulhi(x48, ((c1 >> 16) as u16) as i16)
            .wrapping_sub(mulhi(x12, (c1 as u16) as i16));
        let c2 = core::ptr::read_volatile(0x08336334 as *const u32);
        let x24 = core::ptr::read_volatile(s.add(24) as *const u32);
        let x36 = core::ptr::read_volatile(s.add(36) as *const u32);
        let s3 = (mulhi(x24, ((c2 >> 16) as u16) as i16) as i32)
            .wrapping_add(mulhi(x36, (c2 as u16) as i16) as i32) as u32;
        let d3 = mulhi(x24, (c2 as u16) as i16)
            .wrapping_sub(mulhi(x36, ((c2 >> 16) as u16) as i16));
        let sumd;
        if accumulate != 0 {
            let t2 = asr1(s1).wrapping_sub(s2).wrapping_add(asr1(s3));
            let dd = d1.wrapping_sub(d3);
            let m = mulhi(dd, 0x6EDA);
            let u = t2.wrapping_add(m << 1);
            let g72 = core::ptr::read_volatile(0x08335C58 as *const u32);
            let old = core::ptr::read_volatile(d as *const u32);
            core::ptr::write_volatile(d as *mut u32, (old as i32)
                .wrapping_add(mulhi(u, ((g72 >> 16) as u16) as i16) as i32) as u32);
            let old = core::ptr::read_volatile(d.add(4) as *const u32);
            core::ptr::write_volatile(d.add(4) as *mut u32, (old as i32)
                .wrapping_add(mulhi(u, (g72 as u16) as i16) as i32) as u32);
            let w = u.wrapping_sub(m << 2);
            let g76 = core::ptr::read_volatile(0x08335C5C as *const u32);
            let old = core::ptr::read_volatile(d.add(8) as *const u32);
            core::ptr::write_volatile(d.add(8) as *mut u32, (old as i32)
                .wrapping_add(mulhi(w, ((g76 >> 16) as u16) as i16) as i32) as u32);
            let old = core::ptr::read_volatile(d.add(12) as *const u32);
            core::ptr::write_volatile(d.add(12) as *mut u32, (old as i32)
                .wrapping_add(mulhi(w, (g76 as u16) as i16) as i32) as u32);
            sumd = d1.wrapping_add(d2).wrapping_add(d3);
        } else {
            let t2 = asr1(s1).wrapping_sub(s2).wrapping_add(asr1(s3));
            let dd = d1.wrapping_sub(d3);
            let m = mulhi(dd, 0x6EDA);
            let mm = m << 1;
            let u = mm.wrapping_add(t2);
            let g72 = core::ptr::read_volatile(0x08335C58 as *const u32);
            core::ptr::write_volatile(d as *mut u32, mulhi(u, ((g72 >> 16) as u16) as i16));
            core::ptr::write_volatile(d.add(4) as *mut u32, mulhi(u, (g72 as u16) as i16));
            let w = t2.wrapping_sub(mm);
            let g76 = core::ptr::read_volatile(0x08335C5C as *const u32);
            core::ptr::write_volatile(d.add(8) as *mut u32, mulhi(w, ((g76 >> 16) as u16) as i16));
            core::ptr::write_volatile(d.add(12) as *mut u32, mulhi(w, (g76 as u16) as i16));
            sumd = d1.wrapping_add(d2).wrapping_add(d3);
        }
        let _ = sumd;
        let out = dest.wrapping_add(0x18);
        let o = out as *mut u8;
        let t4 = asr1(d1).wrapping_sub(d2).wrapping_add(asr1(d3));
        let dd2 = s3.wrapping_sub(s1);
        let m2 = mulhi(dd2, 0x6EDA);
        let mm2 = m2 << 1;
        let u2 = mm2.wrapping_add(t4);
        let g84 = core::ptr::read_volatile(0x08335C64 as *const u32);
        core::ptr::write_volatile(o as *mut u32, mulhi(u2, ((g84 >> 16) as u16) as i16));
        core::ptr::write_volatile(o.add(4) as *mut u32, mulhi(u2, (g84 as u16) as i16));
        let w2 = mm2.wrapping_sub(t4);
        let g88 = core::ptr::read_volatile(0x08335C68 as *const u32);
        core::ptr::write_volatile(o.add(8) as *mut u32, mulhi(w2, ((g88 >> 16) as u16) as i16));
        core::ptr::write_volatile(o.add(12) as *mut u32, mulhi(w2, (g88 as u16) as i16));
        let s3b = s3.wrapping_add(s1.wrapping_add(s2));
        let g92 = core::ptr::read_volatile(0x08335C6C as *const u32);
        core::ptr::write_volatile(o.add(16) as *mut u32, mulhi(s3b, ((g92 >> 16) as u16) as i16));
        let o9 = mulhi(s3b, (g92 as u16) as i16);
        core::ptr::write_volatile(o.add(20) as *mut u32, o9);
        o9
    }
}
