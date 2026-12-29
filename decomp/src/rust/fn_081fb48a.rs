//! S865 stock function at 0x081fb48a — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081fb48a.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_081fb1d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb302(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb374(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb3e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb402(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb43a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb462(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb482(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame offsets (bytes): the seed slot at +920 and
/// the two scratch cells at +920+0x08 and +920+0x28.
const FRAME_OFF_SLOT: u32 = 920;
const FRAME_OFF_CELL_A: u32 = 920 + 0x08;
const FRAME_OFF_CELL_B: u32 = 920 + 0x28;

/// Volatile sign-extended byte read at a raw address.
#[inline(always)]
fn read_i8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const i8) as i32 as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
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

/// Store the seed value into the frame slot, as the C
/// does between nearly every call.
#[inline(always)]
fn store_slot(slot_addr: u32, value: u32) {
    write_u32(slot_addr, value);
}

#[no_mangle]
pub extern "C" fn fn_081fb48a(words: u32, fwd1: u32, fwd2: u32, seed_ptr: u32) -> u32 {
    // The C's 2048-byte frame; only the helpers above
    // touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let frame_addr = bp as u32;
    // Sign-extended byte loaded from the seed pointer.
    let s8 = read_i8(seed_ptr);
    let f928 = frame_addr.wrapping_add(FRAME_OFF_CELL_A);
    let f948 = frame_addr.wrapping_add(FRAME_OFF_CELL_B);
    let nxt = seed_ptr.wrapping_add(0x04);
    let slot = frame_addr.wrapping_add(FRAME_OFF_SLOT);
    // FFI calls: each is its own scoped block.
    let v = unsafe { ext_081fb302(fwd2, s8, fwd2, seed_ptr) };
    if v != 0 {
        return v;
    }
    unsafe { ext_081fb482(f928, fwd1, seed_ptr, seed_ptr) };
    unsafe { ext_081fb462(f948, words, f928, seed_ptr) };
    unsafe { ext_081fb482(f928, f928, seed_ptr, seed_ptr) };
    unsafe { ext_081fb462(fwd1, fwd1, fwd2, seed_ptr) };
    unsafe { ext_081fb482(fwd2, fwd2, seed_ptr, seed_ptr) };
    store_slot(slot, s8);
    unsafe { ext_081fb402(words, words, fwd2, nxt) };
    store_slot(slot, s8);
    unsafe { ext_081fb402(fwd2, fwd2, fwd2, nxt) };
    store_slot(slot, s8);
    unsafe { ext_081fb43a(fwd2, words, fwd2, nxt) };
    unsafe { ext_081fb462(words, words, fwd2, seed_ptr) };
    store_slot(slot, s8);
    unsafe { ext_081fb402(fwd2, words, words, nxt) };
    store_slot(slot, s8);
    unsafe { ext_081fb402(words, words, fwd2, nxt) };
    let top = read_u32(words);
    let v3c;
    if ((top << 0x1F) as i32) < 0 {
        // FFI calls: each is its own scoped block.
        unsafe { ext_081fb1d0(words, words, nxt, s8) };
        let t = unsafe { ext_081fb3e8(words, s8, nxt, s8) };
        let idx = s8.wrapping_add(0x40000000).wrapping_sub(0x01);
        let cell = words.wrapping_add(idx << 2);
        let wv = read_u32(cell);
        write_u32(cell, wv | (t << 31));
        v3c = idx;
    } else {
        // FFI call in its own scoped block.
        unsafe { ext_081fb3e8(words, s8, fwd2, top << 0x1F) };
        v3c = top << 0x1F;
    }
    // FFI calls: each is its own scoped block.
    unsafe { ext_081fb482(fwd2, words, seed_ptr, v3c) };
    store_slot(slot, s8);
    unsafe { ext_081fb43a(fwd2, fwd2, f948, nxt) };
    store_slot(slot, s8);
    unsafe { ext_081fb43a(fwd2, fwd2, f948, nxt) };
    store_slot(slot, s8);
    unsafe { ext_081fb43a(f948, f948, fwd2, nxt) };
    unsafe { ext_081fb462(words, words, f948, seed_ptr) };
    store_slot(slot, s8);
    unsafe { ext_081fb43a(f928, words, f928, nxt) };
    unsafe { ext_081fb374(words, fwd2, s8, nxt) };
    unsafe { ext_081fb374(fwd2, fwd1, s8, nxt) };
    unsafe { ext_081fb374(fwd1, f928, s8, nxt) }
}
