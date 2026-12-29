//! S865 stock function at 0x081cd3e4 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081cd3e4.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals, the render's shift helper
//! is a local #[inline(always)] function carrying the
//! render's carry cell, frame and volatile access go
//! through the shared JD helpers, each FFI call in
//! its own unsafe block. The render's one indirect
//! call (through a function pointer read from the
//! table entry) is kept as an indirect call through
//! the same value. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-NVC / adjudication-nvc.json).
//!
//! Understanding: partial — the render iterates nine
//! channels (0..8): each is mapped through callee
//! 0x081cd37e; a mapped value above 3 skips the
//! channel. Otherwise it snapshots the device block
//! words (at 0xA2000000 + 0x130000 + (channel << 8),
//! +16 and +12) into the frame, calls 0x081cd3d0 on
//! the block, and when the top bits of both snapshot
//! words (shifted left 31) are negative it writes 1
//! at the block + 20 and, when the word at the table
//! entry (0x040244E8 + (map << 4)) + 4 is nonzero,
//! calls it as a function on the word at the entry +
//! 8. The 0x081cd3d0 result is stored back at the
//! block + 12. It returns the last call's result.
//! The entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, read_word, write_frame_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cd37e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cd3d0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The render's sh_lsl helper, with its carry cell:
/// count masked to 8 bits; 0 yields the value with
/// carry -1, 1..31 shifts, 32 yields 0, above yields
/// 0 with carry 0.
#[inline(always)]
fn sh_lsl(v: u32, n: u32, shc: &mut i32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        *shc = -1;
        return v;
    }
    if n < 32 {
        *shc = ((v >> (32 - n)) & 1) as i32;
        return v << n;
    }
    if n == 32 {
        *shc = (v & 1) as i32;
        return 0;
    }
    *shc = 0;
    0
}

#[no_mangle]
pub extern "C" fn fn_081cd3e4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
    let mut r1 = a1;
    let mut r2 = a2;
    let mut r3 = a3;
    let mut r4: u32 = 0;
    let mut r5: u32 = 0;
    let mut r6: u32 = 0;
    let mut r7: u32 = 0;
    let lr_: u32 = 0;
    let mut res: u32;
    let mut f_n: i32;
    let mut f_z: i32;
    let mut f_c: i32;
    let mut f_v: i32;
    let mut shc: i32 = 0;
    // The render's 2048-byte frame, first 1024 bytes
    // zeroed by the volatile loop: the unsafe boundary.
    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    write_frame_word(bp, 1004, r4);
    write_frame_word(bp, 1008, r5);
    write_frame_word(bp, 1012, r6);
    write_frame_word(bp, 1016, r7);
    write_frame_word(bp, 1020, lr_);
    r7 = 0x040244E8;
    r5 = 0;
    res = r5;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    r6 = 1;
    res = r6;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    loop {
        // L081cd3ee: subtract 9 from r5 with the
        // render's flag computation.
        let d: i64 = (r5 as i64) - (0x00000009u32 as i64);
        res = d as u32;
        f_c = (d >= 0) as i32;
        f_v = ((((r5 ^ 0x00000009u32) & (r5 ^ res)) >> 31) & 1) as i32;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        let _ = (res, f_n, f_c, f_v);
        if f_z != 0 {
            break;
        }
        // L081cd3f6
        r0 = r5 & 0xFF;
        r0 = unsafe { ext_081cd37e(r0, r1, r2, r3) };
        // Subtract 3 from r0 with the render's flag
        // computation.
        let d: i64 = (r0 as i64) - (0x00000003u32 as i64);
        res = d as u32;
        f_c = (d >= 0) as i32;
        f_v = ((((r0 ^ 0x00000003u32) & (r0 ^ res)) >> 31) & 1) as i32;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        let _ = (res, f_n, f_v);
        r2 = r0;
        if !(f_c != 0 && f_z == 0) {
            // L081cd402
            r4 = sh_lsl(r5, 0x00000008, &mut shc);
            res = r4;
            f_n = (res >> 31) as i32;
            f_z = (res == 0) as i32;
            if shc >= 0 {
                f_c = shc;
            }
            let _ = (res, f_n, f_z, f_c);
            r4 = r4.wrapping_add(0xA2000000);
            r4 = r4.wrapping_add(0x00130000);
            r0 = r4;
            r3 = read_word(r4.wrapping_add(16));
            write_frame_word(bp, 992, r3);
            r3 = read_word(r4.wrapping_add(12));
            write_frame_word(bp, 996, r3);
            r0 = unsafe { ext_081cd3d0(r0, r1, r2, r3) };
            write_frame_word(bp, 988, r0);
            r3 = read_frame_word(bp, 992);
            r1 = sh_lsl(r3, 0x0000001F, &mut shc);
            res = r1;
            f_n = (res >> 31) as i32;
            f_z = (res == 0) as i32;
            if shc >= 0 {
                f_c = shc;
            }
            let _ = (res, f_z, f_c);
            if f_n != 0 {
                // L081cd422
                r3 = read_frame_word(bp, 996);
                r3 = sh_lsl(r3, 0x0000001F, &mut shc);
                res = r3;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                if shc >= 0 {
                    f_c = shc;
                }
                let _ = (res, f_z, f_c);
                if f_n != 0 {
                    // L081cd428
                    r2 = r7.wrapping_add(sh_lsl(r2, 4, &mut shc));
                    write_word(r4.wrapping_add(20), r6);
                    r3 = read_word(r2.wrapping_add(4));
                    if r3 != 0 {
                        // L081cd432: the render's
                        // indirect call through the
                        // table entry's function pointer.
                        r0 = read_word(r2.wrapping_add(8));
                        let f: extern "C" fn(u32, u32, u32, u32) -> u32 =
                            unsafe { core::mem::transmute(r3 as usize) };
                        r0 = f(r0, r1, r2, r3);
                    }
                }
            }
            // L081cd436
            r3 = read_frame_word(bp, 988);
            write_word(r4.wrapping_add(12), r3);
        }
        // L081cd43a: add 1 to r5 with the render's
        // 64-bit flag computation.
        let s: u64 = (r5 as u64) + 0x00000001u64;
        res = s as u32;
        f_c = ((s >> 32) & 1) as i32;
        f_v = ((((r5 ^ res) & (0x00000001u32 ^ res)) >> 31) & 1) as i32;
        f_n = (res >> 31) as i32;
        f_z = (res == 0) as i32;
        let _ = (f_c, f_v, f_n, f_z);
        r5 = res;
    }
    // L081cd3f2
    r4 = read_frame_word(bp, 1004);
    r5 = read_frame_word(bp, 1008);
    r6 = read_frame_word(bp, 1012);
    r7 = read_frame_word(bp, 1016);
    let _ = (r4, r5, r6, r7);
    r0
}
