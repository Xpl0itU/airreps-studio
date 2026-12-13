/*
 * bt_name_605.S — the S605 Bluetooth default-name port as source
 * (catalogue §12; the S605 analogue of src/ultra/bt_name.S).
 *
 * S605 carries the default name in TWO CM4 rodata strings, one per
 * NAME_RESET mode, where S865/S705 carry one:
 *   mode 1 at 0x083136A4: stock "AirPods \0" (9 bytes — the model's
 *     own second default, trailing space and all);
 *   mode 0 at 0x083136AD: stock "cc ultimate\0" (12 bytes).
 * Our build sets both to the product name "AirPods" (7 bytes,
 * NUL-padded to each span). Because NAME_RESET writes the name
 * with a hardcoded length immediate per record (mode 1 writes 8,
 * mode 0 writes 11), the four length immediates in NAME_RESET
 * (0x0825A830) are part of the port: each becomes movs r2, #7.
 * The segment build (tools/build_segment.py, --baseline custom)
 * places these six sections at their flash addresses through the
 * generated linker script, after checking each span's stock
 * pre-image; the NVDM occurrences of the name live in
 * src/data/nvdm-defaults.json (per-model value "AirPods").
 */
    .section .rodata.bt_name_605_mode1, "a", %progbits
    .global bt_name_605_mode1
bt_name_605_mode1:
    .ascii "AirPods\0\0"
    .size bt_name_605_mode1, .-bt_name_605_mode1

    .section .rodata.bt_name_605_mode0, "a", %progbits
    .global bt_name_605_mode0
bt_name_605_mode0:
    .ascii "AirPods\0\0\0\0\0"
    .size bt_name_605_mode0, .-bt_name_605_mode0

    .thumb
    .syntax unified
    .section .text.name_reset_len_a872, "ax", %progbits
    .global name_reset_len_a872
name_reset_len_a872:
    movs r2, #7                 @ mode 1, F202 write length: 8 -> 7
    .size name_reset_len_a872, .-name_reset_len_a872

    .section .text.name_reset_len_a87e, "ax", %progbits
    .global name_reset_len_a87e
name_reset_len_a87e:
    movs r2, #7                 @ mode 1, F203 write length: 8 -> 7
    .size name_reset_len_a87e, .-name_reset_len_a87e

    .section .text.name_reset_len_a8a8, "ax", %progbits
    .global name_reset_len_a8a8
name_reset_len_a8a8:
    movs r2, #7                 @ mode 0, F202 write length: 11 -> 7
    .size name_reset_len_a8a8, .-name_reset_len_a8a8

    .section .text.name_reset_len_a8b2, "ax", %progbits
    .global name_reset_len_a8b2
name_reset_len_a8b2:
    movs r2, #7                 @ mode 0, F203 write length: 11 -> 7
    .size name_reset_len_a8b2, .-name_reset_len_a8b2
