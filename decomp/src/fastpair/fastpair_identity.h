/* fastpair_identity.h - anti-spoofing identity, build-time input.
 *
 * Plan 5.3: the Model ID and the anti-spoofing private key are
 * build-time inputs, never committed. A provisioned build passes
 * -include <generated header> ahead of this file; the generated
 * header (build_segment.py --fast-pair reading a gitignored
 * identity file, the fota-keys.env precedent - or the harness
 * with its clearly-labelled test identity) defines:
 *   FP_IDENTITY_PROVISIONED 1
 *   FP_MODEL_ID_VALUE       <24-bit model id>
 *   static const uint8_t fp_antispoof_privkey[32] = { ... };
 * (big-endian scalar). Without it, this header is the whole
 * story: the module builds WITHOUT an identity -
 * fp_has_identity() is 0, no discoverable frame is emitted,
 * Key-based Pairing stays silent. There is deliberately no
 * default key here: a placeholder that looks real must never
 * ship.
 */
#ifndef FASTPAIR_IDENTITY_H
#define FASTPAIR_IDENTITY_H

#include <stdint.h>
#include "fastpair.h"

#ifndef FP_IDENTITY_PROVISIONED
#define FP_MODEL_ID_VALUE FP_MODEL_ID_NONE
#endif

#endif /* FASTPAIR_IDENTITY_H */
