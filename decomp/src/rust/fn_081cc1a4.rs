//! S865 stock function at 0x081cc1a4 — Rust port (Task NV-A) of the
//! C source of record `src/app/081c/app_fn_081cc1a4.c`. Faithful transliteration of the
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

#[no_mangle]
pub extern "C" fn fn_081cc1a4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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
                let _d: i64 = ((r1) as i64) - (0x00000003 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r1) ^ (0x00000003)) & ((r1) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_c != 0 {
                    r1 = 0x00000003;
                }
                let _d: i64 = ((r2) as i64) - (0x00000001 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r2) ^ (0x00000001)) & ((r2) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z != 0 {
                    r1 = (r1 | 0x00000004);
                }
                let _d: i64 = ((r3) as i64) - (0x00000001 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r3) ^ (0x00000001)) & ((r3) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z != 0 {
                    { pc = 3; break 'arm; }
                }
            }
        }
        1 => {
            pc = 2;
            'arm: {
                let _d: i64 = ((r3) as i64) - (0x00000002 as i64);
                res = (_d as u32);
                flag_c = ((_d >= 0)) as i32;
                flag_v = (((((r3) ^ (0x00000002)) & ((r3) ^ res)) >> 31) as i32) & 1;
                flag_n = ((res >> 31) as i32);
                flag_z = ((res == 0)) as i32;
                if flag_z == 0 {
                    { pc = 4; break 'arm; }
                }
            }
        }
        2 => {
            pc = 3;
            'arm: {
                write_byte_wide(r0.wrapping_add(28), ((r1 as u8)) as u32);
                return r0;
            }
        }
        3 => {
            pc = 4;
            'arm: {
                r1 = (r1 | 0x00000008);
                { pc = 2; break 'arm; }
            }
        }
        4 => {
            pc = 5;
            'arm: {
                r1 = (r1 | 0x00000020);
                { pc = 2; break 'arm; }
                return r0;
            }
        }
            _ => return res,
        }
    }
}
