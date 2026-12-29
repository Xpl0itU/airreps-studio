//! S865 stock function at 0x0823ed18 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0823/app_fn_0823ed18.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).

#![no_std]

extern "C" {
    fn ext_081d0f8c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e479c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823dd64(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823dff0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823ebe4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823ecc4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Report tag base; the other reports are at
/// +0x13 and +0x37 (MS2 shrink restatement).
const REPORT_TAG: u32 = 0x0609FA16;

/// Fixed cells consulted by the body.
const STATE_CELL: u32 = 0x14239FE8;
const BYTE_CELL: u32 = 0x0428FD28;
const WORD_CELL_BASE: u32 = 0x142077A4;
const FIELD_BASE: u32 = 0x1423A026;
/// Frame offsets (mechanical): the record and its two
/// staged bytes.
const RECORD_OFF_968: usize = 968;
const RECORD_INNER_OFF: u32 = 0x0C;
const STAGED_BYTE_OFF_981: usize = 981;
const STAGED_BYTE_OFF_985: usize = 985;

/// Volatile word read at a raw address (the fixed cells
/// are raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Unaligned volatile halfword read at a raw address:
/// the C's read at FIELD_BASE + 13 is a genuine
/// unaligned access, kept as read_unaligned (v2 §1).
#[inline(always)]
fn read_u16_unaligned(addr: u32) -> u32 {
    unsafe { core::ptr::read_unaligned(addr as *const u16) as u32 }
}

/// Volatile word store into the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

/// Volatile byte store into the frame at `off`.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: usize, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off), value) }
}

#[no_mangle]
pub extern "C" fn fn_0823ed18(gate_arg: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 968
    // is passed to callees.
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
    unsafe { ext_081e479c(REPORT_TAG, fwd1, fwd2, fwd3) };
    let record = frame_addr.wrapping_add(RECORD_OFF_968 as u32).wrapping_add(RECORD_INNER_OFF);
    unsafe { ext_082665c0(record, 0, 0x14, fwd3) };
    let state_word = read_u32(STATE_CELL);
    let mut result5: u32 = 0;
    let arg1: u32;
    let arg2: u32;
    let arg3: u32;
    let mut main_path = false;
    let mut word4: u32 = 0;
    if state_word != 0 {
        frame_write_u32(bp, RECORD_OFF_968, 0);
        let check = unsafe { ext_08309850(state_word, 0x03, 0, 0) };
        if check == 1 {
            main_path = true;
            write_u8(BYTE_CELL, check as u8);
            frame_write_u8(bp, STAGED_BYTE_OFF_985, 0);
            word4 = read_u32(WORD_CELL_BASE.wrapping_add(4));
            frame_write_u8(bp, STAGED_BYTE_OFF_981, word4 as u8);
            unsafe { ext_0823dff0(record, 0x03, 0, word4) };
            let chained = unsafe { ext_0823dd64(read_u32(STATE_CELL), 0, 0, word4) };
            result5 = unsafe { ext_0823ebe4(chained, 0, 0, word4) };
            arg1 = 0;
            arg2 = 0;
            arg3 = word4;
        } else {
            arg1 = 0x03;
            arg2 = 0;
            arg3 = 0;
        }
    } else {
        arg1 = 0;
        arg2 = 0x14;
        arg3 = fwd3;
    }
    if !main_path {
        unsafe { ext_081e479c(REPORT_TAG + 0x13, arg1, arg2, arg3) };
        result5 = !0x02;
    }
    if gate_arg != 0 {
        let produced = unsafe {
            ext_0823ecc4(
                read_u16_unaligned(FIELD_BASE.wrapping_add(13)),
                arg1,
                arg2,
                FIELD_BASE,
            )
        };
        unsafe { ext_081e479c(REPORT_TAG + 0x37, produced, arg2, FIELD_BASE) };
        unsafe { ext_081d0f8c(if produced != 0 { 1 } else { 0 }, produced, arg2, FIELD_BASE) };
    } else {
        unsafe { ext_081d0f8c(0x05, arg1, arg2, arg3) };
    }
    unsafe { ext_08309260(0x08338F0C, 0x0609FA78, 0x01, result5) }
}
