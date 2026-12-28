//! S865 stock function at 0x08255668 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0825/app_fn_08255668.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).

#![no_std]

extern "C" {
    fn ext_0820c974(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309830(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e90(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame offsets (mechanical): the record header words
/// at +960.., the staged argument words at +976/+980,
/// the tag halfword at +988, the destination word at
/// +1004, and the running offset field at +996.
const HDR_WORD_OFF_960: usize = 960;
const HDR_WORD_OFF_964: usize = 964;
const HDR_WORD_OFF_968: usize = 968;
const STAGE_WORD_OFF_976: usize = 976;
const STAGE_WORD_OFF_980: usize = 980;
const TAG_HALF_OFF_988: usize = 988;
const RUNNING_OFF_996: usize = 996;
const DEST_WORD_OFF_1004: usize = 1004;

/// Volatile word read from the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_read_u32(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off) as *const u32) }
}

/// Volatile word store into the frame at `off`.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

/// Volatile halfword store into the frame at `off`.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_08255668(frame_word_980: u32, frame_word_976: u32, data_ptr: u32, dest_arg: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 960 is
    // passed to callees by pointer and its running offset
    // field at frame + 996 is read and rewritten between
    // calls, in the C's order.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    frame_write_u32(bp, STAGE_WORD_OFF_976, frame_word_976);
    frame_write_u32(bp, STAGE_WORD_OFF_980, frame_word_980);
    let dest = unsafe { ext_08309830(dest_arg.wrapping_add(8), frame_word_976, data_ptr, dest_arg) };
    if dest == 0 {
        return 0x03FFFFF2;
    }
    frame_write_u16(bp, TAG_HALF_OFF_988, 0x53);
    // Task JU size restatement: the C's zero stores to
    // frame + 992 / + 996 are dropped — the entry
    // zeroing above already cleared both cells and no
    // intervening call can observe them (the one callee
    // since, ext_08309830, receives no frame pointer).
    frame_write_u32(bp, DEST_WORD_OFF_1004, dest);
    unsafe { ext_08309de0(dest, frame_addr.wrapping_add(STAGE_WORD_OFF_980 as u32), 4, 0) };
    let mut offset = frame_read_u32(bp, RUNNING_OFF_996).wrapping_add(4);
    frame_write_u32(bp, RUNNING_OFF_996, offset);
    unsafe { ext_08309de0(offset.wrapping_add(dest), frame_addr.wrapping_add(STAGE_WORD_OFF_976 as u32), 4, 0) };
    offset = frame_read_u32(bp, RUNNING_OFF_996).wrapping_add(4);
    frame_write_u32(bp, RUNNING_OFF_996, offset);
    let mut call1 = frame_addr.wrapping_add(STAGE_WORD_OFF_976 as u32);
    let mut call2 = 4;
    let mut call3 = 0;
    if data_ptr != 0 && dest_arg != 0 {
        unsafe { ext_08309de0(offset.wrapping_add(dest), data_ptr, dest_arg, 0) };
        call3 = frame_read_u32(bp, RUNNING_OFF_996).wrapping_add(dest_arg);
        frame_write_u32(bp, RUNNING_OFF_996, call3);
        call1 = data_ptr;
        call2 = dest_arg;
    }
    let produced = unsafe { ext_0820c974(frame_addr.wrapping_add(TAG_HALF_OFF_988 as u32), call1, call2, call3) };
    let word_at_976 = frame_read_u32(bp, STAGE_WORD_OFF_976);
    frame_write_u32(bp, HDR_WORD_OFF_960, word_at_976);
    frame_write_u32(bp, HDR_WORD_OFF_964, dest_arg);
    frame_write_u32(bp, HDR_WORD_OFF_968, produced);
    let word_at_980 = frame_read_u32(bp, STAGE_WORD_OFF_980);
    unsafe { ext_08309260(0x08339008, 0x060B0951, 4, word_at_980) };
    unsafe { ext_08309e90(dest, 0x060B0951, 4, word_at_980) };
    produced
}
