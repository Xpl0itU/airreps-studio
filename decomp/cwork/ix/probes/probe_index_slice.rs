#![no_std]
#[no_mangle]
pub extern "C" fn probe_index_slice(ptr: u32, n: u32, i: u32, _a3: u32) -> u32 {
    let s = unsafe { core::slice::from_raw_parts(ptr as *const u8, n as usize) };
    s[i as usize] as u32
}
