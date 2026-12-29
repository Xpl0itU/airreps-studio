//! S865 stock function at 0x081cbe10 — Rust port (Task NV-A) of the
//! C source of record `src/app/081c/app_fn_081cbe10.c`. Faithful transliteration of the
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
pub extern "C" fn fn_081cbe10(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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
    let mut pc: u32 = 0;
    loop {
        match pc {
        0 => {
            pc = 1;
            'arm: {
                r3 = 0x0830C24C;
                r2 = read_word(r3.wrapping_add((r0 << 2)));
                r3 = 0x0830C220;
                write_frame_word(bp, 1012, r4);
                write_frame_word(bp, 1016, r5);
                write_frame_word(bp, 1020, lr);
                r4 = read_word(r3.wrapping_add((r0 << 3)));
                r3 = r3 + sh_lsl(r0, 3, &mut shc);
                let _d: i64 = ((r0) as i64) - (0x00000002 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r0) ^ (0x00000002)) & ((r0) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                r1 = read_word(r3.wrapping_add(4));
                r3 = 0x0428F92C;
                write_word(r3, (r0 as u32));
                if (flag_c == 0 || flag_z != 0) {
                    { pc = 3; break 'arm; }
                }
            }
        }
        1 => {
            pc = 2;
            'arm: {
                r0 = !0x00000003;
            }
        }
        2 => {
            pc = 3;
            'arm: {
                r4 = read_frame_word(bp, 1012);
                r5 = read_frame_word(bp, 1016);
                return r0;
            }
        }
        3 => {
            pc = 4;
            'arm: {
                r5 = 0x14208FDC;
                r5 = read_byte(r5.wrapping_add((r0 << 2)));
                r0 = 0x0830C1D0;
                r0 = read_word(r0.wrapping_add((r5 << 2)));
                write_word(r3.wrapping_add(4), (r0 as u32));
                r0 = read_word(r2.wrapping_add(8));
                write_word(r3.wrapping_add(8), (r0 as u32));
                r0 = read_word(r2.wrapping_add(20));
                write_word(r3.wrapping_add(16), (r0 as u32));
                r0 = read_word(r2.wrapping_add(12));
                write_word(r3.wrapping_add(12), (r0 as u32));
                r0 = read_word(r2.wrapping_add(24));
                write_word(r3.wrapping_add(20), (r0 as u32));
                r0 = read_word(r2.wrapping_add(28));
                write_word(r3.wrapping_add(24), (r0 as u32));
                r0 = read_word(r2.wrapping_add(36));
                write_word(r3.wrapping_add(28), (r0 as u32));
                r0 = read_word(r2.wrapping_add(52));
                write_word(r3.wrapping_add(32), (r0 as u32));
                r0 = read_word(r2.wrapping_add(56));
                write_word(r3.wrapping_add(36), (r0 as u32));
                r0 = read_word(r2.wrapping_add(64));
                write_word(r3.wrapping_add(40), (r0 as u32));
                r0 = read_word(r2.wrapping_add(68));
                write_word(r3.wrapping_add(44), (r0 as u32));
                r0 = read_word(r2.wrapping_add(72));
                write_word(r3.wrapping_add(48), (r0 as u32));
                r0 = read_word(r2.wrapping_add(76));
                write_word(r3.wrapping_add(52), (r0 as u32));
                r0 = read_word(r2.wrapping_add(80));
                write_word(r3.wrapping_add(56), (r0 as u32));
                r0 = read_word(r2.wrapping_add(84));
                write_word(r3.wrapping_add(60), (r0 as u32));
                r2 = read_word(r2.wrapping_add(88));
                write_word(r3.wrapping_add(64), (r2 as u32));
                r2 = read_word(r4);
                write_word(r3.wrapping_add(68), (r2 as u32));
                r2 = read_word(r4.wrapping_add(4));
                write_word(r3.wrapping_add(72), (r2 as u32));
                r2 = read_word(r4.wrapping_add(28));
                write_word(r3.wrapping_add(76), (r2 as u32));
                r2 = read_word(r4.wrapping_add(48));
                write_word(r3.wrapping_add(80), (r2 as u32));
                r2 = read_word(r4.wrapping_add(52));
                write_word(r3.wrapping_add(84), (r2 as u32));
                r2 = read_word(r1);
                write_word(r3.wrapping_add(88), (r2 as u32));
                r2 = read_word(r1.wrapping_add(4));
                write_word(r3.wrapping_add(92), (r2 as u32));
                r2 = read_word(r1.wrapping_add(28));
                write_word(r3.wrapping_add(96), (r2 as u32));
                r2 = read_word(r1.wrapping_add(48));
                write_word(r3.wrapping_add(100), (r2 as u32));
                r2 = read_word(r1.wrapping_add(52));
                write_word(r3.wrapping_add(104), (r2 as u32));
                r2 = 0x00000001;
                res = r2;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                write_word(r3.wrapping_add(108), (r2 as u32));
                r0 = 0x00000000;
                res = r0;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                { pc = 2; break 'arm; }
                return r0;
            }
        }
            _ => return res,
        }
    }
}
