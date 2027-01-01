//! S865 stock function at 0x083639ac — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0836/app_fn_083639ac.c`. Written to the
//! Task IX idiom standard v2: the field and register
//! accesses go through the shared JD volatile
//! helpers, the dispatch record is built in a local
//! frame through the shared frame helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. The render tracks the argument registers
//! across the calls; the port keeps that tracking.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a null link runs the assert callee 0x08366848;
//! the byte at the link's +28 sub-object is mirrored
//! to 0x04025B98 and 0x14208ADC and state byte
//! 0x142423F5 is set; callee 0x0835e884 runs on the
//! sub-object's +12 word + 0x48 and callee 0x0834aa88
//! rewrites the link's +16 word; register fields in
//! the baseband block 0xB0010000 are merged from the
//! link's +4 sub-object (+1388 from its +16 halfword,
//! +1372 from its +28 byte); helpers 0x0836366c,
//! 0x083637c4 and 0x0836382c run in sequence; the
//! second channel repeats the pattern (+1412 from
//! +18, +1392 from +28, helpers 0x08363690,
//! 0x083637f8, 0x083638dc); the link byte at +57 and
//! a zero byte go to 0x04025B98 + 0x100F / + 0x1093;
//! register 2312 loses bits 0x8 and 0x1; finally a
//! 12-word dispatch record is gathered from the
//! baseband registers and the link fields and the
//! dispatcher 0x08366168 runs with the first
//! callee's result as its fourth argument, its
//! result returned), but the registers' meanings are
//! not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_frame_word, read_halfword_wide, read_word, write_byte_wide, write_frame_word,
    write_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0834aa88(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e884(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0836366c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08363690(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083637c4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083637f8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0836382c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083638dc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366168(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366848(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BASEBAND: u32 = 0xB0010000;
const MMIO_BASE: u32 = 0x04025B98;

#[no_mangle]
pub extern "C" fn fn_083639ac(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    if a0 == 0 {
        unsafe { ext_08366848(0x0832E881, 0x08331676, 0x1E1, a3) };
    }
    let sub = read_word(a0 + 28);
    let sub_byte = read_byte(sub);
    let sub_word12 = read_word(sub + 12);
    write_byte_wide(MMIO_BASE, sub_byte);
    write_byte_wide(0x14208ADC, sub_byte);
    write_byte_wide(0x142423F5, 1);
    let first = unsafe { ext_0835e884(sub_word12 + 0x48, 0x14208ADC, 0x142423F5, sub) };
    let b22 = read_byte(a0 + 22);
    let updated = unsafe { ext_0834aa88(read_word(a0 + 16), b22, first, sub) };
    write_word(a0 + 16, updated);
    // Channel 1 register merges and helper sequence.
    let peer = read_word(a0 + 4);
    let hw16 = read_halfword_wide(peer + 16);
    let merged_1388 = (read_word(BASEBAND + 1388) & !0x3FF) | (hw16 & 0x3FF);
    write_word(BASEBAND + 1388, merged_1388);
    let peer = read_word(a0 + 4);
    let b28 = read_byte(peer + 28);
    let merged_1372 = (read_word(BASEBAND + 1372) & !0x300) | ((b28 << 8) & 0x300);
    write_word(BASEBAND + 1372, merged_1372);
    unsafe { ext_0836366c(read_word(a0 + 28), b28, merged_1372, sub) };
    let seq = unsafe { ext_083637c4(a0, b28, merged_1372, sub) };
    unsafe { ext_0836382c(seq, b28, merged_1372, sub) };
    // Channel 2 register merges and helper sequence.
    let peer = read_word(a0 + 4);
    let hw18 = read_halfword_wide(peer + 18);
    let merged_1412 = (read_word(BASEBAND + 1412) & !0x3FF) | (hw18 & 0x3FF);
    write_word(BASEBAND + 1412, merged_1412);
    let peer = read_word(a0 + 4);
    let b28b = read_byte(peer + 28);
    let merged_1392 = (read_word(BASEBAND + 1392) & !0x300) | ((b28b << 8) & 0x300);
    write_word(BASEBAND + 1392, merged_1392);
    unsafe { ext_08363690(read_word(a0 + 28), b28b, merged_1392, sub) };
    let seq2 = unsafe { ext_083637f8(a0, b28b, merged_1392, sub) };
    unsafe { ext_083638dc(seq2, b28b, merged_1392, sub) };
    write_byte_wide(MMIO_BASE + 0x100F, read_byte(a0 + 57));
    write_byte_wide(MMIO_BASE + 0x1093, 0);
    write_word(BASEBAND + 2312, read_word(BASEBAND + 2312) & !0x08);
    write_word(BASEBAND + 2312, read_word(BASEBAND + 2312) & !0x01);
    // The 12-word dispatch record, gathered after the
    // helper calls have programmed the registers.
    let mut frame = core::mem::MaybeUninit::<[u8; 56]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    write_frame_word(bp, 36, read_halfword_wide(BASEBAND + 1324));
    write_frame_word(bp, 40, read_word(BASEBAND + 1328) & 0x001FFFFF);
    write_frame_word(bp, 20, read_halfword_wide(BASEBAND + 1356));
    write_frame_word(bp, 24, read_word(BASEBAND + 1360) & 0x001FFFFF);
    write_frame_word(bp, 28, read_word(BASEBAND + 1304));
    write_frame_word(bp, 32, read_word(BASEBAND + 1320));
    write_frame_word(bp, 12, read_word(BASEBAND + 1336));
    write_frame_word(bp, 16, read_word(BASEBAND + 1352));
    write_frame_word(bp, 8, read_word(a0 + 16));
    write_frame_word(bp, 4, read_byte(MMIO_BASE + 0x100E));
    write_frame_word(bp, 0, read_byte(read_word(a0 + 28)));
    // OZ P1-L4 fix (ASM-AUDIT-P1K3 §4): bind the final
    // call's result and take a volatile post-call frame
    // reload (P1-H form), so the frame stays live across
    // the call and it cannot become a sibling call;
    // stock's final exit is bl 0x08366168 + epilogue.
    let res = unsafe { ext_08366168(1, 0x060D287A, 12, first) };
    let _ = read_frame_word(bp, 0);
    res
}
