//! S865 stock function at 0x08257b20 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08257b20.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_0820c97c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e03c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e158(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08257594(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08257794(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame offsets (bytes): the record base at +952 and
/// the fields written around it at +956..+996.
const FRAME_OFF_RECORD: u32 = 952;
const FRAME_OFF_WORD_956: u32 = 956;
const FRAME_OFF_WORD_960: u32 = 960;
const FRAME_OFF_UNALIGNED_961: u32 = 961;
const FRAME_OFF_HALF_965: u32 = 965;
const FRAME_OFF_UNALIGNED_969: u32 = 969;
const FRAME_OFF_BYTE_973: u32 = 973;
const FRAME_OFF_BYTE_980: u32 = 980;
const FRAME_OFF_WORD_984: u32 = 984;
const FRAME_OFF_WORD_988: u32 = 988;
const FRAME_OFF_WORD_996: u32 = 996;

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

/// Volatile byte write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: u32, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize), value) }
}

/// Volatile halfword read from the frame at a byte
/// offset.
#[inline(always)]
fn frame_read_u16(bp: *mut u8, off: u32) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off as usize) as *const u16) as u32 }
}

/// Unaligned word read from the frame at a byte offset
/// (the C reads the word at +961 unaligned).
#[inline(always)]
fn frame_read_unaligned_u32(bp: *mut u8, off: u32) -> u32 {
    unsafe { core::ptr::read_unaligned(bp.add(off as usize) as *const u32) }
}

/// Unaligned word write into the frame at a byte
/// offset (the C stores the word at +969 unaligned).
#[inline(always)]
fn frame_write_unaligned_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_unaligned(bp.add(off as usize) as *mut u32, value) }
}

/// Volatile word write at a raw address (the caller's
/// out word is raw memory).
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_08257b20(input: u32, byte_arg: u32, out_ptr: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame; a record is built inside
    // it at frame + 952 and its addresses reach five
    // callees. Two frame accesses are unaligned in the
    // C (the word read at frame + 961 and the word store
    // at frame + 969, plus the halfword at frame + 965);
    // they use the unaligned helpers — the frame is
    // private to this call except through the record
    // addresses passed out.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let frame_addr = bp as u32;
    let rec = frame_addr.wrapping_add(FRAME_OFF_RECORD);
    frame_write_u32(bp, FRAME_OFF_WORD_960, 0);
    // FFI call in its own scoped block.
    let t0 = unsafe { ext_082665c0(rec.wrapping_add(0x0C), 0, 0x0D, ctx) };
    frame_write_u8(bp, FRAME_OFF_BYTE_980, 0x50);
    frame_write_u32(bp, FRAME_OFF_WORD_984, 0xC8);
    frame_write_u32(bp, FRAME_OFF_WORD_988, 0x11);
    frame_write_u8(bp, FRAME_OFF_WORD_960, 1);
    // FFI calls: each is its own scoped block.
    unsafe { ext_08257794(t0, 0, 0xC8, 0x11) };
    unsafe { ext_0820e03c(rec.wrapping_add(0x09), 0, 0x00030D40, 0x11) };
    frame_write_u32(bp, FRAME_OFF_WORD_996, rec.wrapping_add(0x08));
    frame_write_u32(bp, FRAME_OFF_WORD_956, frame_read_u16(bp, FRAME_OFF_HALF_965));
    frame_write_u32(bp, FRAME_OFF_RECORD, frame_read_unaligned_u32(bp, FRAME_OFF_UNALIGNED_961));
    frame_write_unaligned_u32(bp, FRAME_OFF_UNALIGNED_969, input);
    frame_write_u8(bp, FRAME_OFF_BYTE_973, byte_arg as u8);
    // FFI calls: each is its own scoped block.
    unsafe { ext_08309260(0x08338F98, 0x060B3E30, 0x03, input) };
    let u = unsafe { ext_0820c97c(rec.wrapping_add(0x1C), 0x060B3E30, 0x03, input) };
    if u == 0 {
        let w2 = unsafe { ext_0820e158(rec.wrapping_add(0x09), out_ptr, 0x03, input) };
        if w2 == 0 {
            // FFI call in its own scoped block.
            unsafe { ext_08309260(0x08338F98, 0x060B3ED2, 0x01, out_ptr) };
            return 0;
        }
        write_u32(out_ptr, u);
        return u;
    }
    // FFI call in its own scoped block.
    let t1 = unsafe { ext_0830a300(0x08338F98, 0x060B3E80, 0x01, u) };
    write_u32(out_ptr, 0);
    if u == 0x03FFFFFA {
        // FFI call in its own scoped block.
        unsafe { ext_08257594(t1, 0x060B3E80, 0x01, 0x03FFFFFA) };
        return 9;
    }
    1
}
