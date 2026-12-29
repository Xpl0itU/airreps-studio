//! S865 stock function at 0x08274d3c — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0827/app_fn_08274d3c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IJ4 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed gate byte: base plus byte offset.
const GATE_BASE: u32 = 0x14241518;
const GATE_OFF_348: u32 = 348;
/// Frame record offsets (bytes): the record base at
/// +984, its tag byte at +999, and the field run at
/// +1000..+1006.
const FRAME_OFF_RECORD: u32 = 984;
const FRAME_OFF_TAG: u32 = 999;
const FRAME_OFF_FIELD_1000: u32 = 1000;
const FRAME_OFF_FIELD_1002: u32 = 1002;
const FRAME_OFF_FIELD_1003: u32 = 1003;
const FRAME_OFF_FIELD_1004: u32 = 1004;
const FRAME_OFF_FIELD_1005: u32 = 1005;
const FRAME_OFF_FIELD_1006: u32 = 1006;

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

/// Volatile byte write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: u32, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u8, value) }
}

/// Volatile halfword write into the frame at a byte
/// offset.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: u32, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u16, value) }
}

/// Volatile word write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u32, value) }
}

/// Volatile byte read from the frame at a byte offset.
#[inline(always)]
fn frame_read_u8(bp: *mut u8, off: u32) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off as usize) as *const u8) as u32 }
}

/// Unaligned volatile word write into the frame at a
/// byte offset (the C stores the pointer unaligned).
#[inline(always)]
fn frame_write_unaligned_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_unaligned(bp.add(off as usize) as *mut u32, value) }
}

/// Volatile byte read at a raw address (the fixed gate
/// byte is raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_08274d3c(value: u32, mode: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 984
    // is built in place, exactly as in the C. The shared
    // tail's argument registers are path-dependent and
    // tracked in v1/v3/v4, as the C rewrite tracks them.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let frame_addr = bp as u32;
    frame_write_u8(bp, FRAME_OFF_TAG, value as u8);
    frame_write_u32(bp, FRAME_OFF_RECORD, value);
    // FFI call in its own scoped block.
    let e0 = unsafe { ext_081fc2e4(0x0830F803, 0x06047CB4, 2, mode) };
    if read_u8(GATE_BASE.wrapping_add(GATE_OFF_348)) == 0 {
        return 0x03FFFFF5;
    }
    let b = frame_read_u8(bp, FRAME_OFF_TAG);
    let t = b.wrapping_sub(1) & 0xFF;
    if t > 0xEE && mode == 0 {
        frame_write_u32(bp, FRAME_OFF_RECORD, 0xEF);
        // FFI call in its own scoped block.
        unsafe { ext_081fc310(0x0830F803, 0x06047C4D, 2, 1) };
        return 0x03FFFFF1;
    }
    let v1: u32;
    let v3: u32;
    let v4: u32;
    if mode == 1 {
        frame_write_u16(bp, FRAME_OFF_FIELD_1000, 0x203D);
        frame_write_u8(bp, FRAME_OFF_FIELD_1002, 0);
        frame_write_u8(bp, FRAME_OFF_FIELD_1003, 0);
        frame_write_u8(bp, FRAME_OFF_FIELD_1004, 0);
        frame_write_u8(bp, FRAME_OFF_FIELD_1005, 0);
        frame_write_u8(bp, FRAME_OFF_FIELD_1006, 0);
        v1 = 0;
        v3 = 0x203D;
        v4 = 0;
    } else {
        frame_write_u16(bp, FRAME_OFF_FIELD_1000, 0x203C);
        frame_write_u8(bp, FRAME_OFF_FIELD_1002, 1);
        v3 = frame_addr.wrapping_add(FRAME_OFF_RECORD).wrapping_add(0x0F);
        frame_write_unaligned_u32(bp, FRAME_OFF_FIELD_1003, v3);
        v1 = 0x06047CB4;
        v4 = b | 0x00030000;
    }
    // FFI calls: each is its own scoped block.
    unsafe { ext_082832d0(e0, v1, 2, v3) };
    let m = unsafe {
        ext_0826bfb0(
            frame_addr.wrapping_add(FRAME_OFF_RECORD).wrapping_add(0x10),
            v4,
            0x08273E95,
            v3,
        )
    };
    unsafe { ext_082832ec(m, v4, 0x08273E95, v3) };
    m
}
