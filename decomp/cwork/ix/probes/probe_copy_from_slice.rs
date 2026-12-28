#![no_std]
#[no_mangle]
pub extern "C" fn probe_copy_from_slice(dst: u32, src: u32, n: u32, _a3: u32) -> u32 {
    unsafe {
        let s = core::slice::from_raw_parts(src as *const u8, n as usize);
        let d = core::slice::from_raw_parts_mut(dst as *mut u8, n as usize);
        d.copy_from_slice(s);
        *d.get_unchecked(0) as u32
    }
}
