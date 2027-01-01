//! S865 stock function at 0x081dd528 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/081d/app_fn_081dd528.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block, its three tail words are
//! stored and its +996 slot reloaded through the shared
//! JD frame helpers, all other access through the
//! shared JD volatile helpers (the one sign-extended
//! halfword load is read_halfword's result widened
//! through i16, a value operation on the read, not a
//! new access shape), each FFI call in its own unsafe
//! block, control flow in safe code. Every path ends in
//! the same final callee with the path-dependent v1/v2
//! pair tracked exactly as the C rewrite tracks it; the
//! guarded shifts and the (sh << 0x1F) sign tests are
//! transcribed in the rewrite's own form. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! OZ P1-L (2027-01-01): the two early ext_081cd310 return
//! sites gained a post-call volatile frame reload — LLVM
//! had sibling-called their shared epilogue (b.w to the
//! callee, which stock calls with BL), so the runner
//! executed the real callee and r0 diverged on every case
//! taking those paths. See RESULTS-OZ-P1L.
//!
//! Understanding: partial — the mechanics are traced (a
//! per-index flag byte in the table at 0x1420A7CA
//! toggles: clear means this call sets it and the final
//! callee runs directly; set means it is cleared and
//! the long path runs through the entry table at
//! 0x1420A77C), but the tables' meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_frame_word, read_halfword, read_word, write_byte, write_frame_word,
    write_halfword,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cd310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081db750(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081db7dc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dc49c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dcb14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309fb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a390(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TBL: u32 = 0x1420A7CA;
const FLAG_CELL: u32 = 0x1420A7CF;
const REC: u32 = 0x1420A77C;
const PTR_TBL: u32 = 0x1420A72C;
const DST_BASE: u32 = 0x1420A6B4;
const C2_BASE: u32 = 0x1420A390;
const SH_BYTE_CELL: u32 = 0x1420A75C;

#[no_mangle]
pub extern "C" fn fn_081dd528(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as an integer FFI argument.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let idx = read_byte(a0);
    let mut v1 = a1;
    let mut v2 = a2;
    let val = read_byte(TBL + idx);
    if val == 0 {
        write_byte(TBL + idx, 1);
        let res = unsafe { ext_081cd310(read_word(PTR_TBL + (idx << 2)), v1, v2, PTR_TBL) };
        // The volatile frame reload after the call keeps the
        // frame live across it, so LLVM cannot sibling-call
        // this site: stock calls it with BL and returns
        // (OZ P1-L).
        let _ = read_frame_word(frame, 996);
        return res;
    }
    write_byte(TBL + idx, 0);
    let flag = read_byte(FLAG_CELL);
    let ent = REC + (idx << 3);
    let mut path_a = false;
    let mut sh = 0u32;
    if flag != 0 {
        let c = read_byte(SH_BYTE_CELL + 1);
        sh = if idx < 32 { c >> idx } else { 0 };
        if ((sh << 0x1F) as i32) < 0 {
            path_a = true;
        }
    }
    if path_a {
        v1 = read_byte(REC + (idx << 3));
        v2 = read_word(ent + 4);
        unsafe { ext_081dcb14(read_byte(ent + 2), v1, v2, sh) };
        let res = unsafe { ext_081cd310(read_word(PTR_TBL + (idx << 2)), v1, v2, PTR_TBL) };
        // Same anti-sibling-call frame reload as the val == 0
        // site above: stock calls this site with BL (OZ P1-L).
        let _ = read_frame_word(frame, 996);
        return res;
    }
    let v3 = if flag != 0 { sh } else { 0 };
    unsafe { ext_08309fb0(frame as u32 + 976 + 0x00000014, v1, v2, v3) };
    let e1 = read_byte(REC + (idx << 3));
    let e2 = read_word(ent + 4);
    let e0 = read_byte(ent + 2);
    unsafe { ext_081db750(e0, e1, e2, v3) };
    let g = read_byte(REC + (idx << 3));
    let h = read_byte(ent + 2);
    let slot = read_frame_word(frame, 996);
    let mut mult = g + (g << 2);
    mult += mult << 2;
    mult <<= 2;
    let dst2 = DST_BASE + (h << 1);
    write_halfword(dst2 + 26, mult as u16);
    unsafe { ext_0830a390(slot, e1, dst2, mult) };
    let h2 = read_byte(ent + 2);
    let dst3 = DST_BASE + (h2 << 1);
    write_frame_word(frame, 984, (read_halfword(dst3 + 26) as i16) as i32 as u32);
    write_frame_word(frame, 980, read_word(ent + 4));
    write_frame_word(frame, 976, read_byte(REC + (idx << 3)));
    let res2 = unsafe { ext_08309260(0x08338DBC, 0x06010A91, 0x00000004, h2) };
    unsafe { ext_081db7dc(res2, 0x06010A91, 0x00000004, h2) };
    v1 = 0x06010A91;
    v2 = 0x00000004;
    let c2 = read_byte(C2_BASE + 8);
    let sh2 = if idx < 32 { c2 >> idx } else { 0 };
    if ((sh2 << 0x1F) as i32) < 0 {
        let b9 = read_byte(C2_BASE + idx + 9);
        if b9 != 0 {
            unsafe { ext_081dc49c(idx, v1, sh2, b9) };
        }
        v2 = sh2;
    }
    unsafe { ext_081cd310(read_word(PTR_TBL + (idx << 2)), v1, v2, PTR_TBL) }
}
