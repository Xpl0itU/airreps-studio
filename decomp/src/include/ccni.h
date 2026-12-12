/*
 * ccni.h — CCNI, the CM4<->DSP0 inter-core channel of the AB1571AM.
 *
 * Evidence: dsp-emu/docs/cm4-dsp-boundary-cm4side.md (the CM4-side
 * boundary spec; every value below is marked proven there) and
 * decomp/COVERAGE.md (programme summary). CM4 ANC control reaches
 * the DSP ONLY as channel-0 CCNI messages — there is no shared ANC
 * struct (proven negative in the boundary spec).
 */
#ifndef DECOMP_INCLUDE_CCNI_H
#define DECOMP_INCLUDE_CCNI_H

#include <stdint.h>

/* Register blocks (region-table entries at flash 0x0832213C /
 * 0x0832214C in the CM4 image). */
#define CCNI_CM4_BASE          0xA2200000u  /* CM4-originated CCNI */
#define CCNI_DSP0_BASE         0xA2210000u  /* DSP0-originated CCNI */

/* One IRQ (19) serves the block; the ISR is at flash 0x081D0074 in
 * the CM4 image. Messages are 2 words (8 B) per channel. */
#define CCNI_IRQ               19
#define CCNI_MSG_WORDS         2
#define CCNI_CHANNELS          8

/* Payload arrays live in a dedicated RAM window (the only proven
 * CM4<->DSP shared RAM): TX 8 ch x 8 B at 0x0428FC5C, RX at
 * 0x0428FC9C, per-channel registration/flag words at 0x0428FCDC. */
#define CCNI_TX_PAYLOAD        0x0428FC5Cu
#define CCNI_RX_PAYLOAD        0x0428FC9Cu
#define CCNI_CHANNEL_FLAGS     0x0428FCDCu

/* Callback table: 32 entries in flash at 0x0830C850; the ISR invokes
 * the callback for the receiving channel with the RX payload. */
#define CCNI_CALLBACK_TABLE    0x0830C850u
#define CCNI_CALLBACK_COUNT    32

/* Channel assignments proven in the boundary spec: channel 0 is the
 * audio path (handler at flash 0x081DA06C, dense msgid space
 * 0x8000-0x8Cxx); channel 8 (in the registration/flag numbering) is
 * the DSP-alive signal, callback at flash 0x081D014C setting the flag
 * byte at 0x14209798. */
#define CCNI_CH_AUDIO          0
#define CCNI_AUDIO_MSGID_BASE  0x8000
#define CCNI_AUDIO_MSGID_END   0x8CFF
#define CCNI_DSP_ALIVE_FLAG    0x14209798u

/* One CCNI message: two words, as laid out in the payload arrays. */
struct ccni_msg {
    uint32_t word0;
    uint32_t word1;
};

#endif /* DECOMP_INCLUDE_CCNI_H */
