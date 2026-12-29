//! S865 stock function at 0x083536a4 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0835/app_fn_083536a4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped access
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_0834a9a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834ae10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834e554(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366878(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The two fixed state blocks and the peripheral base.
const BASE: u32 = 0x04025B98;
const ALT: u32 = 0x0402445C;
const PERIPH: u32 = 0xB0010000;
/// Fixed cells outside the blocks.
const CELL_A: u32 = 0x04297350;
const CELL_B: u32 = 0x14245CB0;
const CELL_C: u32 = 0x14245CF6;
/// Base block offsets (bytes).
const BASE_OFF_BYTE_92: u32 = 92;
const BASE_OFF_BYTE_93: u32 = 93;
const BASE_OFF_SHALF_124: u32 = 124;
const BASE_OFF_BYTE_160: u32 = 160;
const BASE_OFF_BYTE_161: u32 = 161;
const BASE_OFF_HALF_172: u32 = 172;
const BASE_OFF_HALF_174: u32 = 174;
const BASE_OFF_HALF_176: u32 = 176;
const BASE_OFF_HALF_178: u32 = 178;
/// Alt block offsets (bytes).
const ALT_OFF_BYTE_0: u32 = 0;
const ALT_OFF_WORD_20: u32 = 20;
const ALT_OFF_WORD_28: u32 = 28;
const ALT_OFF_BYTE_32: u32 = 32;
const ALT_OFF_BYTE_106: u32 = 106;
/// Peripheral offsets (bytes).
const PERIPH_OFF_WORD_388: u32 = 388;
const PERIPH_OFF_BYTE_412: u32 = 412;
const PERIPH_OFF_WORD_416: u32 = 416;
const PERIPH_OFF_BYTE_420: u32 = 420;
const PERIPH_OFF_WORD_492: u32 = 492;
const PERIPH_OFF_WORD_496: u32 = 496;
const PERIPH_OFF_WORD_504: u32 = 504;
const PERIPH_OFF_BYTE_1285: u32 = 1285;
const PERIPH_OFF_BYTE_1286: u32 = 1286;
const PERIPH_OFF_BYTE_1297: u32 = 1297;
/// Frame staging offsets (bytes): the argument triple
/// at +992..+1000.
const FRAME_OFF_ARG_992: u32 = 992;
const FRAME_OFF_ARG_996: u32 = 996;
const FRAME_OFF_ARG_1000: u32 = 1000;

/// Volatile byte read at a raw address (the state
/// blocks and the peripheral are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile signed halfword read at a raw address.
#[inline(always)]
fn read_i16(addr: u32) -> u32 {
    unsafe { (core::ptr::read_volatile(addr as *const i16) as i32) as u32 }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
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

/// Plain (non-volatile) word write into the frame at a
/// byte offset, matching the C's plain leading stores.
#[inline(always)]
fn frame_write_plain_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write(bp.add(off as usize) as *mut u32, value) }
}

/// Volatile word write into the frame at a byte
/// offset, matching the C's volatile trailing stores.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u32, value) }
}

/// Volatile halfword write into the frame at a byte
/// offset.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: u32, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_083536a4(staged0: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the three leading
    // stores are the C's plain stores and the two
    // trailing ones its volatile stores, exactly as
    // written there.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    frame_write_plain_u32(bp, FRAME_OFF_ARG_992, staged0);
    frame_write_plain_u32(bp, FRAME_OFF_ARG_996, fwd1);
    frame_write_plain_u32(bp, FRAME_OFF_ARG_1000, fwd2);
    let frame_addr = bp as u32;
    let base: u32 = BASE;
    let alt: u32 = ALT;
    // FFI call in its own scoped block.
    let v = unsafe { ext_0834baf4(1, fwd1, fwd2, fwd3) };
    write_u8(base.wrapping_add(BASE_OFF_BYTE_92), 2);
    // FFI call in its own scoped block.
    unsafe { ext_0834a9a4(v, fwd1, fwd2, 2) };
    let b160 = read_u8(base.wrapping_add(BASE_OFF_BYTE_160));
    let b161 = read_u8(base.wrapping_add(BASE_OFF_BYTE_161));
    let sel = if b160 > 1 { b161 } else { 0 };
    write_u8(base.wrapping_add(BASE_OFF_BYTE_161), (b161 ^ 1) as u8);
    write_u32(
        CELL_A.wrapping_add(4),
        sel.wrapping_mul(0x28).wrapping_add(0x28).wrapping_add(0x04297720),
    );
    write_u8(alt.wrapping_add(ALT_OFF_BYTE_106), 1);
    let h174 = read_u16(base.wrapping_add(BASE_OFF_HALF_174));
    let h = if h174 != 0 {
        h174
    } else {
        read_u16(base.wrapping_add(BASE_OFF_HALF_176))
    };
    let h178 = read_u16(base.wrapping_add(BASE_OFF_HALF_178));
    let mut v3 = h;
    if h178 == h {
        let p: u32 = PERIPH;
        v3 = read_u8(p.wrapping_add(PERIPH_OFF_BYTE_1285)) & !0x1F;
        write_u8(p.wrapping_add(PERIPH_OFF_BYTE_1285), v3 as u8);
    }
    // FFI call in its own scoped block.
    let res = unsafe {
        ext_0834e554(
            0x04025C3C,
            read_u8(base.wrapping_add(BASE_OFF_BYTE_93)),
            read_i16(base.wrapping_add(BASE_OFF_SHALF_124)),
            v3,
        )
    };
    if res != 0 {
        let p: u32 = PERIPH;
        let b = read_u8(p.wrapping_add(PERIPH_OFF_BYTE_1286));
        write_u8(
            p.wrapping_add(PERIPH_OFF_BYTE_1286),
            ((b & !0x1F) | (b.wrapping_add(0x10) & 0x1F)) as u8,
        );
    }
    let mut h172 = read_u16(base.wrapping_add(BASE_OFF_HALF_172));
    if h172 <= 1 {
        h172 = 2;
        write_u16(base.wrapping_add(BASE_OFF_HALF_172), h172 as u16);
    }
    h172 = read_u16(base.wrapping_add(BASE_OFF_HALF_172));
    let p: u32 = PERIPH;
    write_u32(p.wrapping_add(PERIPH_OFF_WORD_492), h172 << 1);
    write_u32(p.wrapping_add(PERIPH_OFF_WORD_496), 0);
    write_u8(p.wrapping_add(PERIPH_OFF_BYTE_1297), 0);
    write_u8(p.wrapping_add(PERIPH_OFF_BYTE_412), 1);
    write_u32(p.wrapping_add(PERIPH_OFF_WORD_388), 0x04297354);
    write_u32(p.wrapping_add(PERIPH_OFF_WORD_504), 0);
    // FFI call in its own scoped block.
    let u0 = unsafe { ext_08366878(1, 1, h178, 0x04297354) };
    write_u32(p.wrapping_add(PERIPH_OFF_WORD_416), 0xC3);
    write_u8(p.wrapping_add(PERIPH_OFF_BYTE_420), 1);
    write_u32(alt.wrapping_add(ALT_OFF_WORD_28), 6);
    write_u32(alt.wrapping_add(ALT_OFF_WORD_20), 0x04010DA9);
    // FFI call in its own scoped block.
    let u = unsafe { ext_0835e52c(u0, 1, h178, 0x04010DA9) };
    frame_write_u16(bp, FRAME_OFF_ARG_996, 0);
    write_u32(CELL_B.wrapping_add(4), u);
    let masked = (u & !0xF0000000) & !0x03;
    let b0 = read_u8(alt.wrapping_add(ALT_OFF_BYTE_0));
    frame_write_u32(bp, FRAME_OFF_ARG_992, masked);
    // FFI call in its own scoped block.
    let out = unsafe { ext_0834ae10(0x04024480, frame_addr.wrapping_add(FRAME_OFF_ARG_992), 0x0A, b0) };
    write_u8(alt.wrapping_add(ALT_OFF_BYTE_32), 0);
    let c = read_u16(CELL_C.wrapping_add(22));
    write_u16(CELL_C.wrapping_add(22), c.wrapping_add(1) as u16);
    out
}
