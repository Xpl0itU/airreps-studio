//! S865 stock function at 0x082006a4 — Rust port (Task IR3)
//! of the Task IJ readability rewrite in
//! `src/app/0820/app_fn_082006a4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped access
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_081febf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fec5c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fecdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff084(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff3a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff6d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff8a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082011d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821e998(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f4a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f954(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221b84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08252344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08277440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082777dc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082778e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082840a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Record offsets (bytes): the state byte at +18, the
/// words at +8/+12/+24/+32/+48, the byte at +36, the
/// word at +44 and the sub-record at +0x0C/+0x13.
const REC_OFF_STATE: u32 = 18;
const REC_OFF_WORD_8: u32 = 8;
const REC_OFF_WORD_12: u32 = 12;
const REC_OFF_WORD_24: u32 = 24;
const REC_OFF_WORD_32: u32 = 32;
const REC_OFF_BYTE_36: u32 = 36;
const REC_OFF_WORD_44: u32 = 44;
const REC_OFF_WORD_48: u32 = 48;
const REC_OFF_SUB_C: u32 = 0x0C;
const REC_OFF_SUB_13: u32 = 0x13;
/// Peer offsets (bytes): the halfword at +4 and the
/// word at +8, the head word at +0.
const PEER_OFF_HALF_4: u32 = 4;
const PEER_OFF_WORD_8: u32 = 8;
const PEER_OFF_WORD_0: u32 = 0;
/// Frame offsets (bytes) in the 56-byte block.
const FRAME_OFF_WORD_0: u32 = 0;
const FRAME_OFF_CELL_12: u32 = 12;
const FRAME_OFF_CELL_20: u32 = 20;
const FRAME_OFF_HALF_24: u32 = 24;
const FRAME_OFF_CELL_24: u32 = 24;
const FRAME_OFF_WORD_28: u32 = 28;
const FRAME_OFF_WORD_32: u32 = 32;
const FRAME_OFF_BYTE_42: u32 = 42;
const FRAME_OFF_BYTE_43: u32 = 43;
const FRAME_OFF_WORD_44: u32 = 44;
const FRAME_OFF_WORD_48: u32 = 48;
/// Fixed global cells.
const CELL_FLAG: u32 = 0x14231F44;
const CELL_PTR: u32 = 0x14231F50;

/// Volatile byte read at a raw address (the records
/// and the global cells are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte read at a raw address, unextended
/// (the C keeps this one as a raw byte for its OR).
#[inline(always)]
fn read_byte(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word write at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Zero the frame's 56 bytes, as in the C (the frame
/// is the chain's frame model; one scoped block).
#[inline(always)]
fn zero_frame(bp: *mut u8) {
    unsafe {
        let mut zp = bp;
        while zp < bp.add(56) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
}

/// Plain (non-volatile) byte write into the frame at
/// a byte offset, matching the C's plain frame stores.
#[inline(always)]
fn frame_write_plain_u8(bp: *mut u8, off: u32, value: u8) {
    unsafe { core::ptr::write(bp.add(off as usize), value) }
}

/// Plain (non-volatile) halfword write into the frame
/// at a byte offset.
#[inline(always)]
fn frame_write_plain_u16(bp: *mut u8, off: u32, value: u16) {
    unsafe { core::ptr::write(bp.add(off as usize) as *mut u16, value) }
}

/// Plain (non-volatile) word write into the frame at
/// a byte offset.
#[inline(always)]
fn frame_write_plain_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write(bp.add(off as usize) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_082006a4(record: u32, peer: u32, _unused2: u32, fwd3: u32) -> u32 {
    // The C's 56-byte stack block, 4-aligned here by
    // construction ([u32; 14]); only the helpers above
    // touch it, exactly as the C does. Several calls
    // receive whatever the preceding blocks left in the
    // argument registers; those values are tracked
    // explicitly (x3j at the central join, x3t in the
    // tail), as the C rewrite tracks them.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 14]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let fbufaddr = bp as u32;
    // FFI calls: each is its own scoped block.
    unsafe { ext_082665c0(fbufaddr.wrapping_add(FRAME_OFF_CELL_24), 0, 0x14, fwd3) };
    let b18 = read_u8(record.wrapping_add(REC_OFF_STATE));
    frame_write_plain_u8(bp, FRAME_OFF_BYTE_42, b18 as u8);
    let w32 = read_u32(record.wrapping_add(REC_OFF_WORD_32));
    frame_write_plain_u32(bp, FRAME_OFF_WORD_44, w32);
    frame_write_plain_u32(bp, FRAME_OFF_WORD_48, w32);
    // FFI call in its own scoped block.
    unsafe { ext_081fec5c(0, record, 0x14, w32) };
    let b18v = read_u8(record.wrapping_add(REC_OFF_STATE));
    if b18v & 0xFD == 0 {
        write_u32(record.wrapping_add(REC_OFF_WORD_44), b18v & 0xFD);
        let b36 = read_byte(record.wrapping_add(REC_OFF_BYTE_36));
        write_u8(record.wrapping_add(REC_OFF_BYTE_36), b36 | 2);
    }
    let h = read_u16(peer.wrapping_add(PEER_OFF_HALF_4));
    let w8 = read_u32(peer.wrapping_add(PEER_OFF_WORD_8));
    let mut x3j: u32;
    let mut last: u32;
    if h > 0x8000 {
        // FFI calls: each is its own scoped block.
        unsafe { ext_0821f4a4(w8, 1, 0x14, h) };
        write_u8(record.wrapping_add(REC_OFF_STATE), 5);
        unsafe { ext_08309260(0x08338C50, 0x06060A1F, 0, 5) };
        last = unsafe { ext_081ff8a0(0, 0x06060A1F, 0, 5) };
        x3j = 5;
    } else {
        // FFI call in its own scoped block.
        let v = unsafe { ext_081fecdc(w8, record, 0x14, h) };
        if v == 0 {
            write_u8(record.wrapping_add(REC_OFF_STATE), 4);
            last = unsafe { ext_081ff084(0xFF, 0xFF, 0x14, 4) };
            x3j = 4;
        } else {
            write_u8(record.wrapping_add(REC_OFF_STATE), 5);
            // FFI call in its own scoped block.
            let v2 = unsafe { ext_08221b84(v, record, 0x14, 5) };
            if v2 == 0x40 {
                last = unsafe { ext_081ff084(0xFF, 0xFF, 0x14, 5) };
                x3j = 5;
            } else {
                // FFI calls: each is its own scoped block.
                let saved6 = unsafe { ext_0821e998(v2, record, 0x14, 5) };
                unsafe { ext_081ff8a0(0, record, 0x14, 5) };
                unsafe { ext_08309260(0x08338C50, 0x06060A7F, 0, 5) };
                write_u8(CELL_FLAG, 0);
                let w8b = read_u32(peer.wrapping_add(PEER_OFF_WORD_8));
                // FFI call in its own scoped block.
                let v4 = unsafe { ext_0820c214(saved6, w8b, 6, CELL_FLAG) };
                if v4 == 0 {
                    last = v4;
                } else {
                    // FFI call in its own scoped block.
                    let v5 = unsafe { ext_081ff3a4(saved6, w8b, 6, CELL_FLAG) };
                    if v5 <= 3 {
                        last = v5;
                    } else {
                        last = unsafe { ext_081ff6d4(0, w8b, 6, CELL_FLAG) };
                    }
                }
                x3j = CELL_FLAG;
            }
        }
    }
    // Central join (the render's L08200706). FFI call
    // in its own scoped block.
    last = unsafe {
        ext_0820c1e6(
            fbufaddr.wrapping_add(FRAME_OFF_CELL_24),
            read_u32(peer.wrapping_add(PEER_OFF_WORD_8)),
            6,
            x3j,
        )
    };
    let mut x2t: u32 = 6;
    let mut x3t: u32 = x3j;
    let b18c = read_u8(record.wrapping_add(REC_OFF_STATE));
    frame_write_plain_u8(bp, FRAME_OFF_BYTE_43, b18c as u8);
    let w48 = read_u32(record.wrapping_add(REC_OFF_WORD_48));
    let mut w24 = w48;
    let mut joined = false;
    if w48 != 0 {
        w24 = read_u32(record.wrapping_add(REC_OFF_WORD_24));
        joined = w24 != 0;
    }
    let _ = w24;
    if !joined {
        // FFI calls: each is its own scoped block.
        unsafe { ext_08252344(0xF8210002, fbufaddr.wrapping_add(FRAME_OFF_CELL_24), 0x14, 0) };
        last = unsafe { ext_081ff7fc(0xF8210002, fbufaddr.wrapping_add(FRAME_OFF_CELL_24), 0x14, 0) };
        x2t = 0x14;
        x3t = 0;
    }
    if b18v > 3 {
        return last;
    }
    let w0 = read_u32(peer.wrapping_add(PEER_OFF_WORD_0));
    write_u32(record.wrapping_add(REC_OFF_WORD_8), w0);
    // FFI call in its own scoped block.
    let v = unsafe { ext_08277440(w0, record.wrapping_add(REC_OFF_SUB_13), x2t, x3t) };
    if v == 0x10000004 {
        return v;
    }
    let p6 = record.wrapping_add(REC_OFF_SUB_C);
    // FFI calls: each is its own scoped block.
    unsafe {
        ext_0820c1e6(
            p6,
            read_u32(peer.wrapping_add(PEER_OFF_WORD_8)),
            6,
            x3t,
        )
    };
    unsafe { ext_081febf4(1, record, 2, x3t) };
    let g1 = read_u32(CELL_PTR);
    let bb = read_u8(g1.wrapping_add(2));
    write_u8(g1.wrapping_add(2), bb.wrapping_add(1) as u8);
    let g2 = read_u32(CELL_PTR);
    let b2v = read_u8(g2.wrapping_add(2));
    let b0v = read_u8(g2);
    frame_write_plain_u32(bp, FRAME_OFF_WORD_0, b0v);
    // FFI calls: each is its own scoped block.
    unsafe { ext_08309260(0x08338C50, 0x06060ACB, 2, b2v) };
    let vd = unsafe { ext_081fecdc(p6, 0x06060ACB, 2, b2v) };
    if vd != 0 {
        let b36 = read_byte(record.wrapping_add(REC_OFF_BYTE_36));
        write_u8(record.wrapping_add(REC_OFF_BYTE_36), b36 | 2);
    } else {
        // FFI calls: each is its own scoped block.
        unsafe { ext_082777dc(0x400, 0x12, 2, b2v) };
        unsafe {
            ext_082778e0(
                read_u32(record.wrapping_add(REC_OFF_WORD_8)),
                0x1F40,
                2,
                b2v,
            )
        };
        let w12 = read_u32(record.wrapping_add(REC_OFF_WORD_12));
        // FFI calls: each is its own scoped block.
        unsafe { ext_08309260(0x08338C50, 0x06060B13, 1, w12) };
        let v9 = unsafe { ext_0821f954(p6, fbufaddr.wrapping_add(FRAME_OFF_CELL_12), 1, w12) };
        if v9 != 0 {
            frame_write_plain_u16(bp, FRAME_OFF_HALF_24, 7);
            frame_write_plain_u32(bp, FRAME_OFF_CELL_20, p6);
            frame_write_plain_u32(bp, FRAME_OFF_WORD_28, 0x0830FB12);
            frame_write_plain_u32(bp, FRAME_OFF_WORD_32, p6);
            // FFI call in its own scoped block.
            unsafe {
                ext_082840a4(
                    fbufaddr.wrapping_add(FRAME_OFF_CELL_20),
                    fbufaddr.wrapping_add(FRAME_OFF_CELL_12),
                    1,
                    0x0830FB12,
                )
            };
        }
    }
    // FFI call in its own scoped block.
    unsafe { ext_082011d4(0x88040001, 10, 0x08200391, 0) }
}
