#![no_std]
#[no_mangle]
pub extern "C" fn probe_windows(ptr: u32, n: u32, _a2: u32, _a3: u32) -> u32 {
    let s = unsafe { core::slice::from_raw_parts(ptr as *const u8, n as usize) };
    let mut acc: u32 = 0;
    for w in s.windows(3) {
        acc = acc.wrapping_add(w[0] as u32).wrapping_add(w[2] as u32);
    }
    acc
}
