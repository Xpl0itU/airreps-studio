//! S865 stock function at 0x083610fc — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_083610fc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (fills the frame record at +968 from the descriptor at
//! a2 and the object at a1 — including a rate division
//! 0x1E0/w, a scaled quotient q from the callee result
//! over h64*0x4E2, and masked address arithmetic — passes
//! it through four callees, then scatters fields into the
//! output at a3, whose odd offsets (+27 word, +26 flag
//! byte) are transcribed verbatim), but what the
//! descriptor or the computed values represent is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e764(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ea44(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08361060(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08361094(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Object offsets (bytes): the rate word at +128 and
/// the inner pointer at +16; the inner halfword at +10.
const OBJ_OFF_RATE: u32 = 128;
const OBJ_OFF_INNER: u32 = 16;
const INNER_OFF_HALF_10: u32 = 10;
/// Descriptor offsets (bytes): the callee pointer at
/// +0x44, the halfword at +64, the word at +68, the
/// halfword at +72, the field pointer at +16 and the
/// halfword at +88.
const DESC_OFF_PTR_44: u32 = 0x44;
const DESC_OFF_HALF_64: u32 = 64;
const DESC_OFF_WORD_68: u32 = 68;
const DESC_OFF_HALF_72: u32 = 72;
const DESC_OFF_FIELD_PTR: u32 = 16;
const DESC_OFF_HALF_88: u32 = 88;
/// Field-pointer target offsets (bytes): the word at
/// +24, the halfword at +20, and the head word/bytes
/// at +0/+4/+5/+6 and +0x0C.
const FIELD_OFF_WORD_24: u32 = 24;
const FIELD_OFF_HALF_20: u32 = 20;
const FIELD_OFF_WORD_0: u32 = 0;
const FIELD_OFF_BYTE_4: u32 = 4;
const FIELD_OFF_BYTE_5: u32 = 5;
const FIELD_OFF_BYTE_6: u32 = 6;
const FIELD_OFF_PTR_0C: u32 = 0x0C;
/// Frame record offsets (bytes): the record base at
/// +968 and the fields at +984/+988/+992/+996.
const FRAME_OFF_RECORD: u32 = 968;
const FRAME_OFF_WORD_984: u32 = 984;
const FRAME_OFF_HALF_988: u32 = 988;
const FRAME_OFF_WORD_992: u32 = 992;
const FRAME_OFF_HALF_996: u32 = 996;
/// Output offsets (bytes).
const OUT_OFF_HALF_16: u32 = 16;
const OUT_OFF_HALF_20: u32 = 20;
const OUT_OFF_FLAG_26: u32 = 26;
const OUT_OFF_WORD_27: u32 = 27;
const OUT_OFF_BYTE_31: u32 = 31;
const OUT_OFF_BYTE_32: u32 = 32;
const OUT_OFF_BYTE_33: u32 = 33;
const OUT_OFF_HALF_34: u32 = 34;
const OUT_OFF_PTR_12: u32 = 0x12;
const OUT_OFF_PTR_16: u32 = 0x16;
/// Flag source offset in the first argument.
const FLAGS_OFF_BYTE_660: u32 = 660;

/// Volatile byte read at a raw address (the caller
/// objects and the output are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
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

/// Volatile halfword write into the frame at a byte
/// offset.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: u32, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_083610fc(flags_src: u32, object: u32, descriptor: u32, out: u32) -> u32 {
    // The C's 2048-byte frame; only the helpers above
    // touch it, exactly as the C does. Only the first
    // 1024 bytes of the frame are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let dst = out;
    let fbase = bp as u32;
    let rec = fbase.wrapping_add(FRAME_OFF_RECORD);
    let w = read_u32(object.wrapping_add(OBJ_OFF_RATE));
    let n = if w >= 0x1E0 {
        1
    } else if w != 0 {
        0x1E0 / w
    } else {
        0
    };
    let inner = read_u32(object.wrapping_add(OBJ_OFF_INNER));
    let sum = read_u16(inner.wrapping_add(INNER_OFF_HALF_10)).wrapping_add(n);
    write_u16(dst.wrapping_add(OUT_OFF_HALF_16), sum as u16);
    // FFI call in its own scoped block.
    unsafe { ext_08361060(object, n, rec, sum) };
    let e = unsafe { ext_0835e764(descriptor.wrapping_add(DESC_OFF_PTR_44), rec, rec, sum) };
    let h64 = read_u16(descriptor.wrapping_add(DESC_OFF_HALF_64));
    let prod = h64.wrapping_mul(0x4E2);
    let mut q = (if prod != 0 { e / prod } else { 0 }).wrapping_add(1);
    q &= 0xFFFF;
    frame_write_u32(
        bp,
        FRAME_OFF_WORD_984,
        (read_u32(descriptor.wrapping_add(DESC_OFF_WORD_68))
            .wrapping_add(h64.wrapping_mul(q) << 2))
            & !0xF0000000,
    );
    frame_write_u16(
        bp,
        FRAME_OFF_HALF_988,
        read_u16(descriptor.wrapping_add(DESC_OFF_HALF_72)) as u16,
    );
    let p = read_u32(descriptor.wrapping_add(DESC_OFF_FIELD_PTR));
    frame_write_u32(bp, FRAME_OFF_WORD_992, read_u32(p.wrapping_add(FIELD_OFF_WORD_24)));
    let h20 = read_u16(p.wrapping_add(FIELD_OFF_HALF_20));
    frame_write_u16(bp, FRAME_OFF_HALF_996, h20 as u16);
    // FFI calls: each is its own scoped block.
    unsafe { ext_0835ea44(rec.wrapping_add(0x10), rec.wrapping_add(0x18), rec.wrapping_add(0x08), h20) };
    let e2 = unsafe { ext_0835e764(rec, rec.wrapping_add(0x08), rec.wrapping_add(0x08), h20) };
    unsafe { ext_08361094(e2, dst.wrapping_add(OUT_OFF_PTR_12), rec.wrapping_add(0x08), h20) };
    write_u16(
        dst.wrapping_add(OUT_OFF_HALF_20),
        read_u16(descriptor.wrapping_add(DESC_OFF_HALF_64)) as u16,
    );
    // The C re-reads the descriptor + 16 pointer for
    // each of the remaining field loads; the fresh reads
    // are kept in its order.
    let p_a = read_u32(descriptor.wrapping_add(DESC_OFF_FIELD_PTR));
    write_u32(dst.wrapping_add(OUT_OFF_WORD_27), read_u32(p_a.wrapping_add(FIELD_OFF_WORD_0)));
    let p_b = read_u32(descriptor.wrapping_add(DESC_OFF_FIELD_PTR));
    write_u8(
        dst.wrapping_add(OUT_OFF_BYTE_31),
        read_u8(p_b.wrapping_add(FIELD_OFF_BYTE_4)) as u8,
    );
    let p_c = read_u32(descriptor.wrapping_add(DESC_OFF_FIELD_PTR));
    write_u8(
        dst.wrapping_add(OUT_OFF_BYTE_32),
        read_u8(p_c.wrapping_add(FIELD_OFF_BYTE_5)) as u8,
    );
    let p_d = read_u32(descriptor.wrapping_add(DESC_OFF_FIELD_PTR));
    let b6 = read_u8(p_d.wrapping_add(FIELD_OFF_BYTE_6));
    write_u8(dst.wrapping_add(OUT_OFF_BYTE_33), b6 as u8);
    let p_e = read_u32(descriptor.wrapping_add(DESC_OFF_FIELD_PTR));
    // FFI call in its own scoped block.
    let res = unsafe { ext_08342ba0(dst.wrapping_add(OUT_OFF_PTR_16), p_e.wrapping_add(FIELD_OFF_PTR_0C), 5, b6) };
    let bits = read_u8(flags_src.wrapping_add(FLAGS_OFF_BYTE_660)) >> 5;
    let old = read_u8(dst.wrapping_add(OUT_OFF_FLAG_26));
    write_u8(
        dst.wrapping_add(OUT_OFF_FLAG_26),
        ((old & !0xE0) | ((bits << 5) & 0xE0)) as u8,
    );
    write_u16(
        dst.wrapping_add(OUT_OFF_HALF_34),
        q.wrapping_add(read_u16(descriptor.wrapping_add(DESC_OFF_HALF_88))) as u16,
    );
    res
}
