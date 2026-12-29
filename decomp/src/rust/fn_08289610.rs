//! S865 stock function at 0x08289610 — Rust port (Task
//! NC2-B) of the C source of record in
//! `src/app/0828/app_fn_08289610.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — the HFP AT-command handler
//! as rendered: it scans the input string for a
//! terminator class, resolves the command through the
//! table at 0x0832D580, tokenises the argument area
//! into a stack buffer through 0x08289596, and
//! dispatches on the command class byte (the table
//! byte at 0x0832D57C + class*8) to per-class field
//! extraction through 0x0828BD74/0x0828BDD8 into the
//! output record at the third argument. The render's
//! label graph is deeply cross-linked, so the port
//! carries it as an explicit block state machine over
//! register-faithful locals — the same values, the
//! same order, the same memory traffic as the C
//! source of record. The render's frame is a local
//! buffer: only offsets 912..937 are touched (the
//! token area), zeroed up front exactly as the render
//! zeroes its frame.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    arm_lsl, read_byte, read_frame_byte, read_frame_word, read_word, write_byte,
    write_frame_byte, write_frame_word, write_halfword, write_word,
};

extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283808(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08289596(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828bd74(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828bdd8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Block ids for the state machine, named by the
// render's label addresses.
const B_961C: u32 = 0;
const B_9636: u32 = 1;
const B_9640: u32 = 2;
const B_9644: u32 = 3;
const B_964A: u32 = 4;
const B_9650: u32 = 5;
const B_9662: u32 = 6;
const B_9682: u32 = 7;
const B_968C: u32 = 8;
const B_9694: u32 = 9;
const B_96A2: u32 = 10;
const B_96AA: u32 = 11;
const B_96CA: u32 = 12;
const B_96F2: u32 = 13;
const B_9706: u32 = 14;
const B_970C: u32 = 15;
const B_9714: u32 = 16;
const B_971A: u32 = 17;
const B_9722: u32 = 18;
const B_9736: u32 = 19;
const B_974A: u32 = 20;
const B_9750: u32 = 21;
const B_9754: u32 = 22;
const B_975A: u32 = 23;
const B_9764: u32 = 24;
const B_977A: u32 = 25;
const B_9784: u32 = 26;
const B_9786: u32 = 27;
const B_978C: u32 = 28;
const B_9794: u32 = 29;
const B_979E: u32 = 30;
const B_97A2: u32 = 31;
const B_97AA: u32 = 32;
const B_97B0: u32 = 33;
const B_97C0: u32 = 34;
const B_97D0: u32 = 35;
const B_97D8: u32 = 36;
const B_97E0: u32 = 37;
const B_9800: u32 = 38;
const B_980A: u32 = 39;
const B_9810: u32 = 40;
const B_981A: u32 = 41;
const B_9824: u32 = 42;
const B_983E: u32 = 43;
const B_9842: u32 = 44;
const B_984C: u32 = 45;
const B_9858: u32 = 46;
const B_986A: u32 = 47;
const B_9882: u32 = 48;
const B_988E: u32 = 49;
const B_9896: u32 = 50;
const B_98A4: u32 = 51;
const B_98AA: u32 = 52;
const B_98C0: u32 = 53;
const B_98F8: u32 = 54;
const B_991E: u32 = 55;
const B_9932: u32 = 56;
const B_9950: u32 = 57;
const B_9956: u32 = 58;
const B_9958: u32 = 59;
const B_995E: u32 = 60;
const B_9972: u32 = 61;
const B_997E: u32 = 62;
const B_9988: u32 = 63;
const B_999C: u32 = 64;
const B_99B0: u32 = 65;
const B_99D8: u32 = 66;
const B_99EC: u32 = 67;
const B_99F0: u32 = 68;
const B_9A04: u32 = 69;
const B_9A10: u32 = 70;
const B_9A1E: u32 = 71;
const B_9A26: u32 = 72;
const B_9A42: u32 = 73;
const B_9A5E: u32 = 74;
const B_97EC: u32 = 75;

#[no_mangle]
pub extern "C" fn fn_08289610(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The render's frame, offsets 912.. relative here.
    let mut frame = core::mem::MaybeUninit::<[u8; 128]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    let mut zi = 0usize;
    while zi < 128 {
        write_frame_byte(fp, zi, 0);
        zi += 1;
    }
    let fb = fp as u32;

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
    let mut r10: u32 = 0;
    let mut r11: u32 = 0;
    let mut r12: u32 = 0;

    // Entry block.
    r4 = r2;
    r2 = 0x00400009;
    r1 = r1.wrapping_add(r0);
    let mut pc = B_961C;
    loop {
        match pc {
            B_961C => {
                let c = read_byte(r0);
                let sub = c.wrapping_sub(0x0A);
                let fc = c >= 0x0A;
                let fz = sub == 0;
                let _ = (fc, fz);
                r3 = sub & 0xFF;
                r8 = r1.wrapping_sub(r0);
                let fc2 = r3 >= 0x16;
                let fz2 = r3 == 0x16;
                r5 = r0;
                r8 &= 0xFFFF;
                r0 = r0.wrapping_add(1);
                pc = if fc2 && !fz2 { B_9A5E } else { B_9636 };
            }
            B_9636 => {
                let bit = (r2 >> (r3 & 0xFF)) & 1;
                r3 = bit;
                pc = if bit != 0 { B_961C } else { B_9640 };
            }
            B_9640 => {
                r9 = 0x0832D580;
                pc = B_9644;
            }
            B_9644 => {
                let fz = r3.wrapping_sub(0x10) == 0;
                r2 = r3 & 0xFF;
                pc = if !fz { B_9662 } else { B_964A };
            }
            B_964A => {
                let fz = r2.wrapping_sub(0x10) == 0;
                pc = if !fz { B_9956 } else { B_9650 };
            }
            B_9650 => {
                // SAFETY: FFI call to the chain-bound callee.
                unsafe { ext_081fc2e4(0x0832D44F, 0x06030B65, 0, r3) };
                write_byte(r4, 0x14);
                write_word(r4 + 4, r5);
                pc = B_9750;
            }
            B_9662 => {
                r6 = read_word(r9 + (r3 << 3));
                r10 = r3;
                // SAFETY: FFI call to the chain-bound callee.
                let v = unsafe { ext_081cb184(r6, r1, r2, r3) };
                r1 = r6;
                r2 = v;
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_08283808(r5, r1, r2, r3) };
                r3 = r10.wrapping_add(1);
                r7 = w;
                r0 = w;
                pc = if w != 0 { B_9644 } else { B_9682 };
            }
            B_9682 => {
                // SAFETY: FFI call to the chain-bound callee.
                let v = unsafe { ext_081cb184(r6, r1, r2, r3) };
                r6 = v & 0xFF;
                r0 = r7;
                pc = B_968C;
            }
            B_968C => {
                r2 = r0 & 0xFF;
                let fc = r2 >= r8;
                if !fc {
                    pc = B_96F2;
                } else {
                    r2 = 0x24000001;
                    pc = B_9694;
                }
            }
            B_9694 => {
                let c = read_byte(r5 + r6);
                let sub = c.wrapping_sub(0x20);
                r3 = sub & 0xFF;
                let fc = r3 >= 0x1D;
                let fz = r3 == 0x1D;
                r9 = r5 + r6;
                pc = if fc && !fz { B_96AA } else { B_96A2 };
            }
            B_96A2 => {
                let v = r3;
                let shifted = arm_lsl(v, 31);
                r3 = shifted;
                let fn_ = shifted >> 31 != 0;
                pc = if fn_ { B_9706 } else { B_96AA };
            }
            B_96AA => {
                r1 = r8.wrapping_sub(r6) & 0xFFFF;
                r7 = fb + 12;
                r2 = r7;
                // SAFETY: FFI call to the chain-bound callee.
                let v = unsafe { ext_08289596(r9, r1, r2, r3) };
                let cls = read_byte(0x0832D57C + (r10 << 3));
                write_byte(r4, cls as u8);
                r8 = v;
                r0 = v;
                r3 = cls;
                let fc = cls >= 0x11;
                let fz = cls == 0x11;
                pc = if fc && !fz { B_9956 } else { B_96CA };
            }
            B_96CA => {
                pc = match r3 {
                    0 | 1 | 2 => B_9750,
                    3 | 4 => B_99F0,
                    5 => B_9722,
                    6 => B_970C,
                    7 => B_97E0,
                    8 | 9 => B_9956,
                    10 => B_98C0,
                    11 => B_98F8,
                    12 => B_9932,
                    13 => B_991E,
                    14 => B_9932,
                    15 => B_9950,
                    16 => B_99F0,
                    17 => B_9A04,
                    _ => return r0,
                };
            }
            B_96F2 => {
                let c = read_byte(r5 + r2);
                let v1 = c.wrapping_sub(0x61);
                let fc = v1 >= 0x19;
                let fz = v1 == 0x19;
                if !fc || fz {
                    let nv = c.wrapping_sub(0x20) & 0xFF;
                    write_byte(r5 + r2, nv as u8);
                }
                r0 = r0.wrapping_add(1);
                pc = B_968C;
            }
            B_9706 => {
                r0 = r6.wrapping_add(1);
                r6 = r0 & 0xFF;
                pc = B_9694;
            }
            B_970C => {
                r0 = 0;
                r1 = fb + 13;
                r5 = 0;
                pc = B_9714;
            }
            B_9714 => {
                let idx = r0 & 0xFF;
                let fc = r8 >= idx;
                let fz = r8 == idx;
                pc = if !fc || fz { B_9750 } else { B_971A };
            }
            B_971A => {
                r3 = 0;
                r7 = read_byte(r1);
                r6 = 0;
                pc = B_9786;
            }
            B_9722 => {
                let b1 = read_frame_byte(fp, 13);
                if b1 != 0 {
                    let v = read_frame_byte(fp, 12).wrapping_add(r6).wrapping_add(r5);
                    // SAFETY: FFI call to the chain-bound callee.
                    let w = unsafe { ext_0828bd74(v, b1, r2, r3) };
                    write_word(r4 + 4, w);
                }
                pc = B_9736;
            }
            B_9736 => {
                let b1 = read_frame_byte(fp, 15);
                if b1 != 0 {
                    let v = read_frame_byte(fp, 14).wrapping_add(r6).wrapping_add(r5);
                    // SAFETY: FFI call to the chain-bound callee.
                    let w = unsafe { ext_0828bdd8(v, b1, r2, r3) };
                    write_byte(r4 + 9, w as u8);
                }
                pc = B_974A;
            }
            B_974A => {
                let b1 = read_frame_byte(fp, 17);
                r1 = b1;
                pc = if b1 != 0 { B_9754 } else { B_9750 };
            }
            B_9750 => {
                r0 = 0;
                pc = B_9958;
            }
            B_9754 => {
                r0 = read_frame_byte(fp, 16).wrapping_add(r6);
                pc = B_975A;
            }
            B_975A => {
                r0 = r0.wrapping_add(r5);
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_0828bdd8(r0, r1, r2, r3) };
                write_byte(r4 + 8, w as u8);
                r0 = w;
                pc = B_9750;
            }
            B_9764 => {
                r12 = r9 + r3;
                let inner = read_byte(r1.wrapping_sub(1));
                let c = read_byte(r12 + inner);
                r12 = c.wrapping_sub(0x30);
                let fc = r12 >= 9;
                let fz = r12 == 9;
                if !fc || fz {
                    r5 = c;
                    pc = B_9784;
                } else {
                    r3 = c;
                    pc = B_977A;
                }
            }
            B_977A => {
                let v = r3 & 0xDF;
                if v == 0x58 {
                    r6 = 1;
                }
                pc = B_9784;
            }
            B_9784 => {
                r3 = r3.wrapping_add(1);
                pc = B_9786;
            }
            B_9786 => {
                let idx = r3 & 0xFF;
                let fc = r7 >= idx;
                let fz = r7 == idx;
                pc = if fc && !fz { B_9764 } else { B_978C };
            }
            B_978C => {
                let v = r5.wrapping_sub(0x30);
                let fc = v >= 4;
                let fz = v == 4;
                r3 = v;
                pc = if fc && !fz { B_97AA } else { B_9794 };
            }
            B_9794 => {
                pc = match r3 {
                    0 => B_97A2,
                    1 => B_97B0,
                    2 => B_97C0,
                    3 => B_97D0,
                    4 => B_97D8,
                    _ => return r0,
                };
            }
            B_979E => {
                pc = B_9784;
            }
            B_97A2 => {
                r3 = read_byte(r4 + 4) | 1;
                write_byte(r4 + 4, r3 as u8);
                pc = B_97AA;
            }
            B_97AA => {
                r0 = r0.wrapping_add(1);
                r1 = r1.wrapping_add(2);
                pc = B_9714;
            }
            B_97B0 => {
                let cur = read_byte(r4 + 4);
                r3 = if r6 == 0 { cur | 2 } else { cur | 4 };
                write_byte(r4 + 4, r3 as u8);
                pc = B_97AA;
            }
            B_97C0 => {
                let cur = read_byte(r4 + 4);
                r3 = if r6 == 0 { cur | 8 } else { cur | 0x10 };
                write_byte(r4 + 4, r3 as u8);
                pc = B_97AA;
            }
            B_97D0 => {
                r3 = read_byte(r4 + 4) | 0x20;
                write_byte(r4 + 4, r3 as u8);
                pc = B_97AA;
            }
            B_97D8 => {
                r3 = read_byte(r4 + 4) | 0x40;
                write_byte(r4 + 4, r3 as u8);
                pc = B_97AA;
            }
            B_97E0 => {
                let idx = read_frame_byte(fp, 12);
                let c = read_byte(r9 + idx);
                pc = if c != 0x28 { B_9882 } else { B_97EC };
            }
            B_97EC => {
                r1 = 0;
                r3 = 8;
                r8 = (((r0 << 16) as i32) >> 16) as u32;
                write_byte(r4, 8);
                r8 = r7.wrapping_add(arm_lsl(r8, 1));
                r10 = 0;
                r11 = 0;
                r2 = r6.wrapping_add(1);
                pc = B_9800;
            }
            B_9800 => {
                if r7 == r8 {
                    pc = B_980A;
                } else {
                    let fc = r10 >= 8;
                    let fz = r10 == 8;
                    pc = if !fc || fz { B_9810 } else { B_980A };
                }
            }
            B_980A => {
                write_byte(r4 + 4, r10 as u8);
                pc = B_9750;
            }
            B_9810 => {
                if r1 == 1 {
                    pc = B_9842;
                } else if r1 == 2 {
                    pc = B_9858;
                } else if r1 != 0 {
                    pc = B_983E;
                } else {
                    pc = B_981A;
                }
            }
            B_981A => {
                let c = read_byte(r7);
                let at = read_byte(r5 + c.wrapping_add(r6));
                pc = if at != 0x28 { B_983E } else { B_9824 };
            }
            B_9824 => {
                let b = read_byte(r7 + 1);
                write_frame_word(fp, 4, r2);
                let diff = b.wrapping_sub(1);
                r1 = diff & 0xFFFF;
                r0 = r0.wrapping_add(1).wrapping_add(r5);
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_0828bd74(r0, r1, r2, r3) };
                let slot = r4.wrapping_add(arm_lsl(r10, 3));
                r2 = read_frame_word(fp, 4);
                write_word(slot + 8, w);
                r0 = w;
                r1 = 1;
                pc = B_983E;
            }
            B_983E => {
                r7 = r7.wrapping_add(2);
                pc = B_9800;
            }
            B_9842 => {
                let c = read_byte(r7);
                let v = read_byte(r9 + c);
                pc = if v != 0x28 { B_983E } else { B_984C };
            }
            B_984C => {
                let slot = r4.wrapping_add(arm_lsl(r10, 3));
                r3 = r3.wrapping_add(r2).wrapping_add(r5);
                write_word(slot + 12, r3);
                r1 = 2;
                pc = B_9858;
            }
            B_9858 => {
                let c1 = read_byte(r7);
                let c2 = read_byte(r7 + 1);
                let s3 = c1.wrapping_add(r6).wrapping_add(c2);
                r3 = s3;
                let p = r5.wrapping_add(s3);
                let ch = read_byte(p.wrapping_sub(1));
                r0 = p;
                pc = if ch != 0x29 { B_983E } else { B_986A };
            }
            B_986A => {
                let s3 = r3.wrapping_sub(2);
                r3 = s3;
                let c4 = read_byte(r5 + s3);
                if c4 == 0x29 {
                    r10 = r10.wrapping_add(1);
                    write_byte(r5 + s3, r11 as u8);
                    r10 &= 0xFF;
                    r1 = 0;
                }
                pc = B_983E;
            }
            B_9882 => {
                r10 = r4;
                write_byte(r10, 9);
                r10 = r10.wrapping_add(5);
                r9 = 0;
                pc = B_988E;
            }
            B_988E => {
                let idx = r9 & 0xFF;
                let fc = r8 >= idx;
                let fz = r8 == idx;
                pc = if !fc || fz { B_98A4 } else { B_9896 };
            }
            B_9896 => {
                r9 = r9.wrapping_add(1);
                let fz = r9 == 0x0A;
                r7 = r7.wrapping_add(2);
                pc = if !fz { B_98AA } else { B_98A4 };
            }
            B_98A4 => {
                write_byte(r4 + 4, r8 as u8);
                pc = B_9750;
            }
            B_98AA => {
                let v = read_byte(r7.wrapping_sub(2));
                let w1 = read_byte(r7.wrapping_sub(1));
                let arg = v.wrapping_add(r6).wrapping_add(r5);
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_0828bdd8(arg, w1, r2, r3) };
                write_byte(r10, w as u8);
                r0 = w;
                r10 = r10.wrapping_add(1);
                pc = B_988E;
            }
            B_98C0 => {
                let v = read_frame_byte(fp, 12).wrapping_add(r6).wrapping_add(r5);
                let b1 = read_frame_byte(fp, 13);
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_0828bd74(v, b1, r2, r3) };
                write_word(r4 + 4, w);
                r0 = read_frame_byte(fp, 14).wrapping_add(r6);
                r1 = read_frame_byte(fp, 15);
                pc = B_975A;
            }
            B_98F8 => {
                let v = read_frame_byte(fp, 12).wrapping_add(r6).wrapping_add(r5);
                let b1 = read_frame_byte(fp, 13);
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_0828bdd8(v, b1, r2, r3) };
                write_byte(r4 + 4, w as u8);
                let v2 = read_frame_byte(fp, 14).wrapping_add(r6).wrapping_add(r5);
                let b2 = read_frame_byte(fp, 15);
                // SAFETY: FFI call to the chain-bound callee.
                let w2 = unsafe { ext_0828bdd8(v2, b2, r2, r3) };
                write_byte(r4 + 5, w2 as u8);
                r0 = w2;
                pc = B_9750;
            }
            B_991E => {
                let v = read_frame_byte(fp, 12).wrapping_add(r6).wrapping_add(r5);
                let b1 = read_frame_byte(fp, 13);
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_0828bdd8(v, b1, r2, r3) };
                write_halfword(r4 + 4, w as u16);
                r0 = w;
                pc = B_9750;
            }
            B_9932 => {
                let b = read_frame_byte(fp, 13);
                if b == 0 {
                    pc = B_9750;
                } else {
                    let idx = read_frame_byte(fp, 12);
                    let c = read_byte(r9 + idx);
                    if c == 0x30 {
                        pc = B_9750;
                    } else {
                        write_byte(r4 + 4, 1);
                        pc = B_9750;
                    }
                }
            }
            B_9950 => {
                let b = read_frame_byte(fp, 13);
                pc = if b != 0 { B_995E } else { B_9956 };
            }
            B_9956 => {
                r0 = 0x03FFFFF1;
                pc = B_9958;
            }
            B_9958 => {
                return r0;
            }
            B_995E => {
                let idx = read_frame_byte(fp, 12);
                let c = read_byte(r9 + idx);
                let v = c.wrapping_sub(0x30);
                write_byte(r4 + 4, v as u8);
                r3 = v;
                let b2 = read_frame_byte(fp, 15);
                pc = if b2 == 0 { B_99EC } else { B_9972 };
            }
            B_9972 => {
                let idx = read_frame_byte(fp, 14);
                let c = read_byte(r9 + idx);
                r3 = c.wrapping_sub(0x30) & 0xFF;
                pc = B_997E;
            }
            B_99EC => {
                r3 = 0xFF;
                pc = B_997E;
            }
            B_997E => {
                write_byte(r4 + 5, r3 as u8);
                let b3 = read_frame_byte(fp, 17);
                pc = if b3 == 0 { B_9956 } else { B_9988 };
            }
            B_9988 => {
                let idx = read_frame_byte(fp, 16);
                let c = read_byte(r9 + idx);
                let v = c.wrapping_sub(0x30);
                write_byte(r4 + 6, v as u8);
                r3 = v;
                let b4 = read_frame_byte(fp, 19);
                pc = if b4 == 0 { B_9956 } else { B_999C };
            }
            B_999C => {
                let idx = read_frame_byte(fp, 18);
                let c = read_byte(r9 + idx);
                let v = c.wrapping_sub(0x30);
                write_byte(r4 + 7, v as u8);
                r3 = v;
                let b5 = read_frame_byte(fp, 21);
                pc = if b5 == 0 { B_9956 } else { B_99B0 };
            }
            B_99B0 => {
                let idx = read_frame_byte(fp, 20);
                let tail = read_frame_byte(fp, 22);
                let b1 = read_frame_byte(fp, 23);
                let c = read_byte(r9 + idx);
                let v = c.wrapping_sub(0x30);
                write_byte(r4 + 8, v as u8);
                r3 = v;
                let arg = tail.wrapping_add(r6).wrapping_add(r5);
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_0828bd74(arg, b1, r2, r3) };
                write_word(r4 + 12, w);
                r0 = w;
                let b6 = read_frame_byte(fp, 25);
                pc = if b6 == 0 { B_9750 } else { B_99D8 };
            }
            B_99D8 => {
                let v = read_frame_byte(fp, 22).wrapping_add(r6).wrapping_add(r5);
                let b1 = read_frame_byte(fp, 23);
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_0828bdd8(v, b1, r2, r3) };
                write_byte(r4 + 16, w as u8);
                r0 = w;
                pc = B_9750;
            }
            B_99F0 => {
                let v = read_frame_byte(fp, 12).wrapping_add(r6).wrapping_add(r5);
                let b1 = read_frame_byte(fp, 13);
                // SAFETY: FFI call to the chain-bound callee.
                let w = unsafe { ext_0828bdd8(v, b1, r2, r3) };
                write_byte(r4 + 4, w as u8);
                r0 = w;
                pc = B_9750;
            }
            B_9A04 => {
                let idx = read_frame_byte(fp, 12);
                r6 = r6.wrapping_add(idx);
                let c = read_byte(r5 + r6);
                r3 = idx;
                pc = if c != 0x28 { B_9A42 } else { B_9A10 };
            }
            B_9A10 => {
                let nidx = r3.wrapping_add(1);
                write_frame_byte(fp, 12, nidx as u8);
                write_byte(r4, 0x12);
                r2 = 0;
                r1 = 1;
                pc = B_9A1E;
            }
            B_9A1E => {
                let idx = r2 & 0xFF;
                let fc = idx >= r8;
                pc = if fc { B_9750 } else { B_9A26 };
            }
            B_9A26 => {
                let bit = read_byte(r7 + (r2 << 1));
                let cur = read_byte(r4 + 4);
                let v = read_byte(r9 + bit);
                let d = (v.wrapping_sub(0x30) & 0xFF).wrapping_sub(1);
                r3 = (r1 << (d & 0xFF)) | cur;
                write_byte(r4 + 4, r3 as u8);
                r2 = r2.wrapping_add(1);
                pc = B_9A1E;
            }
            B_9A42 => {
                write_byte(r4, 0x13);
                let c = read_byte(r5 + r6);
                let v = c.wrapping_sub(0x30);
                write_byte(r4 + 4, v as u8);
                let idx = read_frame_byte(fp, 14);
                let c2 = read_byte(r9 + idx);
                let v2 = c2.wrapping_sub(0x30);
                r3 = if v2 != 0 { 1 } else { v2 };
                write_byte(r4 + 5, r3 as u8);
                pc = B_9750;
            }
            B_9A5E => {
                r3 = 0;
                pc = B_9640;
            }
            _ => unreachable!(),
        }
    }
}
