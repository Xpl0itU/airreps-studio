#![no_std]
#[no_mangle]
pub extern "C" fn probe_maybeuninit_write(v: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut slot = core::mem::MaybeUninit::<u32>::uninit();
    slot.write(v ^ 0x5A5A);
    unsafe { slot.assume_init_read() }
}
