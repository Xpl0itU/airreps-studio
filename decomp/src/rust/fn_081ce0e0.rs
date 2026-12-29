//! S865 stock function at 0x081ce0e0 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081ce0e0.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose full 2048 bytes are zeroed by the
//! chain-honest volatile loop (this render zeroes
//! sizeof(_frame)), register and flag locals are
//! plain locals, the render's label web is a state
//! machine over its own label numbers, frame and
//! volatile access go through the shared JD helpers,
//! each FFI call in its own unsafe block. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: partial — a periodic service over
//! the state block at 0x14209478..0x142094AC and the
//! device word at 0xA2040000 + 512. When the enable
//! byte at 0x142094AA is clear it initialises the
//! block defaults (0x186, 0x1770, 0x1781, 0x175F),
//! calls 0x081cd214 and 0x0830a320 and stores the
//! result at 0x14209478. Otherwise, on first entry
//! (byte at 0x1420947D clear) it snapshots the block
//! into the frame and logs through 0x08309260; it
//! compares the device word's fields (bits 24..29,
//! 16..20) against the bytes at 0x1420947E and
//! 0x14209488 and logs a change through 0x08309e10;
//! then it runs eleven iterations (counter 0..10)
//! that re-check the device word's low bit, refresh
//! the block through 0x0830a320, 0x081cd7f0,
//! 0x081cd780 and 0x08308fc0 when its deadline word
//! has passed, and maintain a retry counter byte at
//! 0x14209490. It returns the word at 0x1420948C.
//! The entry keeps its fn_ name (the C entry is
//! app_fn_081ce0e0).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_frame_word, read_word, write_byte_wide, write_frame_word, write_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cd214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cd780(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cd7f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a320(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ce0e0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
    let mut r1 = a1;
    let mut r2 = a2;
    let mut r3 = a3;
    let mut r4: u32 = 0;
    let mut r5: u32 = 0;
    let mut r6: u32 = 0;
    let mut r7: u32 = 0;
    let mut r8: u32 = 0;
    let mut r9: u32 = 0;
    let mut lr_: u32 = 0;
    let mut res: u32 = 0;
    let mut f_n: i32 = 0;
    let mut f_z: i32 = 0;
    let mut f_c: i32 = 0;
    let mut f_v: i32 = 0;
    // The render's 2048-byte frame, zeroed in full by
    // the volatile loop: the unsafe boundary.
    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = bp;
        while zp < bp.add(2048) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    // The render's label web as a state machine; the
    // state numbers are the render's label addresses.
    let mut pc: u32 = 0x081ce0e0;
    loop {
        match pc {
            0x081ce0e0 => {
                write_frame_word(bp, 996, r4);
                write_frame_word(bp, 1000, r5);
                write_frame_word(bp, 1004, r6);
                write_frame_word(bp, 1008, r7);
                write_frame_word(bp, 1012, r8);
                write_frame_word(bp, 1016, r9);
                write_frame_word(bp, 1020, lr_);
                r3 = 0x142094AA;
                r5 = 0x1420947E;
                r6 = read_byte(r3);
                r4 = 0x14209488;
                r8 = r3;
                let d: i64 = (r6 as i64) - (0x00000000u32 as i64);
                res = d as u32;
                f_c = (d >= 0) as i32;
                f_v = ((((r6 ^ 0x00000000u32) & (r6 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_c, f_v);
                pc = if f_z != 0 { 0x081ce2c0 } else { 0x081ce0f6 };
            }
            0x081ce0f6 => {
                r3 = 0x1420947D;
                r2 = read_byte(r3);
                pc = if r2 != 0 { 0x081ce12e } else { 0x081ce0fc };
            }
            0x081ce0fc => {
                r1 = 0x00000001;
                res = r1;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                write_byte_wide(r3, r1);
                r3 = 0x14209484;
                r2 = read_byte(r4);
                r3 = read_word(r3);
                write_frame_word(bp, 980, r3);
                r3 = 0x14209494;
                r1 = 0x06002452;
                r3 = read_word(r3);
                write_frame_word(bp, 976, r3);
                r3 = 0x14209480;
                r0 = 0x08339318;
                r3 = read_word(r3);
                write_frame_word(bp, 972, r3);
                r3 = 0x14209478;
                r3 = read_word(r3);
                write_frame_word(bp, 968, r3);
                r3 = 0x14209498;
                r3 = read_word(r3);
                write_frame_word(bp, 960, r2);
                write_frame_word(bp, 964, r3);
                r2 = 0x00000007;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r3 = read_byte(r5);
                r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
                pc = 0x081ce12e;
            }
            0x081ce12e => {
                r2 = 0xA2040000;
                r3 = read_byte(r5);
                r1 = read_word(r2.wrapping_add(512));
                r0 = read_byte(r4);
                r1 = (r1 >> 24) & 0x0000003F;
                let d: i64 = (r1 as i64) - (r3 as i64);
                res = d as u32;
                f_c = (d >= 0) as i32;
                f_v = ((((r1 ^ r3) & (r1 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_c, f_v);
                pc = if f_z == 0 { 0x081ce14c } else { 0x081ce140 };
            }
            0x081ce140 => {
                r1 = read_word(r2.wrapping_add(512));
                r1 = (r1 >> 16) & 0x0000001F;
                let d: i64 = (r1 as i64) - (r0 as i64);
                res = d as u32;
                f_c = (d >= 0) as i32;
                f_v = ((((r1 ^ r0) & (r1 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_c, f_v);
                pc = if f_z != 0 { 0x081ce16c } else { 0x081ce14c };
            }
            0x081ce14c => {
                r1 = read_word(r2.wrapping_add(512));
                r2 = read_word(r2.wrapping_add(512));
                r1 = (r1 >> 24) & 0x0000003F;
                r2 = (r2 >> 16) & 0x0000001F;
                write_frame_word(bp, 964, r0);
                write_frame_word(bp, 968, r2);
                write_frame_word(bp, 960, r1);
                r0 = 0x08339318;
                r1 = 0x060024CF;
                r2 = 0x00000004;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r0 = unsafe { ext_08309e10(r0, r1, r2, r3) };
                pc = 0x081ce16c;
            }
            0x081ce16c => {
                r7 = 0x0600251C;
                r6 = 0x08339318;
                r4 = 0;
                res = r4;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r8 = r7.wrapping_add(0x00000048);
                pc = 0x081ce176;
            }
            0x081ce176 => {
                let d: i64 = (r4 as i64) - (0x0000000Au32 as i64);
                res = d as u32;
                f_c = (d >= 0) as i32;
                f_v = ((((r4 ^ 0x0000000Au32) & (r4 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_v);
                pc = if f_c == 0 || f_z != 0 { 0x081ce192 } else { 0x081ce17a };
            }
            0x081ce17a => {
                r2 = 0x00000001;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r1 = r7;
                r0 = r6;
                r3 = r4;
                r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
                r0 = 0x06002596;
                r2 = 0x0ACC;
                r1 = r8;
                r0 = unsafe { ext_08267e20(r0, r1, r2, r3) };
                pc = 0x081ce192;
            }
            0x081ce192 => {
                r5 = 0xA2040000;
                r2 = read_word(r5.wrapping_add(512));
                r2 &= 0x00000001;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                pc = if f_z != 0 { 0x081ce1f4 } else { 0x081ce19e };
            }
            0x081ce19e => {
                r3 = 0x14209498;
                r9 = 0x14209480;
                r2 = read_word(r3);
                r1 = 0x0000000F;
                res = r1;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                r0 = 0;
                res = r0;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r0 = unsafe { ext_0830a320(r0, r1, r2, r3) };
                r2 = read_word(r9);
                let d: i64 = (r2 as i64) - (r0 as i64);
                res = d as u32;
                f_c = (d >= 0) as i32;
                f_v = ((((r2 ^ r0) & (r2 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_v);
                r3 = r0;
                pc = if f_c == 0 || f_z != 0 { 0x081ce224 } else { 0x081ce1b8 };
            }
            0x081ce1b8 => {
                write_frame_word(bp, 988, r0);
                r0 = unsafe { ext_081cd7f0(r0, r1, r2, r3) };
                r0 = 0x00000001;
                res = r0;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r0 = unsafe { ext_081cd780(r0, r1, r2, r3) };
                r0 = 0x00000014;
                res = r0;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r0 = unsafe { ext_08308fc0(r0, r1, r2, r3) };
                r2 = read_word(r5.wrapping_add(512));
                r1 = read_word(r5.wrapping_add(512));
                r3 = read_frame_word(bp, 988);
                r2 = (r2 >> 24) & 0x0000003F;
                r1 = (r1 >> 16) & 0x0000001F;
                write_frame_word(bp, 964, r2);
                write_frame_word(bp, 968, r1);
                r1 = 0x060025DC;
                r2 = read_word(r9);
                write_frame_word(bp, 960, r2);
                r2 = 0x00000004;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                pc = 0x081ce1ea;
            }
            0x081ce224 => {
                r9 = 0x14209484;
                r2 = read_word(r9);
                let d: i64 = (r0 as i64) - (r2 as i64);
                res = d as u32;
                f_c = (d >= 0) as i32;
                f_v = ((((r0 ^ r2) & (r0 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_v);
                pc = if f_c == 0 || f_z != 0 { 0x081ce264 } else { 0x081ce230 };
            }
            0x081ce230 => {
                write_frame_word(bp, 988, r0);
                r0 = unsafe { ext_081cd7f0(r0, r1, r2, r3) };
                r0 = 0;
                res = r0;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r0 = unsafe { ext_081cd780(r0, r1, r2, r3) };
                r0 = 0x00000014;
                res = r0;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r0 = unsafe { ext_08308fc0(r0, r1, r2, r3) };
                r2 = read_word(r5.wrapping_add(512));
                r1 = read_word(r5.wrapping_add(512));
                r3 = read_frame_word(bp, 988);
                r2 = (r2 >> 24) & 0x0000003F;
                r1 = (r1 >> 16) & 0x0000001F;
                write_frame_word(bp, 964, r2);
                write_frame_word(bp, 968, r1);
                r2 = read_word(r9);
                write_frame_word(bp, 960, r2);
                r1 = 0x0600263B;
                r2 = 0x00000004;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                pc = 0x081ce1ea;
            }
            0x081ce1ea => {
                r0 = r6;
                r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
                let s: u64 = (r4 as u64) + 0x00000001u64;
                res = s as u32;
                f_c = ((s >> 32) & 1) as i32;
                f_v = ((((r4 ^ res) & (0x00000001u32 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_c, f_v, f_n, f_z);
                r4 = res;
                pc = 0x081ce176;
            }
            0x081ce1f4 => {
                r1 = 0x06002598;
                r0 = 0x08339318;
                r0 = unsafe { ext_08309e10(r0, r1, r2, r3) };
                pc = 0x081ce1fc;
            }
            0x081ce1fc => {
                let d: i64 = (r4 as i64) - (0x00000000u32 as i64);
                res = d as u32;
                f_c = (d >= 0) as i32;
                f_v = ((((r4 ^ 0x00000000u32) & (r4 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_c, f_v);
                pc = if f_z != 0 { 0x081ce2a6 } else { 0x081ce200 };
            }
            0x081ce200 => {
                r2 = 0xA2040000;
                r1 = 0x06002730;
                r3 = read_word(r2.wrapping_add(512));
                r2 = read_word(r2.wrapping_add(512));
                r0 = 0x08339318;
                r3 = (r3 >> 24) & 0x0000003F;
                r2 = (r2 >> 16) & 0x0000001F;
                write_frame_word(bp, 960, r3);
                write_frame_word(bp, 964, r2);
                r3 = r4;
                r2 = 0x00000003;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
                pc = 0x081ce2a6;
            }
            0x081ce264 => {
                r1 = 0x14209490;
                pc = if r4 == 0 { 0x081ce278 } else { 0x081ce268 };
            }
            0x081ce268 => {
                r2 = 0;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                write_byte_wide(r1, r2);
                r0 = 0x08339318;
                r1 = 0x0600269A;
                r2 = 0x00000001;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
                pc = 0x081ce1fc;
            }
            0x081ce278 => {
                r2 = read_byte(r1);
                let s: u64 = (r2 as u64) + 0x00000001u64;
                res = s as u32;
                f_c = ((s >> 32) & 1) as i32;
                f_v = ((((r2 ^ res) & (0x00000001u32 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_c, f_v, f_n, f_z);
                r2 = res;
                r2 &= 0xFF;
                let d: i64 = (r2 as i64) - (0x00000014u32 as i64);
                res = d as u32;
                f_c = (d >= 0) as i32;
                f_v = ((((r2 ^ 0x00000014u32) & (r2 ^ res)) >> 31) & 1) as i32;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_c, f_v);
                pc = if f_z == 0 { 0x081ce2bc } else { 0x081ce282 };
            }
            0x081ce282 => {
                write_byte_wide(r1, r4);
                r2 = read_word(r5.wrapping_add(512));
                r1 = read_word(r5.wrapping_add(512));
                r0 = 0x08339318;
                r2 = (r2 >> 24) & 0x0000003F;
                r1 = (r1 >> 16) & 0x0000001F;
                write_frame_word(bp, 960, r2);
                write_frame_word(bp, 964, r1);
                r1 = 0x060026D9;
                r2 = 0x00000003;
                res = r2;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
                r0 = unsafe { ext_081cd7f0(r0, r1, r2, r3) };
                pc = 0x081ce2a6;
            }
            0x081ce2a6 => {
                r0 = 0x1420948C;
                r2 = 0x081CD7ED;
                r0 = read_word(r0);
                r3 = 0;
                res = r3;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                r1 = 0x0BB8;
                let _ = (r1, r2);
                r4 = read_frame_word(bp, 996);
                r5 = read_frame_word(bp, 1000);
                r6 = read_frame_word(bp, 1004);
                r7 = read_frame_word(bp, 1008);
                r8 = read_frame_word(bp, 1012);
                r9 = read_frame_word(bp, 1016);
                lr_ = read_frame_word(bp, 1020);
                let _ = (r4, r5, r6, r7, r8, r9, lr_);
                return r0;
            }
            0x081ce2bc => {
                write_byte_wide(r1, r2);
                pc = 0x081ce2a6;
            }
            0x081ce2c0 => {
                r7 = 0x14209498;
                r0 = 0x1420948C;
                r3 = 0x00000186;
                write_word(r7, r3);
                r3 = 0x14209494;
                r2 = 0x1770;
                write_word(r3, r2);
                r3 = 0x14209484;
                r2 = 0x1781;
                write_word(r3, r2);
                r3 = 0x14209480;
                r2 = 0x175F;
                write_word(r3, r2);
                r0 = unsafe { ext_081cd214(r0, r1, r2, r3) };
                pc = if r0 != 0 { 0x081ce2e8 } else { 0x081ce2f2 };
            }
            0x081ce2e8 => {
                r1 = 0x0600277E;
                r0 = 0x08339318;
                r2 = r6;
                r0 = unsafe { ext_08309260(r0, r1, r2, r3) };
                pc = 0x081ce2f2;
            }
            0x081ce2f2 => {
                r2 = 0xA2040000;
                r3 = 0x00000001;
                res = r3;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                write_byte_wide(r8, r3);
                r3 = read_word(r2.wrapping_add(512));
                r3 = (r3 >> 24) & 0x0000003F;
                write_byte_wide(r5, r3);
                r3 = read_word(r2.wrapping_add(512));
                r2 = read_word(r7);
                r3 = (r3 >> 16) & 0x0000001F;
                r1 = 0x0000000F;
                res = r1;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                r0 = 0;
                res = r0;
                f_n = (res >> 31) as i32;
                f_z = (res == 0) as i32;
                let _ = (res, f_n, f_z);
                write_byte_wide(r4, r3);
                r0 = unsafe { ext_0830a320(r0, r1, r2, r3) };
                r3 = 0x14209478;
                write_word(r3, r0);
                pc = 0x081ce2a6;
            }
            _ => return r0,
        }
    }
}
