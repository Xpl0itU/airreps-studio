//! S865 stock function at 0x082cd3b8 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/082c/app_fn_082cd3b8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_081fd28a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cc2c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2ac4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global block base.
const G: u32 = 0x14242DCC;
/// Global block offsets (bytes): the pointer word at
/// +0, the word at +56, the byte at +86, the byte at
/// +88, the handle words at +92/+96/+116, and the byte
/// at +130.
const G_OFF_WORD_56: u32 = 56;
const G_OFF_BYTE_86: u32 = 86;
const G_OFF_BYTE_88: u32 = 88;
const G_OFF_HANDLE_92: u32 = 92;
const G_OFF_HANDLE_96: u32 = 96;
const G_OFF_HANDLE_116: u32 = 116;
const G_OFF_BYTE_130: u32 = 130;
/// Target offset from the global pointer word.
const TARGET_OFF_2E8: u32 = 0x2E8;
const TARGET_OFF_334: u32 = 0x334;
/// Second fixed byte cell.
const CELL2: u32 = 0x142465CC;

/// Volatile byte read at a raw address (the global
/// block and the state byte are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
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

#[no_mangle]
pub extern "C" fn fn_082cd3b8(state_ptr: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The state byte at state_ptr is read, dispatched
    // on, and rewritten (1 or 2) on the paths that
    // advance it, exactly as the C does. FFI calls: each
    // is its own scoped block.
    let st = read_u8(state_ptr);
    unsafe { ext_081fd344(0, 0x0605AAEE, 1, st) };
    let w = read_u32(G);
    let tgt = w.wrapping_add(TARGET_OFF_2E8);
    let st2 = read_u8(state_ptr);
    if st2 == 1 {
        let b130 = read_u8(G.wrapping_add(G_OFF_BYTE_130));
        if b130 != 0 {
            // FFI call in its own scoped block.
            unsafe { ext_081fd344(0, 0x0605C7E9, 0, st) };
            write_u8(G.wrapping_add(G_OFF_BYTE_86), 0);
            write_u8(state_ptr, 2);
            return 2;
        }
        let _ = read_u8(w.wrapping_add(5));
        // FFI call in its own scoped block.
        unsafe { ext_082d31c8(tgt, state_ptr, 0, 0x4E) };
        write_u8(G.wrapping_add(G_OFF_BYTE_88), 0x40);
        write_u8(G.wrapping_add(G_OFF_BYTE_86), 0);
        write_u8(state_ptr, 2);
        return 1;
    }
    if st2 == 2 {
        let mut ret: u32;
        let mut c3 = st;
        let b130 = read_u8(G.wrapping_add(G_OFF_BYTE_130));
        if b130 == 0 {
            ret = 0;
        } else {
            let q = read_u32(G.wrapping_add(G_OFF_WORD_56));
            if q != 0 {
                let nib = read_u8(q.wrapping_add(5)) & 0xF0;
                c3 = nib;
                if nib == 0x60 {
                    // FFI call in its own scoped block.
                    unsafe { ext_081fd28a(0, 0x0605AAEE, 1, nib) };
                }
            }
            let p = read_u32(G);
            if unsafe { ext_082cc2c8(p, 0x0605AAEE, 1, c3) } == 0 {
                ret = 2;
            } else {
                write_u8(G.wrapping_add(G_OFF_BYTE_130), 0);
                ret = 0;
            }
        }
        // MS2 range restatement: the three handle
        // drains at +116/+92/+96 are one loop body —
        // read the handle, forward it if set, clear
        // the cell, and clear c3 (the C clears c3
        // after the first two drains; after the third
        // c3 is never read again, so the loop's
        // uniform clear is unobservable).
        for i in 0..3u32 {
            let off = match i {
                0 => G_OFF_HANDLE_116,
                1 => G_OFF_HANDLE_92,
                _ => G_OFF_HANDLE_96,
            };
            let v = read_u32(G.wrapping_add(off));
            if v != 0 {
                // FFI call in its own scoped block.
                unsafe { ext_08309150(v, 0x0605AAEE, 1, c3) };
                write_u32(G.wrapping_add(off), 0);
                c3 = 0;
            }
        }
        write_u8(CELL2, 0);
        return ret;
    }
    if st2 != 0 {
        // FFI call in its own scoped block.
        unsafe { ext_08267dd4(0x0832E881, 0x083305EC, 0x93E, st) };
        return 1;
    }
    let p = read_u32(G);
    // FFI call in its own scoped block.
    let r = unsafe { ext_082d2ac4(p.wrapping_add(TARGET_OFF_334), 0xFDBA, 1, st) };
    let mut c1: u32 = 0xFDBA;
    let mut c2: u32 = 1;
    if r == 0 {
        // FFI call in its own scoped block.
        unsafe { ext_08267dd4(0x0832E881, 0x083305EC, 0x8F2, st) };
        c1 = 0x083305EC;
        c2 = 0x8F2;
    }
    // FFI call in its own scoped block.
    unsafe { ext_08309150(r, c1, c2, st) };
    let _ = read_u8(w.wrapping_add(5));
    // FFI call in its own scoped block.
    unsafe { ext_082d31c8(tgt, state_ptr, 0, 0x4D) };
    write_u8(state_ptr, 1);
    write_u8(G.wrapping_add(G_OFF_BYTE_86), 1);
    1
}
