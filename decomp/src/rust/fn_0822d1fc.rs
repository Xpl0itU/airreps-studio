//! S865 stock function at 0x0822d1fc — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0822/app_fn_0822d1fc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822adc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822adda(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b1f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822d1e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083062e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08306434(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08306458(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083064d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08306788(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Input offsets (bytes): the head word at +0 and the
/// mode byte at +16.
const INPUT_OFF_WORD_0: u32 = 0;
const INPUT_OFF_MODE: u32 = 16;
/// Object offsets (bytes): the halfword at +1024 and
/// the word at +1028.
const OBJ_OFF_HALF_1024: u32 = 1024;
const OBJ_OFF_WORD_1028: u32 = 1028;
/// Frame offsets (bytes): the record base at +944,
/// its cells at +944/+948/+956 and the record fields
/// at +944+0x0C/+944+0x10/+944+0x24.
const FRAME_OFF_RECORD: u32 = 944;
const FRAME_OFF_WORD_944: u32 = 944;
const FRAME_OFF_WORD_948: u32 = 948;
const FRAME_OFF_WORD_956: u32 = 956;
const FRAME_OFF_REC_0C: u32 = 944 + 0x0C;
const FRAME_OFF_REC_10: u32 = 944 + 0x10;
const FRAME_OFF_REC_24: u32 = 944 + 0x24;

/// Volatile byte read at a raw address (the input and
/// the object are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword write at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word write at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Zero the frame's first 1024 bytes, as in the C (the
/// frame is the chain's frame model; one scoped block).
#[inline(always)]
fn zero_frame(bp: *mut u8) {
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
}

/// Volatile word write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_0822d1fc(input: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame
    // + 944 is built and passed to callees on the
    // mode-2 and mode-3 paths, exactly as in the C.
    // The C's goto tail is the shared statement sequence
    // after the dispatch; each path leaves its third
    // argument in tail_r3, tracked explicitly as the C
    // rewrite tracks it.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let frame_addr = bp as u32;
    // FFI calls: each is its own scoped block.
    let obj = unsafe { ext_0822adc0(0x00000408, fwd1, fwd2, fwd3) };
    write_u32(obj.wrapping_add(OBJ_OFF_WORD_1028), 0);
    let f10 = frame_addr.wrapping_add(FRAME_OFF_REC_10);
    let f24 = frame_addr.wrapping_add(FRAME_OFF_REC_24);
    unsafe { ext_082665c0(f10, 0, 0x14, fwd3) };
    unsafe { ext_082665c0(f24, 0, 0x14, fwd3) };
    let mode = read_u8(input.wrapping_add(INPUT_OFF_MODE));
    let tail_r3: u32;
    if mode == 3 {
        // FFI calls: each is its own scoped block.
        let s = unsafe { ext_081cb184(0x08311FD6, 0, 0x14, mode) };
        unsafe { ext_08306458(obj, 0x08311FD6, s.wrapping_add(1), mode) };
        let t = unsafe { ext_081cb184(obj, 0x08311FD6, s.wrapping_add(1), mode) };
        write_u16(obj.wrapping_add(OBJ_OFF_HALF_1024), t as u16);
        write_u32(obj.wrapping_add(OBJ_OFF_WORD_1028), 0x40);
        unsafe { ext_0822b1f4(obj, 0x08311FD6, s.wrapping_add(1), mode) };
        let u = unsafe { ext_083062e0(obj, 0x00000400, 0x08312824, 0x0F) };
        frame_write_u32(bp, FRAME_OFF_WORD_956, u);
        unsafe {
            ext_0822d1e8(
                frame_addr.wrapping_add(FRAME_OFF_REC_0C),
                obj,
                0x08312824,
                0x0F,
            )
        };
        tail_r3 = 0x0F;
    } else if mode == 2 {
        // FFI calls: each is its own scoped block.
        let s = unsafe { ext_081cb184(0x083123EF, 0, 0x14, mode) };
        unsafe { ext_08306458(obj, 0x083123EF, s.wrapping_add(1), mode) };
        let t = unsafe { ext_081cb184(obj, 0x083123EF, s.wrapping_add(1), mode) };
        write_u32(obj.wrapping_add(OBJ_OFF_WORD_1028), 0x40);
        write_u16(obj.wrapping_add(OBJ_OFF_HALF_1024), t as u16);
        unsafe { ext_0822b1f4(obj, 0x083123EF, s.wrapping_add(1), mode) };
        let a0w = read_u32(input.wrapping_add(INPUT_OFF_WORD_0));
        let u = unsafe { ext_083064d4(a0w, 0x0830FEC3, s.wrapping_add(1), mode) };
        let s2 = unsafe { ext_081cb184(0x08312868, 0x0830FEC3, s.wrapping_add(1), mode) };
        let v = unsafe { ext_08306434(u, 0x08312868, s2, mode) };
        if v != 0 {
            // FFI calls: each is its own scoped block.
            let s3 = unsafe { ext_081cb184(0x083127D3, 0x08312868, s2, mode) };
            unsafe { ext_08306458(obj, 0x083127D3, s3.wrapping_add(1), mode) };
            let t3 = unsafe { ext_081cb184(obj, 0x083127D3, s3.wrapping_add(1), mode) };
            write_u16(obj.wrapping_add(OBJ_OFF_HALF_1024), t3 as u16);
            write_u32(obj.wrapping_add(OBJ_OFF_WORD_1028), 0x80);
            unsafe { ext_0822b1f4(obj, 0x083127D3, s3.wrapping_add(1), 0x80) };
            tail_r3 = 0x80;
        } else {
            // FFI calls: each is its own scoped block.
            let p1 = unsafe { ext_083064d4(v, 0x083153CD, s2, mode) };
            let p2 = unsafe { ext_083064d4(v, 0x083153CD, s2, mode) };
            let p3 = unsafe { ext_083064d4(v, 0x083153CD, s2, mode) };
            let q = unsafe { ext_081cb184(p2, 0x083153CD, s2, mode) };
            if q > 0x13 {
                // The C's first goto tail.
                tail_r3 = mode;
            } else {
                let q2 = unsafe { ext_081cb184(p3, 0x083153CD, s2, mode) };
                if q2 > 0x13 {
                    // The C's second goto tail.
                    tail_r3 = mode;
                } else {
                    // FFI calls: each is its own scoped block.
                    let s3 = unsafe { ext_081cb184(p2, 0x083153CD, s2, mode) };
                    unsafe { ext_08306458(f10, p2, s3.wrapping_add(1), mode) };
                    let s4 = unsafe { ext_081cb184(p3, 0x083153CD, s2, mode) };
                    unsafe { ext_08306458(f24, p3, s4.wrapping_add(1), mode) };
                    let w1 = unsafe { ext_08306788(f10, v, 0x10, mode) };
                    let w2 = unsafe { ext_08306788(f24, v, 0x10, mode) };
                    let bb = read_u8(p1) & 0xDF;
                    let mid_r2: u32;
                    if bb == 0x57 {
                        write_u32(w1, w2);
                        // FFI call in its own scoped block.
                        unsafe { ext_08308fc0(1, v, 0x10, bb) };
                        frame_write_u32(bp, FRAME_OFF_WORD_944, w2);
                        let w1w = read_u32(w1);
                        frame_write_u32(bp, FRAME_OFF_WORD_948, w1w);
                        // FFI call in its own scoped block.
                        unsafe { ext_083062e0(obj, 0x00000400, 0x08312876, w1) };
                        mid_r2 = 0x08312876;
                    } else {
                        let w1w = read_u32(w1);
                        frame_write_u32(bp, FRAME_OFF_WORD_944, w1w);
                        // FFI call in its own scoped block.
                        unsafe { ext_083062e0(obj, 0x00000400, 0x083128AC, w1) };
                        mid_r2 = 0x083128AC;
                    }
                    // FFI call in its own scoped block.
                    let tm = unsafe { ext_081cb184(obj, 0x00000400, mid_r2, w1) };
                    write_u16(obj.wrapping_add(OBJ_OFF_HALF_1024), tm as u16);
                    write_u32(obj.wrapping_add(OBJ_OFF_WORD_1028), 0x10);
                    // FFI call in its own scoped block.
                    unsafe { ext_0822b1f4(obj, 0x00000400, mid_r2, 0x10) };
                    tail_r3 = 0x10;
                }
            }
        }
    } else {
        // FFI calls: each is its own scoped block.
        let s = unsafe { ext_081cb184(0x083127D3, 0, 0x14, mode) };
        unsafe { ext_08306458(obj, 0x083127D3, s.wrapping_add(1), mode) };
        let t = unsafe { ext_081cb184(obj, 0x083127D3, s.wrapping_add(1), mode) };
        write_u16(obj.wrapping_add(OBJ_OFF_HALF_1024), t as u16);
        write_u32(obj.wrapping_add(OBJ_OFF_WORD_1028), 0x80);
        unsafe { ext_0822b1f4(obj, 0x083127D3, s.wrapping_add(1), 0x80) };
        tail_r3 = 0x80;
    }
    // tail: FFI calls, each in its own scoped block.
    unsafe { ext_083062e0(obj, 0x00000400, 0x083127E9, tail_r3) };
    let tt = unsafe { ext_081cb184(obj, 0x00000400, 0x083127E9, tail_r3) };
    write_u16(obj.wrapping_add(OBJ_OFF_HALF_1024), tt as u16);
    write_u32(obj.wrapping_add(OBJ_OFF_WORD_1028), 0x10);
    unsafe { ext_0822b1f4(obj, 0x00000400, 0x083127E9, 0x10) };
    unsafe { ext_0822adda(obj, 0x00000400, 0x083127E9, 0x10) };
    0
}
