//! S865 stock function at 0x082f3108 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082f/app_fn_082f3108.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — a fixed-point
//! transform over three input pairs: each pair forms a
//! sum/difference couple against a packed coefficient
//! word, the couples are cross-combined through the
//! 0x6EDA twist, and six outputs are written through
//! three gain words, with an accumulate mode that adds
//! into the destination instead of overwriting it.

#![no_std]

/// The C's multiply expression verbatim: signed 32x16
/// product, high word.
#[inline(always)]
fn mulhi(x: u32, h: i16) -> u32 {
    ((x as i32 as i64 * h as i64) >> 16) as u32
}

/// High signed half of a packed coefficient word.
#[inline(always)]
fn hi16(c: u32) -> i16 {
    ((c >> 16) as u16) as i16
}

/// Low signed half of a packed coefficient word.
#[inline(always)]
fn lo16(c: u32) -> i16 {
    (c as u16) as i16
}

#[inline(always)]
fn asr1(v: u32) -> u32 {
    ((v as i32) >> 1) as u32
}

/// One sum/difference pair of the transform: for inputs
/// (x, y) and packed coefficients c, the sum channel is
/// mulhi(x, hi) + mulhi(y, lo) and the difference
/// channel mulhi(x, lo) - mulhi(y, hi). The second
/// input pair in the C runs the conjugate pairing, so
/// it is written out at its call site instead.
#[inline(always)]
fn sum_diff(x: u32, y: u32, c: u32) -> (u32, u32) {
    let s = (mulhi(x, hi16(c)) as i32).wrapping_add(mulhi(y, lo16(c)) as i32) as u32;
    let d = mulhi(x, lo16(c)).wrapping_sub(mulhi(y, hi16(c)));
    (s, d)
}

/// The shared twist of the output stage: u = t + 2m,
/// w = t - 2m.
#[inline(always)]
fn twist(t: u32, m: u32) -> (u32, u32) {
    (t.wrapping_add(m << 1), t.wrapping_sub(m << 1))
}

#[no_mangle]
pub extern "C" fn fixedpoint_transform3__082f3108(src: u32, dest: u32, accumulate: u32, _a3: u32) -> u32 {
    // Volatile accesses over the caller-supplied records
    // and the fixed coefficient tables: the unsafe
    // boundary. Fixed-point arithmetic only, transcribed
    // expression by expression from the C.
    unsafe {
        let s = src as *mut u8;
        let d = dest as *mut u8;
        let coeff = 0x0833632C as *const u32;
        let c0 = core::ptr::read_volatile(coeff);
        let (s1, d1) = sum_diff(
            core::ptr::read_volatile(s as *const u32),
            core::ptr::read_volatile(s.add(60) as *const u32),
            c0,
        );
        let c1 = core::ptr::read_volatile(coeff.add(1));
        let x12 = core::ptr::read_volatile(s.add(12) as *const u32);
        let x48 = core::ptr::read_volatile(s.add(48) as *const u32);
        // Conjugate pairing: sum and difference swap the
        // coefficient halves relative to sum_diff.
        let s2 = (mulhi(x12, hi16(c1)) as i32).wrapping_add(mulhi(x48, lo16(c1)) as i32) as u32;
        let d2 = mulhi(x48, hi16(c1)).wrapping_sub(mulhi(x12, lo16(c1)));
        let c2 = core::ptr::read_volatile(coeff.add(2));
        let (s3, d3) = sum_diff(
            core::ptr::read_volatile(s.add(24) as *const u32),
            core::ptr::read_volatile(s.add(36) as *const u32),
            c2,
        );
        let gains = 0x08335C10 as *const u32;
        let t2 = asr1(s1).wrapping_sub(s2).wrapping_add(asr1(s3));
        let m = mulhi(d1.wrapping_sub(d3), 0x6EDA);
        if accumulate != 0 {
            let (u, w) = twist(t2, m);
            let g = core::ptr::read_volatile(gains.add(18));
            let old = core::ptr::read_volatile(d as *const u32);
            core::ptr::write_volatile(d as *mut u32, (old as i32)
                .wrapping_add(mulhi(u, hi16(g)) as i32) as u32);
            let old = core::ptr::read_volatile(d.add(4) as *const u32);
            core::ptr::write_volatile(d.add(4) as *mut u32, (old as i32)
                .wrapping_add(mulhi(u, lo16(g)) as i32) as u32);
            let g = core::ptr::read_volatile(gains.add(19));
            let old = core::ptr::read_volatile(d.add(8) as *const u32);
            core::ptr::write_volatile(d.add(8) as *mut u32, (old as i32)
                .wrapping_add(mulhi(w, hi16(g)) as i32) as u32);
            let old = core::ptr::read_volatile(d.add(12) as *const u32);
            core::ptr::write_volatile(d.add(12) as *mut u32, (old as i32)
                .wrapping_add(mulhi(w, lo16(g)) as i32) as u32);
        } else {
            let (u, w) = twist(t2, m);
            let g = core::ptr::read_volatile(gains.add(18));
            core::ptr::write_volatile(d as *mut u32, mulhi(u, hi16(g)));
            core::ptr::write_volatile(d.add(4) as *mut u32, mulhi(u, lo16(g)));
            let g = core::ptr::read_volatile(gains.add(19));
            core::ptr::write_volatile(d.add(8) as *mut u32, mulhi(w, hi16(g)));
            core::ptr::write_volatile(d.add(12) as *mut u32, mulhi(w, lo16(g)));
        }
        let out = dest.wrapping_add(0x18) as *mut u8;
        let t4 = asr1(d1).wrapping_sub(d2).wrapping_add(asr1(d3));
        let m2 = mulhi(s3.wrapping_sub(s1), 0x6EDA);
        let u2 = t4.wrapping_add(m2 << 1);
        // This stage's w is 2m - t, the negation of the
        // twist's second output; written out as in the C.
        let w2 = (m2 << 1).wrapping_sub(t4);
        let g = core::ptr::read_volatile(gains.add(21));
        core::ptr::write_volatile(out as *mut u32, mulhi(u2, hi16(g)));
        core::ptr::write_volatile(out.add(4) as *mut u32, mulhi(u2, lo16(g)));
        let g = core::ptr::read_volatile(gains.add(22));
        core::ptr::write_volatile(out.add(8) as *mut u32, mulhi(w2, hi16(g)));
        core::ptr::write_volatile(out.add(12) as *mut u32, mulhi(w2, lo16(g)));
        let s3b = s3.wrapping_add(s1.wrapping_add(s2));
        let g = core::ptr::read_volatile(gains.add(23));
        core::ptr::write_volatile(out.add(16) as *mut u32, mulhi(s3b, hi16(g)));
        let last = mulhi(s3b, lo16(g));
        core::ptr::write_volatile(out.add(20) as *mut u32, last);
        last
    }
}
