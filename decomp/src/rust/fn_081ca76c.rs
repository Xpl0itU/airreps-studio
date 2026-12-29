//! S865 stock function at 0x081ca76c — Rust port (Task NV-A) of the
//! C source of record `src/app/081c/app_fn_081ca76c.c`. Faithful transliteration of the
//! gen_band sim render, statement by statement, under the Task IX idiom
//! standard v2: register/flag locals stay plain locals, the 2048-byte frame
//! is a MaybeUninit buffer zeroed by the chain-honest volatile loop, memory
//! accesses go through the shared JD volatile helpers, and the sim's goto
//! graph is a pc dispatch (each label an arm; a goto sets pc and breaks the
//! arm block). The sh_* helpers keep the C's carry side channel (_shc)
//! because the body reads it. Proof is the fw-opt adjudication through
//! fw_opt_driver_rs.py (see RESULTS-NVA / adjudication-nva.json).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_frame_byte, read_frame_halfword, read_frame_word, read_halfword_wide, read_sbyte_wide, read_word, write_byte_wide, write_frame_byte_wide, write_frame_halfword, write_frame_word, write_halfword_wide, write_word};

#[inline(always)]
fn sh_lsl(v: u32, n: u32, shc: &mut i32) -> u32 {
    let n = n & 0xFF;
    if n == 0 { *shc = -1; return v; }
    if n < 32 { *shc = ((v >> (32 - n)) & 1) as i32; return v << n; }
    if n == 32 { *shc = (v & 1) as i32; return 0; }
    *shc = 0; 0
}

#[inline(always)]
fn sh_lsr(v: u32, n: u32, shc: &mut i32) -> u32 {
    let n = n & 0xFF;
    if n == 0 { *shc = -1; return v; }
    if n < 32 { *shc = ((v >> (n - 1)) & 1) as i32; return v >> n; }
    if n == 32 { *shc = ((v >> 31) & 1) as i32; return 0; }
    *shc = 0; 0
}

#[inline(always)]
fn sh_asr(v: u32, n: u32, shc: &mut i32) -> u32 {
    let n = n & 0xFF;
    if n == 0 { *shc = -1; return v; }
    if n < 32 { *shc = (((v as i32) >> (n - 1)) & 1); return ((v as i32) >> n) as u32; }
    *shc = ((v >> 31) & 1) as i32; ((v as i32) >> 31) as u32
}

#[inline(always)]
fn sh_rrx(v: u32, c: u32, shc: &mut i32) -> u32 {
    *shc = (v & 1) as i32; (c << 31) | (v >> 1)
}

#[inline(always)]
fn sh_ror(v: u32, n: u32, shc: &mut i32) -> u32 {
    let n = n & 0xFF;
    if n == 0 { *shc = -1; return v; }
    let m = n & 31;
    if m == 0 { *shc = ((v >> 31) & 1) as i32; return v; }
    let v = (v >> m) | (v << (32 - m));
    *shc = ((v >> 31) & 1) as i32; v
}

#[no_mangle]
pub extern "C" fn fn_081ca76c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0: u32 = a0;
    let mut r1: u32 = a1;
    let mut r2: u32 = a2;
    let mut r3: u32 = a3;
    let mut r4: u32 = 0;
    let mut r5: u32 = 0;
    let mut r6: u32 = 0;
    let mut r7: u32 = 0;
    let mut r8: u32 = 0;
    let mut r9: u32 = 0;
    let mut r10: u32 = 0;
    let mut r11: u32 = 0;
    let mut r12: u32 = 0;
    let mut lr: u32 = 0;
    let mut res: u32 = 0;
    let mut _ea: u32 = 0;
    let mut fold_ret: u32 = 0;
    let mut flag_n: i32 = 0;
    let mut flag_z: i32 = 0;
    let mut flag_c: i32 = 0;
    let mut flag_v: i32 = 0;
    let mut fp_n: i32 = 0;
    let mut fp_z: i32 = 0;
    let mut fp_c: i32 = 0;
    let mut fp_v: i32 = 0;
    let mut shc: i32 = 0;
    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    let mut pc: u32 = 18;
    loop {
        match pc {
        0 => {
            pc = 1;
            'arm: {
                if (flag_z == 0 && (flag_n == flag_v)) {
                    { pc = 16; break 'arm; }
                }
            }
        }
        1 => {
            pc = 2;
            'arm: {
                let _s: u64 = ((r4) as u64) + (0x00000036 as u64);
                res = (_s as u32);
                flag_c = (((_s >> 32) & 1) as i32);
                flag_v = (((((r4) ^ res) & ((0x00000036) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (flag_z != 0 || (flag_n != flag_v)) {
                    r0 = 0x00000000;
                }
                if (flag_z != 0 || (flag_n != flag_v)) {
                    r1 = (r1 & 0x80000000);
                }
                if (flag_z != 0 || (flag_n != flag_v)) {
                    r4 = read_frame_word(bp, 1008);
                    r5 = read_frame_word(bp, 1012);
                    r6 = read_frame_word(bp, 1016);
                    return r0;
                }
            }
        }
        2 => {
            pc = 3;
            'arm: {
                r4 = 0x00000000 - r4;
                let _d: i64 = ((r4) as i64) - (0x00000020 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r4) ^ (0x00000020)) & ((r4) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r4 = res;
                if (flag_n == flag_v) {
                    { pc = 6; break 'arm; }
                }
            }
        }
        3 => {
            pc = 4;
            'arm: {
                let _s: u64 = ((r4) as u64) + (0x0000000C as u64);
                res = (_s as u32);
                flag_c = (((_s >> 32) & 1) as i32);
                flag_v = (((((r4) ^ res) & ((0x0000000C) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r4 = res;
                if (flag_z == 0 && (flag_n == flag_v)) {
                    { pc = 5; break 'arm; }
                }
            }
        }
        4 => {
            pc = 5;
            'arm: {
                r4 = r4 + 0x00000014;
                r5 = 0x00000020 - r4;
                r3 = r0 << (r5 & 0xFF);
                r0 = r0 >> (r4 & 0xFF);
                r2 = r1 << (r5 & 0xFF);
                r0 = (r0 | r2);
                r2 = (r1 & 0x80000000);
                r1 = (r1 & !0x80000000);
                let _s: u64 = ((r0) as u64) + (sh_lsr(r3, 31, &mut shc) as u64);
                res = (_s as u32);
                flag_c = (((_s >> 32) & 1) as i32);
                flag_v = (((((r0) ^ res) & ((sh_lsr(r3, 31, &mut shc)) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r0 = res;
                r6 = r1 >> (r4 & 0xFF);
                let _s: u64 = ((r2) as u64) + (r6 as u64) + (flag_c as u64);
                res = (_s as u32);
                r1 = res;
                lr = (lr | sh_lsl(r3, 1, &mut shc));
                res = lr;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z != 0 {
                    r0 = (r0 & !sh_lsr(r3, 31, &mut shc));
                }
                r4 = read_frame_word(bp, 1008);
                r5 = read_frame_word(bp, 1012);
                r6 = read_frame_word(bp, 1016);
                return r0;
            }
        }
        5 => {
            pc = 6;
            'arm: {
                r4 = 0x0000000C - r4;
                r5 = 0x00000020 - r4;
                r3 = r0 << (r4 & 0xFF);
                r0 = r0 >> (r5 & 0xFF);
                r2 = r1 << (r4 & 0xFF);
                r0 = (r0 | r2);
                r1 = (r1 & 0x80000000);
                let _s: u64 = ((r0) as u64) + (sh_lsr(r3, 31, &mut shc) as u64);
                res = (_s as u32);
                flag_c = (((_s >> 32) & 1) as i32);
                flag_v = (((((r0) ^ res) & ((sh_lsr(r3, 31, &mut shc)) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r0 = res;
                let _s: u64 = ((r1) as u64) + (0x00000000 as u64) + (flag_c as u64);
                res = (_s as u32);
                r1 = res;
                lr = (lr | sh_lsl(r3, 1, &mut shc));
                res = lr;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z != 0 {
                    r0 = (r0 & !sh_lsr(r3, 31, &mut shc));
                }
                r4 = read_frame_word(bp, 1008);
                r5 = read_frame_word(bp, 1012);
                r6 = read_frame_word(bp, 1016);
                return r0;
            }
        }
        6 => {
            pc = 7;
            'arm: {
                r5 = 0x00000020 - r4;
                r2 = r0 << (r5 & 0xFF);
                lr = (lr | r2);
                r3 = r0 >> (r4 & 0xFF);
                r2 = r1 << (r5 & 0xFF);
                r3 = (r3 | r2);
                r0 = r1 >> (r4 & 0xFF);
                r1 = (r1 & 0x80000000);
                r2 = r1 >> (r4 & 0xFF);
                r0 = (r0 & !r2);
                r0 = r0 + sh_lsr(r3, 31, &mut shc);
                lr = (lr | sh_lsl(r3, 1, &mut shc));
                res = lr;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z != 0 {
                    r0 = (r0 & !sh_lsr(r3, 31, &mut shc));
                }
                r4 = read_frame_word(bp, 1008);
                r5 = read_frame_word(bp, 1012);
                r6 = read_frame_word(bp, 1016);
                return r0;
            }
        }
        7 => {
            pc = 8;
            'arm: {
                res = (r4 ^ 0x00000000);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z == 0 {
                    { pc = 11; break 'arm; }
                }
            }
        }
        8 => {
            pc = 9;
            'arm: {
                r6 = (r1 & 0x80000000);
            }
        }
        9 => {
            pc = 10;
            'arm: {
                r0 = sh_lsl(r0, 0x00000001, &mut shc);
                res = r0;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                let _s: u64 = ((r1) as u64) + (r1 as u64) + (flag_c as u64);
                res = (_s as u32);
                r1 = res;
                res = (r1 & 0x00100000);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z != 0 {
                    r4 = r4 - 0x00000001;
                }
                if flag_z != 0 {
                    { pc = 9; break 'arm; }
                }
            }
        }
        10 => {
            pc = 11;
            'arm: {
                r1 = (r1 | r6);
                res = (r5 ^ 0x00000000);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z == 0 {
                    match fold_ret {
                        0x081ca78c => { pc = 19; break 'arm; }
                        _ => return r0,
                    }
                }
            }
        }
        11 => {
            pc = 12;
            'arm: {
                r6 = (r3 & 0x80000000);
            }
        }
        12 => {
            pc = 13;
            'arm: {
                r2 = sh_lsl(r2, 0x00000001, &mut shc);
                res = r2;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                let _s: u64 = ((r3) as u64) + (r3 as u64) + (flag_c as u64);
                res = (_s as u32);
                r3 = res;
                res = (r3 & 0x00100000);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z != 0 {
                    r5 = r5 - 0x00000001;
                }
                if flag_z != 0 {
                    { pc = 12; break 'arm; }
                }
            }
        }
        13 => {
            pc = 14;
            'arm: {
                r3 = (r3 | r6);
                match fold_ret {
                    0x081ca78c => { pc = 19; break 'arm; }
                    _ => return r0,
                }
            }
        }
        14 => {
            pc = 15;
            'arm: {
                r1 = (r1 ^ r3);
                r1 = (r1 & 0x80000000);
                r0 = 0x00000000;
                r4 = read_frame_word(bp, 1008);
                r5 = read_frame_word(bp, 1012);
                r6 = read_frame_word(bp, 1016);
                return r0;
            }
        }
        15 => {
            pc = 16;
            'arm: {
                r1 = (r1 ^ r3);
            }
        }
        16 => {
            pc = 17;
            'arm: {
                r1 = (r1 & 0x80000000);
                r1 = (r1 | 0x7F000000);
                r1 = (r1 | 0x00F00000);
                r0 = 0x00000000;
                r4 = read_frame_word(bp, 1008);
                r5 = read_frame_word(bp, 1012);
                r6 = read_frame_word(bp, 1016);
                return r0;
            }
        }
        17 => {
            pc = 18;
            'arm: {
                r1 = (r1 | 0x7F000000);
                r1 = (r1 | 0x00F80000);
                r4 = read_frame_word(bp, 1008);
                r5 = read_frame_word(bp, 1012);
                r6 = read_frame_word(bp, 1016);
                return r0;
            }
        }
        18 => {
            pc = 19;
            'arm: {
                write_frame_word(bp, 1008, r4);
                write_frame_word(bp, 1012, r5);
                write_frame_word(bp, 1016, r6);
                write_frame_word(bp, 1020, lr);
                r12 = 0x000000FF;
                r12 = (r12 | 0x00000700);
                r4 = (r12 & sh_lsr(r1, 20, &mut shc));
                res = r4;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z == 0 {
                    r5 = (r12 & sh_lsr(r3, 20, &mut shc));
                    res = r5;
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                    if (shc >= 0) {
                        flag_c = shc;
                    }
                }
                if flag_z == 0 {
                    res = (r4 ^ r12);
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                }
                if flag_z == 0 {
                    res = (r5 ^ r12);
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                }
                if flag_z != 0 {
                    fold_ret = 0x081ca78c;
                    { pc = 32; break 'arm; }
                }
            }
        }
        19 => {
            pc = 20;
            'arm: {
                r4 = r4 - r5;
                lr = (r1 ^ r3);
                r5 = (r2 | sh_lsl(r3, 12, &mut shc));
                res = r5;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                r1 = r1 << (0x0000000C & 0xFF);
                if flag_z != 0 {
                    { pc = 30; break 'arm; }
                }
            }
        }
        20 => {
            pc = 21;
            'arm: {
                r3 = r3 << (0x0000000C & 0xFF);
                r5 = 0x10000000;
                r3 = (r5 | sh_lsr(r3, 4, &mut shc));
                r3 = (r3 | sh_lsr(r2, 24, &mut shc));
                r2 = r2 << (0x00000008 & 0xFF);
                r5 = (r5 | sh_lsr(r1, 4, &mut shc));
                r5 = (r5 | sh_lsr(r0, 24, &mut shc));
                r6 = r0 << (0x00000008 & 0xFF);
                r1 = (lr & 0x80000000);
                let _d: i64 = ((r5) as i64) - (r3 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r5) ^ (r3)) & ((r5) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z != 0 {
                    let _d: i64 = ((r6) as i64) - (r2 as i64);
                    res = (_d as u32);
                    flag_c = ((_d >= 0)) as i32;
                    flag_v = (((((r6) ^ (r2)) & ((r6) ^ res)) >> 31) as i32) & 1;
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                }
                let _s: u64 = ((r4) as u64) + (0x000000FD as u64) + (flag_c as u64);
                res = (_s as u32);
                r4 = res;
                r4 = r4 + 0x00000300;
                if flag_c != 0 {
                    { pc = 22; break 'arm; }
                }
            }
        }
        21 => {
            pc = 22;
            'arm: {
                r3 = sh_lsr(r3, 0x00000001, &mut shc);
                res = r3;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                r2 = sh_rrx(r2, (flag_c) as u32, &mut shc);
            }
        }
        22 => {
            pc = 23;
            'arm: {
                let _d: i64 = ((r6) as i64) - (r2 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r6) ^ (r2)) & ((r6) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r6 = res;
                let _d: i64 = ((r5) as i64) - (r3 as i64) - (1 - flag_c as i64);
                res = (_d as u32);
                r5 = res;
                r3 = sh_lsr(r3, 0x00000001, &mut shc);
                res = r3;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                r2 = sh_rrx(r2, (flag_c) as u32, &mut shc);
                r0 = 0x00100000;
                r12 = 0x00080000;
            }
        }
        23 => {
            pc = 24;
            'arm: {
                let _d: i64 = ((r6) as i64) - (r2 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r6) ^ (r2)) & ((r6) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                lr = res;
                let _d: i64 = ((r5) as i64) - (r3 as i64) - (1 - flag_c as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r5) ^ (r3)) & ((r5) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                lr = res;
                if flag_c != 0 {
                    r6 = r6 - r2;
                }
                if flag_c != 0 {
                    r5 = lr;
                }
                if flag_c != 0 {
                    r0 = (r0 | r12);
                }
                r3 = sh_lsr(r3, 0x00000001, &mut shc);
                res = r3;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                r2 = sh_rrx(r2, (flag_c) as u32, &mut shc);
                let _d: i64 = ((r6) as i64) - (r2 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r6) ^ (r2)) & ((r6) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                lr = res;
                let _d: i64 = ((r5) as i64) - (r3 as i64) - (1 - flag_c as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r5) ^ (r3)) & ((r5) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                lr = res;
                if flag_c != 0 {
                    r6 = r6 - r2;
                }
                if flag_c != 0 {
                    r5 = lr;
                }
                if flag_c != 0 {
                    r0 = (r0 | sh_lsr(r12, 1, &mut shc));
                }
                r3 = sh_lsr(r3, 0x00000001, &mut shc);
                res = r3;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                r2 = sh_rrx(r2, (flag_c) as u32, &mut shc);
                let _d: i64 = ((r6) as i64) - (r2 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r6) ^ (r2)) & ((r6) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                lr = res;
                let _d: i64 = ((r5) as i64) - (r3 as i64) - (1 - flag_c as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r5) ^ (r3)) & ((r5) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                lr = res;
                if flag_c != 0 {
                    r6 = r6 - r2;
                }
                if flag_c != 0 {
                    r5 = lr;
                }
                if flag_c != 0 {
                    r0 = (r0 | sh_lsr(r12, 2, &mut shc));
                }
                r3 = sh_lsr(r3, 0x00000001, &mut shc);
                res = r3;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                r2 = sh_rrx(r2, (flag_c) as u32, &mut shc);
                let _d: i64 = ((r6) as i64) - (r2 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r6) ^ (r2)) & ((r6) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                lr = res;
                let _d: i64 = ((r5) as i64) - (r3 as i64) - (1 - flag_c as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r5) ^ (r3)) & ((r5) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                lr = res;
                if flag_c != 0 {
                    r6 = r6 - r2;
                }
                if flag_c != 0 {
                    r5 = lr;
                }
                if flag_c != 0 {
                    r0 = (r0 | sh_lsr(r12, 3, &mut shc));
                }
                lr = (r5 | r6);
                res = lr;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z != 0 {
                    { pc = 27; break 'arm; }
                }
            }
        }
        24 => {
            pc = 25;
            'arm: {
                r5 = r5 << (0x00000004 & 0xFF);
                r5 = (r5 | sh_lsr(r6, 28, &mut shc));
                r6 = r6 << (0x00000004 & 0xFF);
                r3 = r3 << (0x00000003 & 0xFF);
                r3 = (r3 | sh_lsr(r2, 29, &mut shc));
                r2 = r2 << (0x00000003 & 0xFF);
                r12 = sh_lsr(r12, 0x00000004, &mut shc);
                res = r12;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z == 0 {
                    { pc = 23; break 'arm; }
                }
            }
        }
        25 => {
            pc = 26;
            'arm: {
                res = (r1 & 0x00100000);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z == 0 {
                    { pc = 28; break 'arm; }
                }
            }
        }
        26 => {
            pc = 27;
            'arm: {
                r1 = (r1 | r0);
                r0 = 0x00000000;
                r12 = 0x80000000;
                { pc = 23; break 'arm; }
            }
        }
        27 => {
            pc = 28;
            'arm: {
                res = (r1 & 0x00100000);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z != 0 {
                    r1 = (r1 | r0);
                }
                if flag_z != 0 {
                    r0 = 0x00000000;
                }
            }
        }
        28 => {
            pc = 29;
            'arm: {
                let _d: i64 = ((r4) as i64) - (0x000000FD as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r4) ^ (0x000000FD)) & ((r4) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r12 = res;
                if (flag_c != 0 && flag_z == 0) {
                    let _d: i64 = ((r12) as i64) - (0x00000700 as i64);
                    res = (_d as u32);
                    flag_c = ((_d >= 0)) as i32;
                    flag_v = (((((r12) ^ (0x00000700)) & ((r12) ^ res)) >> 31) as i32) & 1;
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                }
                if (flag_c != 0 && flag_z == 0) {
                    { pc = 0; break 'arm; }
                }
            }
        }
        29 => {
            pc = 30;
            'arm: {
                let _d: i64 = ((r5) as i64) - (r3 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r5) ^ (r3)) & ((r5) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r12 = res;
                if flag_z != 0 {
                    let _d: i64 = ((r6) as i64) - (r2 as i64);
                    res = (_d as u32);
                    flag_c = ((_d >= 0)) as i32;
                    flag_v = (((((r6) ^ (r2)) & ((r6) ^ res)) >> 31) as i32) & 1;
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                    r12 = res;
                }
                if flag_z != 0 {
                    r12 = sh_lsr(r0, 0x00000001, &mut shc);
                    res = r12;
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                    if (shc >= 0) {
                        flag_c = shc;
                    }
                }
                let _s: u64 = ((r0) as u64) + (0x00000000 as u64) + (flag_c as u64);
                res = (_s as u32);
                flag_c = (((_s >> 32) & 1) as i32);
                flag_v = (((((r0) ^ res) & ((0x00000000) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r0 = res;
                let _s: u64 = ((r1) as u64) + (sh_lsl(r4, 20, &mut shc) as u64) + (flag_c as u64);
                res = (_s as u32);
                r1 = res;
                r4 = read_frame_word(bp, 1008);
                r5 = read_frame_word(bp, 1012);
                r6 = read_frame_word(bp, 1016);
                return r0;
            }
        }
        30 => {
            pc = 31;
            'arm: {
                lr = (lr & 0x80000000);
                r1 = (lr | sh_lsr(r1, 12, &mut shc));
                let _s: u64 = ((r4) as u64) + (sh_lsr(r12, 1, &mut shc) as u64);
                res = (_s as u32);
                flag_c = (((_s >> 32) & 1) as i32);
                flag_v = (((((r4) ^ res) & ((sh_lsr(r12, 1, &mut shc)) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r4 = res;
                if (flag_z == 0 && (flag_n == flag_v)) {
                    let _d: i64 = ((r12) as i64) - (r4 as i64);
                    res = (_d as u32);
                    flag_c = ((_d >= 0)) as i32;
                    flag_v = (((((r12) ^ (r4)) & ((r12) ^ res)) >> 31) as i32) & 1;
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                    r5 = res;
                }
                if (flag_z == 0 && (flag_n == flag_v)) {
                    r1 = (r1 | sh_lsl(r4, 20, &mut shc));
                }
                if (flag_z == 0 && (flag_n == flag_v)) {
                    r4 = read_frame_word(bp, 1008);
                    r5 = read_frame_word(bp, 1012);
                    r6 = read_frame_word(bp, 1016);
                    return r0;
                }
            }
        }
        31 => {
            pc = 32;
            'arm: {
                r1 = (r1 | 0x00100000);
                lr = 0x00000000;
                let _d: i64 = ((r4) as i64) - (0x00000001 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r4) ^ (0x00000001)) & ((r4) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r4 = res;
                { pc = 0; break 'arm; }
            }
        }
        32 => {
            pc = 33;
            'arm: {
                r5 = (r12 & sh_lsr(r3, 20, &mut shc));
                res = (r4 ^ r12);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z != 0 {
                    res = (r5 ^ r12);
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                }
                if flag_z != 0 {
                    { pc = 17; break 'arm; }
                }
            }
        }
        33 => {
            pc = 34;
            'arm: {
                res = (r4 ^ r12);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z == 0 {
                    { pc = 37; break 'arm; }
                }
            }
        }
        34 => {
            pc = 35;
            'arm: {
                r4 = (r0 | sh_lsl(r1, 12, &mut shc));
                res = r4;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z == 0 {
                    { pc = 17; break 'arm; }
                }
            }
        }
        35 => {
            pc = 36;
            'arm: {
                res = (r5 ^ r12);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z == 0 {
                    { pc = 15; break 'arm; }
                }
            }
        }
        36 => {
            pc = 37;
            'arm: {
                r0 = r2;
                r1 = r3;
                { pc = 17; break 'arm; }
            }
        }
        37 => {
            pc = 38;
            'arm: {
                res = (r5 ^ r12);
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z == 0 {
                    { pc = 40; break 'arm; }
                }
            }
        }
        38 => {
            pc = 39;
            'arm: {
                r5 = (r2 | sh_lsl(r3, 12, &mut shc));
                res = r5;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z != 0 {
                    { pc = 14; break 'arm; }
                }
            }
        }
        39 => {
            pc = 40;
            'arm: {
                r0 = r2;
                r1 = r3;
                { pc = 17; break 'arm; }
            }
        }
        40 => {
            pc = 41;
            'arm: {
                r6 = (r0 | sh_lsl(r1, 1, &mut shc));
                res = r6;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z == 0 {
                    r6 = (r2 | sh_lsl(r3, 1, &mut shc));
                    res = r6;
                    flag_n = ((res >> 31) as i32);
                    flag_z = ((res == 0)) as i32;
                    if (shc >= 0) {
                        flag_c = shc;
                    }
                }
                if flag_z == 0 {
                    { pc = 7; break 'arm; }
                }
            }
        }
        41 => {
            pc = 42;
            'arm: {
                r4 = (r0 | sh_lsl(r1, 1, &mut shc));
                res = r4;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z == 0 {
                    { pc = 15; break 'arm; }
                }
            }
        }
        42 => {
            pc = 43;
            'arm: {
                r5 = (r2 | sh_lsl(r3, 1, &mut shc));
                res = r5;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if (shc >= 0) {
                    flag_c = shc;
                }
                if flag_z == 0 {
                    { pc = 14; break 'arm; }
                }
            }
        }
        43 => {
            pc = 44;
            'arm: {
                { pc = 17; break 'arm; }
                return r0;
            }
        }
            _ => return res,
        }
    }
}
