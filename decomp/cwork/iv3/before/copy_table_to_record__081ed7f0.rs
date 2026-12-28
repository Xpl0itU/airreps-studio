//! S865 stock function at 0x081ed7f0 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/081e/app_fn_081ed7f0.c`.
//!
//! What it does (traced from the body; the port's original
//! name evidence): copies five words from the constant
//! table at 0x0830A508 into the frame record at frame +
//! 988, validates through the check helper (a non-zero
//! result diverts to the report helper, whose result is
//! returned), then passes the record through the two
//! submit helpers and finishes with a notification
//! carrying the word the second submit parked at frame +
//! 980. No argument is used.

#![no_std]

extern "C" {
    fn ext_081f4500(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4838(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fa474(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn copy_table_to_record__081ed7f0(_unused0: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 988
    // is passed to two callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary
    // (the chain's frame model), mirroring the C's mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let table: u32 = 0x0830A508;
        let record = frame_addr.wrapping_add(976).wrapping_add(0x0C);
        for i in 0..4u32 {
            let word = core::ptr::read_volatile(table.wrapping_add(i * 4) as *const u32);
            core::ptr::write_volatile(record.wrapping_add(i * 4) as *mut u32, word);
        }
        let last_word = core::ptr::read_volatile(table.wrapping_add(16) as *const u32);
        core::ptr::write_volatile(record.wrapping_add(16) as *mut u32, last_word);
        let check = ext_081fd440(0, 0x9210, 0x081F4941, last_word);
        if check != 0 {
            return ext_08309e10(0x083393DC, 0x06021C4C, 0x01, check);
        }
        core::ptr::write_volatile(bp.add(980) as *mut u32, 0);
        let token = ext_081fa474(0x06, record, 0x081F4941, last_word);
        ext_081f4838(token, record, 0x081F4941, last_word);
        let parked = core::ptr::read_volatile(bp.add(980) as *const u32);
        ext_081f4500(0x14230E28, 0x081ED595, parked, parked)
    }
}
