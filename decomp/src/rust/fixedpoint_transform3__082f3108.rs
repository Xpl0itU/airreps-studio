//! S865 stock function at 0x082f3108 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082f/app_fn_082f3108.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, the fixed-point helpers unchanged, the
//! transform in safe code).
//!
//! Understanding: full (mechanics) — a fixed-point
//! transform over three input pairs: each pair forms a
//! sum/difference couple against a packed coefficient
//! word, the couples are cross-combined through the
//! 0x6EDA twist, and six outputs are written through
//! three gain words, with an accumulate mode that adds
//! into the destination instead of overwriting it.

#![no_std]

/// Coefficient table base (three packed words).
const COEFF: u32 = 0x0833632C;
/// Gain table base (words 18, 19, 21, 22, 23 are used).
const GAINS: u32 = 0x08335C10;

/// Volatile word read at a raw address (the caller's
/// records and the fixed tables, read through the C's
/// volatile discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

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
pub extern "C" fn fixedpoint_transform3__082f3108(src: u32, dest: u32, accumulate: u32, _unused3: u32) -> u32 {
    let c0 = read_u32(COEFF);
    let (s1, d1) = sum_diff(read_u32(src), read_u32(src.wrapping_add(60)), c0);
    let c1 = read_u32(COEFF.wrapping_add(4));
    let x12 = read_u32(src.wrapping_add(12));
    let x48 = read_u32(src.wrapping_add(48));
    // Conjugate pairing: sum and difference swap the
    // coefficient halves relative to sum_diff.
    let s2 = (mulhi(x12, hi16(c1)) as i32).wrapping_add(mulhi(x48, lo16(c1)) as i32) as u32;
    let d2 = mulhi(x48, hi16(c1)).wrapping_sub(mulhi(x12, lo16(c1)));
    let c2 = read_u32(COEFF.wrapping_add(8));
    let (s3, d3) = sum_diff(read_u32(src.wrapping_add(24)), read_u32(src.wrapping_add(36)), c2);
    let t2 = asr1(s1).wrapping_sub(s2).wrapping_add(asr1(s3));
    let m = mulhi(d1.wrapping_sub(d3), 0x6EDA);
    let (u, w) = twist(t2, m);
    let g18 = read_u32(GAINS.wrapping_add(18 * 4));
    if accumulate != 0 {
        let old = read_u32(dest);
        write_u32(dest, (old as i32).wrapping_add(mulhi(u, hi16(g18)) as i32) as u32);
        let old = read_u32(dest.wrapping_add(4));
        write_u32(dest.wrapping_add(4), (old as i32).wrapping_add(mulhi(u, lo16(g18)) as i32) as u32);
        let g19 = read_u32(GAINS.wrapping_add(19 * 4));
        let old = read_u32(dest.wrapping_add(8));
        write_u32(dest.wrapping_add(8), (old as i32).wrapping_add(mulhi(w, hi16(g19)) as i32) as u32);
        let old = read_u32(dest.wrapping_add(12));
        write_u32(dest.wrapping_add(12), (old as i32).wrapping_add(mulhi(w, lo16(g19)) as i32) as u32);
    } else {
        write_u32(dest, mulhi(u, hi16(g18)));
        write_u32(dest.wrapping_add(4), mulhi(u, lo16(g18)));
        let g19 = read_u32(GAINS.wrapping_add(19 * 4));
        write_u32(dest.wrapping_add(8), mulhi(w, hi16(g19)));
        write_u32(dest.wrapping_add(12), mulhi(w, lo16(g19)));
    }
    // OC fix (NX R3 F24): stock writes the GAINS+0x50
    // (g20) pair at dest+0x10/+0x14 on both paths, from
    // sumd = d1 + d2 + d3: accumulate on the accumulate
    // path, plain stores on the other.
    let sumd = d1.wrapping_add(d2).wrapping_add(d3);
    let g20 = read_u32(GAINS.wrapping_add(20 * 4));
    if accumulate != 0 {
        let old = read_u32(dest.wrapping_add(16));
        write_u32(dest.wrapping_add(16), (old as i32).wrapping_add(mulhi(sumd, hi16(g20)) as i32) as u32);
        let old = read_u32(dest.wrapping_add(20));
        write_u32(dest.wrapping_add(20), (old as i32).wrapping_add(mulhi(sumd, lo16(g20)) as i32) as u32);
    } else {
        write_u32(dest.wrapping_add(16), mulhi(sumd, hi16(g20)));
        write_u32(dest.wrapping_add(20), mulhi(sumd, lo16(g20)));
    }
    let out = dest.wrapping_add(0x18);
    let t4 = asr1(d1).wrapping_sub(d2).wrapping_add(asr1(d3));
    let m2 = mulhi(s3.wrapping_sub(s1), 0x6EDA);
    let u2 = t4.wrapping_add(m2 << 1);
    // This stage's w is 2m - t, the negation of the
    // twist's second output; written out as in the C.
    let w2 = (m2 << 1).wrapping_sub(t4);
    let g21 = read_u32(GAINS.wrapping_add(21 * 4));
    write_u32(out, mulhi(u2, hi16(g21)));
    write_u32(out.wrapping_add(4), mulhi(u2, lo16(g21)));
    let g22 = read_u32(GAINS.wrapping_add(22 * 4));
    write_u32(out.wrapping_add(8), mulhi(w2, hi16(g22)));
    write_u32(out.wrapping_add(12), mulhi(w2, lo16(g22)));
    let s3b = s3.wrapping_add(s1.wrapping_add(s2));
    let g23 = read_u32(GAINS.wrapping_add(23 * 4));
    write_u32(out.wrapping_add(16), mulhi(s3b, hi16(g23)));
    let last = mulhi(s3b, lo16(g23));
    write_u32(out.wrapping_add(20), last);
    last
}
