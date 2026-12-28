/* fastpair.h - Fast Pair (GFPS) provider module: shared definitions.
 *
 * Task JZ (Fast Pair Phase 1, module core). Design of record:
 * docs/fast-pair-plan.md as amended by decomp/cwork/RESULTS-JL.md.
 * Identity route B (debug model IDs only, the maintainer's decision,
 * plan section 8). The module carries NO crypto of its own: SHA-256
 * and secp256r1 are the verified stock entries (RESULTS-JL E5a/E5b,
 * RESULTS-JZ gate 3), AES is the stock bt_os_layer driver entries
 * (RESULTS-JZ gate 3). Interfaces to stock run exclusively through
 * the fw_* wrappers in decomp/src/fastpair/airoha_targets.h.
 *
 * Two-layer toggle (plan 5.4): build-time --fast-pair in
 * decomp/tools/build_segment.py (default off; off = the module is
 * not compiled or linked and the segment delta is empty), and the
 * runtime enable byte in the AFP1 record below (default OFF).
 * Disabled observably means: no 0xFE2C service data in any
 * advertisement, the FP GATT service not enrolled, and stored
 * account keys + the personalized name RETAINED (disable is not
 * forget; the identity-reset/forget path wipes them).
 */
#ifndef FASTPAIR_H
#define FASTPAIR_H

#include <stdint.h>
#include <stddef.h>

/* NVKEY for the AFP1 record (collision-checked in RESULTS-JL: the
 * attributed-key header, the stock NVDM defaults region, stock code
 * immediates and the real-bud evidence dumps attest no other FC2x
 * key than MagicPairing's FC20; FC21 is the analysis-only diag
 * record). Like FC20, AFP1 has NO NVDM default record: the module
 * initialises it (enable byte OFF) on first run. */
#define FP_NVKEY_RECORD        0xFC22u
#define FP_RECORD_MAGIC        0x31504641u /* "AFP1" little-endian */
#define FP_RECORD_VERSION      1u

#define FP_ACCOUNT_KEY_MAX     10u   /* spec floor is 5; LRU eviction */
#define FP_NAME_MAX            64u   /* personalized name, UTF-8 */
#define FP_MODEL_ID_NONE       0xFFFFFFu

/* One account-key slot. Packed byte layout; the module accesses the
 * fields individually, never through aligned loads. */
typedef struct __attribute__((packed)) {
    uint8_t  key[16];
    uint32_t last_used;   /* fp_state.lru_clock value at last use */
    uint8_t  valid;       /* 0 = empty slot */
} fp_account_key_t;

/* The AFP1 NV record: header + enable byte + model-visible state,
 * the account-key list with LRU metadata, the personalized name and
 * the battery levels the not-discoverable frame reports.
 * Total 290 bytes, one record. (Whether the NVDM layer accepts a
 * single record of this size on the production path is a Phase 2
 * check; the FC20 precedent is 100 bytes. If a size limit binds,
 * the plan's split into a state record + a key-list record is the
 * recorded fallback.) */
typedef struct __attribute__((packed)) {
    uint32_t magic;                 /* FP_RECORD_MAGIC */
    uint8_t  version;               /* FP_RECORD_VERSION */
    uint8_t  enable;                /* runtime toggle, default 0 */
    uint8_t  key_count;             /* valid slots in keys[] */
    uint8_t  flags;                 /* reserved, 0 */
    uint32_t lru_clock;             /* monotone counter for LRU */
    fp_account_key_t keys[FP_ACCOUNT_KEY_MAX];
    uint8_t  name_len;              /* 0..FP_NAME_MAX */
    uint8_t  name[FP_NAME_MAX];     /* personalized name, UTF-8 */
    uint8_t  battery[3];            /* left, right, case; 0xFF = unknown */
} fp_nv_record_t;

/* GATT service 0xFE2C: characteristic UUID suffixes under the
 * FE2C123x-8366-4814-8EB0-01DE32100BEA base (plan 1.2). */
#define FP_UUID_MODEL_ID       0x1233u
#define FP_UUID_KEY_PAIRING    0x1234u
#define FP_UUID_PASSKEY        0x1235u
#define FP_UUID_ACCOUNT_KEY    0x1236u
#define FP_UUID_ADDITIONAL     0x1237u

/* Provisional attribute-handle block (Phase 1). Stock handles are
 * pre-assigned (DIS occupies 0x62-0x72); the production block awaits
 * the Phase 2 full stock handle-map census. 7 handles: service
 * declaration, then declaration+value per characteristic for
 * Key-based Pairing, Passkey and Account Key. The Model ID
 * characteristic (read-only) takes the last pair. */
#define FP_HANDLE_BASE         0x00C0u
#define FP_HANDLE_COUNT        9u

/* Session states. K (the session key) lives in module RAM only,
 * is wiped by fp_session_reset(), and is never persisted and never
 * reused after a pairing attempt completes or fails (plan 1.3). */
enum fp_session_state {
    FP_SESSION_IDLE = 0,       /* no K held */
    FP_SESSION_KEY_ESTABLISHED,/* K derived, request verified */
    FP_SESSION_PASSKEY_OK,     /* passkey step completed */
    FP_SESSION_DONE            /* account key written; K wiped */
};

/* ---- module core API (fastpair.c) --------------------------------
 * The characteristic handlers are pure functions over (module
 * state, request bytes) -> (response bytes / action), behind the
 * fw_* HAL, so the Unicorn battery (scripts/fastpair/) drives the
 * compiled module exactly as the MagicPairing battery drives its
 * module. Platform wiring (advertising-set ownership, the GATTS
 * walker, the stock pairing-mode predicate, the SSP passkey source)
 * is Phase 2; the seams are the setters below. */

/* Load (or create) the AFP1 record; reset session state. */
void fp_init(void);

/* Runtime toggle: 1 only when the AFP1 enable byte is set. */
int fp_is_enabled(void);
void fp_set_enabled(int on);

/* Pairing-mode predicate seam. Phase 2 wires the stock predicate
 * (plan 4.3: reusing the stock predicate is a design requirement);
 * in Phase 1 the harness drives it. The Key-based Pairing handler
 * consults it on every request (plan 1.3 invariant). */
void fp_set_pairing_mode(int in_pairing_mode);
int fp_in_pairing_mode(void);

/* Own-address seam: the provider's current BLE address and its
 * public BR/EDR address, in protocol byte order (most significant
 * byte first, as they appear in the Key-based Pairing request's
 * address field). Phase 2 refreshes these from the stock getters
 * on the advertising cadence (the BLE address is an RPA and
 * rotates); Phase 1's harness sets them directly. The request
 * handler accepts a request whose address field matches either. */
void fp_set_own_addresses(const uint8_t ble[6],
                          const uint8_t public_addr[6]);

/* Rotate the not-discoverable frame's salt (and therefore the
 * account-key filter). Phase 2 calls this on the advertising
 * cadence; it also happens on fp_init and whenever the account
 * key list changes. */
void fp_rotate_filter_salt(void);

/* Build the 0xFE2C service-data payload for the current state:
 *  - enabled + pairing mode: discoverable frame, exactly the
 *    3-byte Model ID;
 *  - enabled + not pairing mode + at least one account key:
 *    not-discoverable frame (flags byte, account-key filter,
 *    battery values);
 *  - disabled, or no identity for the discoverable frame and no
 *    account keys: 0 (no FP service data at all).
 * Returns the payload length written to out (cap bytes). */
uint16_t fp_build_service_data(uint8_t *out, uint16_t cap);

/* Enroll / unenroll the 0xFE2C service with the stock GATTS
 * manager (RESULTS-JL E2: message 0x1000000a registers, 0x1000000d
 * unregisters, through bt_gatts_service_get_attribute_value).
 * Return 0 on the manager's success convention. Enrollment is a
 * no-op returning <0 while disabled. The formed-list walker half
 * of registration is a Phase 2 surface (RESULTS-JZ gate 2). */
int fp_gatt_enroll(void);
int fp_gatt_unenroll(void);

/* Key-based Pairing characteristic (write + notify). req is the
 * raw written value: a 16-byte encrypted block, optionally followed
 * by the Seeker's 64-byte ephemeral public key. On success the
 * encrypted response is written to rsp (16 bytes) and its length
 * returned. Every rejection is SILENT (returns 0, no response):
 * not in pairing mode and no account-key match (Case 2), wrong
 * embedded address, replayed request, no identity provisioned. */
uint16_t fp_handle_key_pairing(const uint8_t *req, uint16_t len,
                               uint8_t *rsp);

/* Passkey characteristic (write + notify). Carries the encrypted
 * passkey blocks both ways so the BR/EDR numeric-comparison value
 * can be checked against the BLE channel.
 * E4 DEPENDENCY: the provider's own passkey originates in the
 * stock BR/EDR SSP flow, whose passkey surface is OPEN evidence
 * (RESULTS-JL E4: no passkey entry exists in the image's name
 * tables). Phase 1 implements the characteristic logic against
 * fp_set_local_passkey() as the seam; Phase 2 wires the real
 * source (or the spec's Just-Works-only conditions) with the
 * settling capture in hand. */
void fp_set_local_passkey(uint32_t passkey);
uint16_t fp_handle_passkey(const uint8_t *req, uint16_t len,
                           uint8_t *rsp);
/* 1 when the Seeker's passkey matched the local one this session. */
int fp_passkey_verified(void);

/* Account Key characteristic (write only). Accepts a write only in
 * a live session whose passkey step completed when bonding
 * requires it (plan 1.3); a first byte of 0xFF marks the temporary
 * session key, which is used for the filter but never stored.
 * Returns 0 when the key was stored (or accepted as temporary),
 * <0 on rejection. */
int fp_handle_account_key(const uint8_t *req, uint16_t len);

/* Additional Data characteristic (write + notify): the
 * personalized-name extension. Wire form: an 8-byte truncated
 * HMAC-SHA256 over the rest, an 8-byte nonce, then the AES-CTR
 * payload [data id 0x01][name bytes] (SDK construction, mirrored
 * in fastpair_crypto.c). Accepted only in a live session; the
 * integrity key is tried as the session key first, then each
 * stored account key. On success the name is stored in the AFP1
 * record. Returns 0 on success, <0 on rejection. */
int fp_handle_additional_data(const uint8_t *req, uint16_t len);

/* Wipe K and per-attempt state (salts, passkey material). Called
 * when a pairing attempt completes, fails, or the link drops. */
void fp_session_reset(void);

/* The anti-spoofing identity (Model ID + private key) is a
 * build-time input (plan 5.3): generated header fastpair_identity.h
 * when provisioned, otherwise the module builds WITHOUT an
 * identity: fp_has_identity() is 0, the discoverable frame is
 * never emitted, and Key-based Pairing stays silent. There is no
 * placeholder key. The harness build injects the published Linux
 * kernel SMP debug key pair (net/bluetooth/smp.c test_debug_key)
 * as the clearly-labelled test identity. */
int fp_has_identity(void);
uint32_t fp_model_id(void);

#endif /* FASTPAIR_H */
