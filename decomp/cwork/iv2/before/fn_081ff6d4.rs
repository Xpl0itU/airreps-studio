//! S865 stock function at 0x081ff6d4 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081ff6d4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IJ3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081ff3cc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ff6d4(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the walk builds its small
    // record at frame + 984 and passes frame + 988 to the
    // callees, exactly as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let head = core::ptr::read_volatile(0x14231F50 as *const u32);
        if head == 0 {
            ext_08309260(0x08338C50, 0x0605FDF8, 0, a3);
            return 0;
        }
        ext_08309260(0x08338C50, 0x0605FE39, 0, a3);
        let mut node = core::ptr::read_volatile(head.wrapping_add(8) as *const u32);
        while node != 0 {
            let nxt = node.wrapping_add(0x0C);
            let mut build = true;
            if a0 != 0 {
                let t = ext_0820c214(nxt, a0, 6, head);
                if t != 0 {
                    build = false;
                }
            }
            if build {
                let rec = frame_addr.wrapping_add(988);
                ext_0820c1e6(rec, nxt, 6, head);
                core::ptr::write_volatile(bp.add(996) as *mut u32, 0xFFFFFFFF);
                ext_081ff3cc(rec, nxt, 6, head);
            }
            node = core::ptr::read_volatile(node as *const u32);
        }
        0
    }
}
