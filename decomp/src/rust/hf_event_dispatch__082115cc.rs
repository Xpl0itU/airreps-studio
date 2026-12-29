//! S865 stock function at 0x082115cc — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0821/hf_event_dispatch__082115cc.c` (Task
//! DO conversion, readable form). Idiom standard
//! v2; proof via fw_opt_driver_rs.py (see
//! RESULTS-NC2A).
//!
//! Understanding: full — the sink-service HFP event
//! dispatcher: event ids 0x30000002..0x3000001D are
//! logged through the table-driven log callee and
//! dispatched to 28 arms (the default arms return
//! 0); other ids log an error and return 0. The
//! arms work on the connection object resolved from
//! the event and on a 0x30-byte stack frame (the C's
//! `fr`, modelled here as a zeroed frame accessed
//! through the shared frame helpers). Transcribed
//! arm by arm from the readable C; the C's plain
//! accesses go through the shared volatile helpers
//! as everywhere in the port tree.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_frame_byte, read_frame_halfword, read_halfword_wide,
    read_word, write_byte_wide, write_frame_byte, write_frame_halfword, write_frame_word,
    write_halfword_wide, write_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fcb20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fcd20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fce0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fda96(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fdb00(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff2b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff830(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820bc84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820dfe4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e486(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e48e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e492(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e4aa(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e4ae(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e4b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e4b6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820eac0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820ec9c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820ed48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820ed9c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820f298(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082107fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082108c4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821092c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082109f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210ae8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210b48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210bb8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210f54(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08211158(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082114b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08211584(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082122d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212388(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082123c4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212494(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212bc8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212ca4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212e8c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212ec4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212ed0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821315c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08213398(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082134a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821484c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821a174(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821b39c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821bc78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f954(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082522c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082651e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826c5e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08275004(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082754a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082773ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08277440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08288bbc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08288c64(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08288c94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083062e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308db0(_: u32, _: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309510(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn hf_event_dispatch__082115cc(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let ev = a2;
    let mut frame_mem = core::mem::MaybeUninit::<[u8; 0x30]>::uninit();
    let fr = frame_mem.as_mut_ptr() as *mut u8;
    let frc = fr as *const u8;
    let mut fi: usize = 0;
    while fi < 0x30 {
        write_frame_byte(fr, fi, 0);
        fi += 1;
    }
    let fp = |off: u32| -> u32 { (fr as u32).wrapping_add(off) };
    let mut idx = a0.wrapping_sub(0x30000000);
    let logret: u32;
    if idx.wrapping_sub(2) <= 0x1B {
        let name = read_word(0x08310D8Cu32.wrapping_add(idx.wrapping_sub(2).wrapping_mul(4)));
        logret = unsafe { ext_08308db0(0x08339484, 0x08310D2D, 0x3EF, 1, 0x083109E1, name) };
    } else {
        unsafe { ext_08309260(0x08339484, 0x06075774, 1, a0) };
        return 0;
    }
    idx = idx.wrapping_sub(2);
    if idx > 0x1B {
        return 0;
    }
    match idx {
        0 => {
            let mut v = read_word(0x14233008);
            if v != 0 {
                unsafe { ext_08309510(v, 0, 0, 0) };
            }
            v = unsafe { ext_08288c64(read_word(ev), 0, 0, 0) };
            unsafe { ext_081fda96(v, 0, 2, a1) };
            0
        }
        1 => {
            write_frame_word(fr, 0x14, 0);
            write_frame_halfword(fr, 0x18, 0);
            let r7 = unsafe { ext_0820dfe4(logret, 0, 0, 0) };
            let mut r5 = unsafe { ext_08288c64(read_word(ev), 0, 0, 0) };
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            unsafe { ext_08210b48(obj, 1, 0, 0) };
            let mut r0v = unsafe { ext_082651e4(0, 0, 0, 0) };
            if read_byte(r0v + 4) != 0 {
                unsafe { ext_08212ca4(read_word(obj + 4), 0, 0, 0) };
            }
            if (read_word(r7) & 1) != 0 {
                unsafe { ext_0821315c(r5, 0, 0, 0) };
            }
            r0v = unsafe { ext_081fcb20(0x8801001E, 0, 0, 0) };
            if r0v == 0 || read_word(r0v + 4) != obj {
                r0v = unsafe { ext_0820ec9c(read_word(obj + 0xA4), 0, 0, 0) };
            } else {
                r0v = read_byte(obj + 0xA8);
            }
            unsafe { ext_083062e0(fp(0x24), 0xC, 0x08310984, r0v) };
            r0v = unsafe { ext_0820e4b2(fp(0x24), 0, 0, 0) };
            unsafe { ext_08288c94(read_word(obj + 4), fp(0x24), r0v & 0xFFFF, 0) };
            unsafe { ext_0820ed9c(read_word(obj + 0xA4), 1, 0, 0) };
            write_frame_byte(fr, 0x0C, 0x0D);
            write_frame_word(fr, 0x0D, 0);
            r0v = unsafe { ext_08213398(read_halfword_wide(obj + 0x12), 0, 0, 0) };
            write_frame_byte(fr, 0x0D, r0v as u8);
            r0v = unsafe { ext_0820ec9c(read_word(obj + 0xA4), 0, 0, 0) };
            write_frame_byte(fr, 0x0F, r0v as u8);
            write_frame_byte(fr, 0x10, 0);
            unsafe { ext_082134a4(r5, fp(0x0C), 0, 0) };
            unsafe { ext_081fda96(r5, 1, 2, a1) };
            r5 = unsafe { ext_0821f954(r5, fp(0x14), 0, 0) };
            if r5 == 0 {
                unsafe { ext_08309260(0x08339484, 0x06075850, 2, read_frame_halfword(frc, 0x16)) };
                if read_frame_halfword(frc, 0x16) == 0x47
                    && read_frame_halfword(frc, 0x14) == 0xF000
                {
                    write_frame_byte(fr, 0x0B, 1);
                    unsafe { ext_0826c5e0(0xFC10, fp(0x0B), 1, 0) };
                    let lo = read_word(0x0830A63E);
                    let hi = read_word(0x0830A642);
                    write_frame_word(fr, 0x1C, lo);
                    write_frame_word(fr, 0x20, hi);
                    unsafe { ext_08275004(fp(0x1C), 0, 0, 0) };
                    unsafe { ext_082773ec(r5, 0, 0, 0) };
                    unsafe { ext_0820bc84(0x0821082D, 0, 0, 0) };
                }
            }
            unsafe { ext_0821bc78(1, read_halfword_wide(obj + 0x12), 0, 0) };
            0
        }
        2 => {
            let r7 = read_byte(ev + 8);
            if r7 != 1 {
                unsafe { ext_08288bbc(read_word(ev), 0, 0, 0) };
                return 0;
            }
            let r5 = unsafe { ext_08211584(read_word(ev + 4), 0, 0, 0) };
            if r5 == 0 {
                return 0;
            }
            write_word(r5 + 4, read_word(ev));
            let r8 = unsafe { ext_08288bbc(read_word(ev), r7, 0, 0) };
            if r8 != 0 {
                write_word(r5 + 4, 0);
                unsafe { ext_08309260(0x08339484, 0x06075808, r7, a1) };
                return 0;
            }
            write_byte_wide(r5, r7);
            unsafe { ext_0820e4aa(r5 + 8, read_word(ev + 4), 6, 0) };
            unsafe { ext_08210bb8(r8, 0, 0, 0) };
            let r8b = unsafe { ext_0820eac0(read_word(ev + 4), 0x08210BCD, 0, 0) };
            write_word(r5 + 0xA4, r8b);
            if r8b == 0 {
                unsafe { ext_08267e20(0x060757A7 + 0x40, 0x060757A7, 0x411, 0) };
            }
            unsafe { ext_08210f54(r5, 0, 0, 0) };
            unsafe { ext_0820ed9c(read_word(r5 + 0xA4), 0, 0, 0) };
            0
        }
        3 => {
            write_frame_word(fr, 0x1C, 0);
            write_frame_halfword(fr, 0x20, 0);
            let r7 = unsafe { ext_08288c64(read_word(ev), 0, 0, 0) };
            let mut obj = unsafe { ext_082114b8(0, 0, 0, 0) };
            if obj == 0 {
                obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
                if obj == 0 {
                    return 0;
                }
            }
            write_frame_word(fr, 0x24, 0);
            write_frame_halfword(fr, 0x28, 0);
            unsafe { ext_0820e4aa(fp(0x24), obj + 8, 6, 0) };
            unsafe { ext_08210b48(obj, 0, 0, 0) };
            unsafe { ext_0820ed9c(read_word(obj + 0xA4), 2, 0, 0) };
            if (read_halfword_wide(obj + 0x14) & 2) != 0 {
                unsafe { ext_08309260(0x08339484, 0x060758AB, 0, a1) };
                let h = read_halfword_wide(obj + 0x14);
                write_halfword_wide(obj + 0x14, h & !3);
            }
            write_halfword_wide(obj + 0x12, 0);
            write_frame_byte(fr, 0x14, 0x0B);
            write_frame_byte(fr, 0x16, 0);
            write_frame_byte(fr, 0x18, 0);
            let mut r0v = unsafe { ext_08213398(0, 0, 0, 0) };
            write_frame_byte(fr, 0x15, r0v as u8);
            unsafe { ext_082134a4(fp(0x24), fp(0x14), 0, 0) };
            r0v = unsafe { ext_081fda96(fp(0x24), 1, 0, a1) };
            r0v = unsafe { ext_08212ec4(r0v, 0, 0, 0) };
            if obj == r0v {
                unsafe { ext_08212ed0(0, 0, 0, 0) };
            }
            if a1 == 0x03FFFFF5 {
                unsafe { ext_0821484c(fp(0x24), 0, 0, 0) };
            }
            r0v = unsafe { ext_0821f954(r7, fp(0x1C), 0, 0) };
            if r0v == 0 {
                unsafe { ext_08309260(0x08339484, 0x060758FD, 2, read_frame_halfword(frc, 0x1E)) };
                if read_frame_halfword(frc, 0x1E) == 0x47
                    && read_frame_halfword(frc, 0x1C) == 0xF000
                {
                    unsafe { ext_082773ec(2, 0, 0, 0) };
                }
            }
            r0v = unsafe { ext_081fcb20(0x88010029, 0, 0, 0) };
            if r0v == 0 {
                return 0;
            }
            if read_word(r0v + 4) != obj {
                return 0;
            }
            unsafe { ext_081fce0c(0x88010029, 0, 0, 0) };
            0
        }
        4 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            unsafe { ext_0820ed48(read_word(obj + 0xA4), read_byte(ev + 4), 0, 0) };
            let h = read_halfword_wide(obj + 0x14);
            write_halfword_wide(obj + 0x14, h | 1);
            unsafe { ext_082108c4(obj, 1, 0, 0) };
            write_frame_byte(fr, 0x24, 0);
            let mut r0v = unsafe { ext_081fdb00(0, 0, 0, 0) };
            let r6v = r0v;
            r0v = unsafe { ext_081ff2b0(obj + 8, 0, 0, 0) };
            if read_byte(0x14232CE8) != 0 {
                unsafe { ext_0820ed9c(read_word(obj + 0xA4), 3, 0, 0) };
                r0v = unsafe { ext_0820ed9c(read_word(obj + 0xA4), 0x82, 0, 0) };
            } else {
                let mut fall = true;
                if r6v == 0x40 {
                    r0v = unsafe { ext_08277440(r0v, fp(0x24), 0, 0) };
                    if r0v == 0 && read_frame_byte(frc, 0x24) != 1 {
                        r0v = unsafe { ext_08212bc8(0, 0, 0, 0) };
                        let h2 = read_halfword_wide(obj + 0x14);
                        write_halfword_wide(obj + 0x14, h2 | 0x80);
                        fall = false;
                    }
                }
                if fall {
                    unsafe { ext_0820ed9c(read_word(obj + 0xA4), 3, 0, 0) };
                    r0v = unsafe { ext_0820ed9c(read_word(obj + 0xA4), 0x82, 0, 0) };
                }
            }
            r0v = unsafe { ext_08210ae8(r0v, 0, 0, 0) };
            if r0v > 1 {
                unsafe { ext_081ff830(0xFF, 0, 0, 0) };
            }
            r0v = unsafe { ext_08211158(0, 0, 0, 0) };
            if r0v == 0 {
                r0v = unsafe { ext_081fcd20(0x88010023, r0v, 0x64, 0x082111B1) };
            }
            r0v = unsafe { ext_08212ec4(r0v, 0, 0, 0) };
            if r0v == 0 {
                r0v = unsafe { ext_08212e8c(obj, 0, 0, 0) };
            }
            r0v = unsafe { ext_0821a174(r0v, 0, 0, 0) };
            write_halfword_wide(obj + 0xAA, r0v);
            0
        }
        5 => {
            let handle = read_word(ev);
            let obj = unsafe { ext_082107fc(handle, 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            let r6v = unsafe { ext_08288c64(handle, 0, 0, 0) };
            write_frame_byte(fr, 0x24, 0x0E);
            write_frame_byte(fr, 0x26, 0);
            let mut r0v = unsafe { ext_0820ec9c(read_word(obj + 0xA4), 0, 0, 0) };
            write_frame_byte(fr, 0x27, r0v as u8);
            write_frame_byte(fr, 0x28, 0);
            unsafe { ext_082134a4(r6v, fp(0x24), 0, 0) };
            let h = read_halfword_wide(obj + 0x14);
            write_halfword_wide(obj + 0x14, h & !3);
            let sub = read_word(obj + 0xA4);
            let sb = read_byte(sub + 0x0E);
            write_byte_wide(sub + 0x0E, sb & !0x40);
            unsafe { ext_082108c4(obj, 0, 0, 0) };
            unsafe { ext_0820ed9c(read_word(obj + 0xA4), 4, 0, 0) };
            unsafe { ext_0820ed48(read_word(obj + 0xA4), 0, 0, 0) };
            write_frame_byte(fr, 0x1C, 0);
            r0v = unsafe { ext_081ff2b0(obj + 8, 0, 0, 0) };
            r0v = unsafe { ext_08277440(r0v, fp(0x1C), 0, 0) };
            if r0v == 0 && read_frame_byte(frc, 0x1C) == 1
                && (read_halfword_wide(obj + 0x14) & 0x80) != 0
            {
                r0v = unsafe { ext_08212bc8(0, 0, 0, 0) };
                let h2 = read_halfword_wide(obj + 0x14);
                write_halfword_wide(obj + 0x14, h2 & !0x80);
            }
            if (read_halfword_wide(obj + 0x14) & 0x100) != 0 {
                let h3 = read_halfword_wide(obj + 0x14);
                write_halfword_wide(obj + 0x14, h3 & !0x100);
                r0v = unsafe { ext_082109f4(obj, 0, 0, 0) };
            }
            r0v = unsafe { ext_08210ae8(r0v, 0, 0, 0) };
            if r0v <= 1 {
                r0v = unsafe { ext_081ff830(0xFF, 1, 0, 0) };
            }
            r0v = unsafe { ext_08210ae8(r0v, 0, 0, 0) };
            if r0v == 0 {
                let mut tp: u32 = 0x14232D58;
                let mut i = 0;
                while i < 4 {
                    r0v = unsafe { ext_081ff2b0(tp + 8, 0, 0, 0) };
                    if r0v != 0 && (read_halfword_wide(tp + 0x14) & 0x400) != 0 {
                        let th = read_halfword_wide(tp + 0x14);
                        write_halfword_wide(tp + 0x14, th & !0x400);
                        unsafe { ext_082754a0(r0v, fp(0x14), 0, 0) };
                    }
                    tp = tp.wrapping_add(0xAC);
                    i += 1;
                }
            }
            r0v = unsafe { ext_08212ec4(0, 0, 0, 0) };
            if obj != r0v {
                return 0;
            }
            if read_halfword_wide(obj + 0x12) != 0 {
                return 0;
            }
            let mut tp: u32 = 0x14232D58;
            let mut i = 0;
            while i < 4 {
                if (read_halfword_wide(tp + 0x14) & 1) != 0
                    && read_halfword_wide(tp + 0x12) != 0
                {
                    unsafe { ext_08212e8c(tp, 0, 0, 0) };
                }
                tp = tp.wrapping_add(0xAC);
                i += 1;
            }
            0
        }
        6 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            write_halfword_wide(obj + 0x0E, read_word(ev + 4));
            0
        }
        7 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            write_byte_wide(obj + 0x10, read_byte(ev + 4));
            0
        }
        8 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            unsafe { ext_082122d0(obj, read_byte(ev + 4), 0, 0) };
            if read_byte(ev + 4) == 1 {
                let h = read_halfword_wide(obj + 0x14);
                write_halfword_wide(obj + 0x14, h | 4);
            }
            if read_byte(ev + 4) == 0 {
                return 0;
            }
            if unsafe { ext_0820f298(read_word(obj + 0xA4), 0, 0, 0) } != 0 {
                return 0;
            }
            let h = read_halfword_wide(obj + 0x14);
            if (h & 3) != 3 {
                return 0;
            }
            write_halfword_wide(obj + 0x14, h & !2);
            unsafe { ext_0820ed9c(read_word(obj + 0xA4), 0x82, 0, 0) };
            0
        }
        9 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            unsafe { ext_08212388(obj, read_byte(ev + 4), 0, 0) };
            if read_halfword_wide(obj + 0x12) != 0x40 {
                return 0;
            }
            if unsafe { ext_0820f298(read_word(obj + 0xA4), 0, 0, 0) } != 0 {
                return 0;
            }
            let h = read_halfword_wide(obj + 0x14);
            let arg = if (h & 1) != 0 { 0x82 } else { 7 };
            unsafe { ext_0820ed9c(read_word(obj + 0xA4), arg, 0, 0) };
            0
        }
        10 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            unsafe { ext_082123c4(obj, read_byte(ev + 4), 0, 0) };
            let mut t = ((obj.wrapping_sub(0x14232D58)) as i32 >> 2) as u32;
            t = t.wrapping_mul(0x2FA0BE83).wrapping_add(0x100);
            if unsafe { ext_081fcb20(t, 0, 0, 0) } == 0 {
                return 0;
            }
            unsafe { ext_081fce0c(t, 0, 0, 0) };
            0
        }
        15 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            let h = read_halfword_wide(obj + 0x14);
            if (h & 0x20) != 0 {
                return 0;
            }
            write_halfword_wide(obj + 0x14, h | 0x20);
            unsafe { ext_0821b39c(1, obj + 8, 1, 0) };
            0
        }
        16 => {
            unsafe { ext_0821092c(read_word(ev), read_byte(ev + 4), ev + 6, read_byte(ev + 0x47)) };
            0
        }
        17 => {
            unsafe { ext_0821092c(read_word(ev), read_byte(ev + 4), ev + 6, read_byte(ev + 0x46)) };
            0
        }
        18 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            unsafe { ext_08212494(obj, ev, 0, 0) };
            if read_byte(ev + 6) == 0 {
                write_byte_wide(obj + 0xA2, read_byte(ev + 4));
            }
            if (read_halfword_wide(obj + 0x14) & 0x10) == 0 {
                return 0;
            }
            let buf = unsafe { ext_0820e492(0x8C, 0, 0, 0) };
            let r1v = unsafe { ext_08288c64(read_word(ev), 0, 0, 0) };
            if buf == 0 {
                return 0;
            }
            unsafe { ext_0820e4aa(buf, r1v, 6, 0) };
            write_byte_wide(buf + 6, read_byte(ev + 4));
            write_byte_wide(buf + 7, read_byte(ev + 5));
            write_byte_wide(buf + 8, read_byte(ev + 6));
            write_byte_wide(buf + 9, read_byte(ev + 7));
            write_byte_wide(buf + 0x0A, read_byte(ev + 8));
            write_halfword_wide(buf + 0x0C, read_halfword_wide(ev + 0x0A));
            write_byte_wide(buf + 0x4F, 0);
            unsafe { ext_0820e4aa(buf + 0x0E, ev + 0x0C, 0x40, 0) };
            unsafe { ext_082522c0(0xF8122004, buf, 0x8C, 0) };
            unsafe { ext_0820e486(buf, 0, 0, 0) };
            0
        }
        19 => {
            let buf = unsafe { ext_0820e492(0x8C, 0, 0, 0) };
            if buf != 0 {
                let r1v = unsafe { ext_08288c64(read_word(ev), 0, 0, 0) };
                unsafe { ext_0820e4aa(buf, r1v, 6, 0) };
                write_byte_wide(buf + 6, read_byte(ev + 4));
                unsafe { ext_082522c0(0xF8122003, buf, 0x8C, 0) };
                unsafe { ext_0820e486(buf, 0, 0, 0) };
            }
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            unsafe { ext_081fcb20(0x88010029, 0, 0, 0) };
            if read_byte(ev + 4) != 0 {
                return 0;
            }
            let r0v = unsafe { ext_081fcb20(0x88010029, 0, 0, 0) };
            if r0v == 0 {
                return 0;
            }
            if read_word(r0v + 4) != obj {
                return 0;
            }
            unsafe { ext_081fce0c(0x88010029, 0, 0, 0) };
            0
        }
        20 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            write_byte_wide(obj + 0xA8, read_byte(ev + 4));
            if unsafe { ext_081fcb20(0x8801001E, 0, 0, 0) } != 0 {
                return 0;
            }
            unsafe { ext_081fcd20(0x8801001E, obj, 0x50, 0x08210EF1) };
            0
        }
        22 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            let mut h = read_halfword_wide(obj + 0x0E);
            if read_byte(ev + 4) != 0 {
                h |= 8;
            } else {
                h &= !8;
            }
            write_halfword_wide(obj + 0x0E, h);
            0
        }
        23 => {
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            if (read_halfword_wide(obj + 0x14) & 0x10) == 0 {
                return 0;
            }
            let buf = unsafe { ext_0820e492(0x8C, 0, 0, 0) };
            let h = read_halfword_wide(obj + 0x14);
            write_halfword_wide(obj + 0x14, h & !0x10);
            if buf == 0 {
                return 0;
            }
            unsafe { ext_0820e4aa(buf, obj + 8, 6, 0) };
            write_byte_wide(buf + 0x4F, 1);
            unsafe { ext_082522c0(0xF8122004, buf, 0x8C, 0) };
            unsafe { ext_0820e486(buf, 0, 0, 0) };
            0
        }
        24 => {
            let handle = read_word(ev);
            let obj = unsafe { ext_082107fc(handle, 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            let sub = read_word(obj + 0xA4);
            if read_byte(ev + 4) == 1 {
                let r4v = unsafe { ext_08288c64(handle, 0, 0, 0) };
                write_frame_byte(fr, 0x24, 0x0E);
                write_frame_byte(fr, 0x26, 1);
                let t = unsafe { ext_0820ec9c(read_word(obj + 0xA4), 0, 0, 0) };
                write_frame_byte(fr, 0x27, t as u8);
                write_frame_byte(fr, 0x28, 0);
                unsafe { ext_082134a4(r4v, fp(0x24), 0, 0) };
                let sb = read_byte(sub + 0x0E);
                write_byte_wide(sub + 0x0E, sb | 0x40);
                unsafe { ext_0820ed9c(read_word(obj + 0xA4), 5, 0, 0) };
            } else {
                let sb = read_byte(sub + 0x0E);
                write_byte_wide(sub + 0x0E, sb & !0x40);
                unsafe { ext_0820ed9c(read_word(obj + 0xA4), 6, 0, 0) };
            }
            0
        }
        25 => {
            let v = read_word(ev + 4);
            unsafe { ext_0820e48e(fp(0x24), 0, 2, 0) };
            let mut r0v = unsafe { ext_0820e4b2(v, 0, 0, 0) };
            unsafe { ext_08309260(0x08339484, 0x06075959, 1, r0v & 0xFFFF) };
            let inner1 = unsafe { ext_081cb184(0x083109D2, 0, 0, 0) };
            r0v = unsafe { ext_0820e4ae(v, 0x083109D2, inner1, 0) };
            let mut r7 = r0v;
            let mut to_alloc = false;
            if r0v != 0 {
                let inner2 = unsafe { ext_081cb184(0x083109D8, 0, 0, 0) };
                r0v = unsafe { ext_0820e4ae(v, 0x083109D8, inner2, 0) };
                if r0v != 0 {
                    to_alloc = true;
                } else {
                    r7 = 1;
                }
            }
            if !to_alloc {
                let base = if r7 != 0 { 0x083109D8 } else { 0x083109D2 };
                let mut cidx = (unsafe { ext_081cb184(base, 0, 0, 0) }) as u8;
                loop {
                    let d = read_byte(v.wrapping_add(cidx as u32)).wrapping_sub(0x20);
                    if d > 0x1D {
                        break;
                    }
                    if ((0x24000001u32 >> d) & 1) == 0 {
                        break;
                    }
                    cidx = cidx.wrapping_add(1);
                }
                let cls = read_byte(0x08310D4Cu32.wrapping_add(r7.wrapping_mul(8)));
                write_frame_byte(fr, 0x24, cls as u8);
                if cls == 2 {
                    unsafe { ext_08309260(0x08339484, 0x06075990, 1, 0) };
                    r0v = unsafe { ext_0820e4b6(v.wrapping_add(cidx as u32), 1, 0, 0) };
                    write_frame_byte(fr, 0x25, r0v as u8);
                }
            }
            let handle = read_word(ev);
            let buf = unsafe { ext_0820e492(0x8C, 0, 0, 0) };
            let r1v = unsafe { ext_08288c64(handle, 0, 0, 0) };
            if buf == 0 {
                return 0;
            }
            if read_frame_byte(frc, 0x24) == 2 {
                unsafe { ext_0820e4aa(buf, r1v, 6, 0) };
                write_byte_wide(buf + 6, read_frame_byte(frc, 0x25));
                unsafe { ext_082522c0(0xF8122006, buf, 0x8C, 0) };
            }
            unsafe { ext_0820e486(buf, 0, 0, 0) };
            0
        }
        27 => {
            if read_byte(ev + 5) == 0 {
                return 0;
            }
            let obj = unsafe { ext_082107fc(read_word(ev), 0, 0, 0) };
            if obj == 0 {
                return 0;
            }
            let b = read_byte(obj + 0x11);
            write_byte_wide(obj + 0x11, b | read_byte(ev + 4));
            0
        }
        _ => 0,
    }
}
