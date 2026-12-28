#![no_std]
#[no_mangle]
pub extern "C" fn probe_swap(i: u32, j: u32, x: u32, y: u32) -> u32 {
    let mut arr = [x, y, x ^ y, x.wrapping_add(y), 5, 6, 7, 8];
    arr.swap((i & 7) as usize, (j & 7) as usize);
    arr[0].wrapping_add(arr[1])
}
