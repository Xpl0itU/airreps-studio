//! S865 stock function at 0x081e7abc — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081e/app_fn_081e7abc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a cursor over the word array pointed to by the state
//! block at 0x14230368 + 28: the entry under the cursor and
//! its predecessor are differenced against the block's
//! counter at +24; on pass the counter advances, a halfword
//! pair fetched through the table pointer at +32 selects a
//! record, and fields from that record are handed to two
//! calls of the same callee with a frame record the first
//! call fills), but what the table holds is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081e6258(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e85e0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// State block base.
const STATE: u32 = 0x14230368;

#[no_mangle]
pub extern "C" fn fn_081e7abc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the state block
    // and the frame record: the unsafe boundary (fixed
    // addresses and caller buffers; the frame is the
    // chain's frame model). Only the first 1024 bytes of
    // the frame are zeroed, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        if a0 == 0 {
            return !4u32;
        }
        let v = ext_081e6258(a0, a1, a2, a3);
        if v == 0 {
            return 0xFFFFFFFF;
        }
        let wd = |off: u32| core::ptr::read_volatile(STATE.wrapping_add(off) as *const u32);
        if wd(12) == 0 {
            return 0xFFFFFFFF;
        }
        let idx = wd(20);
        if idx == 0 {
            return 0xFFFFFFFF;
        }
        let counter = wd(24);
        let array = wd(28);
        let cur = core::ptr::read_volatile(array.wrapping_add(idx << 2) as *const u32);
        let prev = core::ptr::read_volatile(
            array.wrapping_add(idx << 2).wrapping_sub(4) as *const u32,
        );
        let diff = cur.wrapping_sub(prev);
        if counter >= diff {
            return !3u32;
        }
        let table = wd(32);
        let s = prev.wrapping_add(counter);
        let h0 = core::ptr::read_volatile(table.wrapping_add(s << 2) as *const u16) as u32;
        let h1 = core::ptr::read_volatile(table.wrapping_add((s << 2) + 2) as *const u16) as u32;
        core::ptr::write_volatile(STATE.wrapping_add(24) as *mut u32, counter.wrapping_add(1));
        let rec = 0x1Cu32.wrapping_mul(h0).wrapping_add(wd(8));
        let total = core::ptr::read_volatile(rec.wrapping_add(16) as *const u32)
            .wrapping_add(h1.wrapping_add(h1 << 2));
        let b2 = core::ptr::read_volatile(total.wrapping_add(2) as *const u16) as u32;
        let b1 = core::ptr::read_volatile(total.wrapping_add(1) as *const u8) as u32;
        let fbase = bp as u32;
        core::ptr::write_volatile(bp.add(980) as *mut u32, h0);
        core::ptr::write_volatile(bp.add(968) as *mut u32, 0x14);
        ext_081e85e0(h0, b1, b2, fbase.wrapping_add(968 + 0x14));
        let r2 = (core::ptr::read_volatile(bp.add(992) as *const u16) as u32)
            .wrapping_add(core::ptr::read_volatile(bp.add(994) as *const u8) as u32)
            .wrapping_add(0x14);
        core::ptr::write_volatile(
            bp.add(968) as *mut u32,
            core::ptr::read_volatile(bp.add(995) as *const u8) as u32,
        );
        ext_081e85e0(
            core::ptr::read_volatile(bp.add(980) as *const u32),
            core::ptr::read_volatile(bp.add(989) as *const u8) as u32,
            r2,
            a0,
        );
        0
    }
}
