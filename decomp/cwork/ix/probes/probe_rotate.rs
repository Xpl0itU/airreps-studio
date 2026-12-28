#![no_std]
#[no_mangle]
pub extern "C" fn probe_rotate(v: u32, n: u32, _a2: u32, _a3: u32) -> u32 {
    v.rotate_left(n).wrapping_add(v.rotate_right(n ^ 17))
}
