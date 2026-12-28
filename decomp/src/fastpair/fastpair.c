/* fastpair.c - Fast Pair (GFPS) provider module core, Phase 1.
 *
 * Behavioural reference: docs/fast-pair-plan.md (spec surface in
 * section 1.2, security invariants in 1.3) and the embedded SDK
 * measured in Task KA, whose wire constructions this file mirrors
 * (request/response layouts, the account-key filter, the passkey
 * blocks, the Additional Data framing). Where the plan's stated
 * invariants are stricter than the SDK's shipped behaviour - the
 * pairing-mode predicate on the ECDH path, replay rejection - the
 * plan wins; those checks are the WhisperPair (CVE-2025-36911)
 * classes and are marked INVARIANT below.
 *
 * Platform wiring is Phase 2 (RESULTS-KX): the advertising-set
 * acquire with its allocator precondition (fp_adv_acquire) and
 * the GATTS formed-list node builder (fp_gatt_form_node) are
 * wired and gate-proven here. Two surfaces remain seams on
 * recorded evidence, not oversight: the stock pairing-mode
 * predicate (no gate-grade stock source exists in the image)
 * and the SSP passkey source (no passkey-shaped field exists at
 * the GAP auth surface; the remaining gap sits below the GAP
 * auth dispatcher and only the E4 HCI capture settles it). The
 * seams are fp_set_pairing_mode, fp_set_own_addresses and
 * fp_set_local_passkey.
 */

#include "fastpair.h"
#include "fastpair_crypto.h"
#include "fastpair_identity.h"
#include "airoha_targets.h"

/* ---- wire constants (SDK-mirrored) ---------------------------- */
#define FP_MSG_KEY_PAIRING_REQUEST   0x00u
#define FP_MSG_ACTION_REQUEST        0x10u
#define FP_MSG_KEY_PAIRING_RESPONSE  0x01u
#define FP_MSG_KEY_PAIRING_RESPONSE_EXT 0x02u
#define FP_MSG_SEEKER_PASSKEY        0x02u
#define FP_MSG_PROVIDER_PASSKEY      0x03u
#define FP_MSG_ACCOUNT_KEY           0x04u
#define FP_MSG_TEMPORARY_KEY         0xFFu

#define FP_FLAG_INITIATE_PAIRING     0x40u /* seeker asks provider to initiate bonding; seeker BR/EDR address at [8..13] */
#define FP_FLAG_NOTIFY_NAME          0x20u
#define FP_FLAG_RETROACTIVE          0x10u
#define FP_FLAG_SEEKER_SUPPORTS_BLE  0x08u

#define FP_FILTER_SALT_SIZE          2u
#define FP_MAX_FAILURES              5u /* consecutive failures before lockout (SDK class) */

/* Not-discoverable frame LT bytes: (length << 4) | type. */
#define FP_LT_TYPE_FILTER_NO_UI      2u
#define FP_LT_SALT                   ((FP_FILTER_SALT_SIZE << 4) | 1u)
#define FP_LT_BATTERY_UI             0x33u /* len 3, type 3 */

#define FP_DATA_ID_PERSONALIZED_NAME 0x01u

/* ---- GATT service definition, source form ----------------------
 * The semantic attribute table for the 0xFE2C service.
 * fp_gatt_form_node (below) consumes this table to build the
 * walker's formed-list node; gate 2 exercised the
 * register/unregister messages, gate 2b (RESULTS-KX) the walker
 * itself. Handles are the census-confirmed block from
 * fastpair.h. */
typedef struct {
    uint16_t handle;
    uint16_t uuid_suffix; /* 0x2800 service decl, 0x2803 char decl, else FP_UUID_* */
    uint8_t  properties;
} fp_attr_def_t;

static const fp_attr_def_t fp_attrs[FP_HANDLE_COUNT] = {
    { FP_HANDLE_BASE + 0, 0x2800, 0x00 }, /* service declaration */
    { FP_HANDLE_BASE + 1, 0x2803, 0x00 }, /* Key-based Pairing decl */
    { FP_HANDLE_BASE + 2, FP_UUID_KEY_PAIRING, 0x28 }, /* write + notify */
    { FP_HANDLE_BASE + 3, 0x2803, 0x00 }, /* Passkey decl */
    { FP_HANDLE_BASE + 4, FP_UUID_PASSKEY, 0x28 },     /* write + notify */
    { FP_HANDLE_BASE + 5, 0x2803, 0x00 }, /* Account Key decl */
    { FP_HANDLE_BASE + 6, FP_UUID_ACCOUNT_KEY, 0x08 }, /* write */
    { FP_HANDLE_BASE + 7, 0x2803, 0x00 }, /* Model ID decl */
    { FP_HANDLE_BASE + 8, FP_UUID_MODEL_ID, 0x02 },    /* read */
};

int fp_gatt_attr_count(void)
{
    return FP_HANDLE_COUNT;
}

const void *fp_gatt_attr(int index)
{
    if (index < 0 || index >= (int)FP_HANDLE_COUNT)
        return NULL;
    return &fp_attrs[index];
}

/* ATCI redirect stub: the stock handlers inside the FP carve
 * stretch are reachable only through the ATCI table; the build
 * points those table entries here (targets.json), the
 * mp_atci_stub pattern. Returns 1, the dispatcher's handled
 * convention the MagicPairing stub established. */
uint32_t fp_atci_stub(void *param)
{
    (void)param;
    return 1u;
}

/* ---- module state (RAM only; K never persists) ----------------- */
typedef struct {
    fp_nv_record_t nv;
    int nv_loaded;
    int pairing_mode;
    int session_state;
    uint8_t session_key[16];
    int bonding_required;
    /* Replay memory: the last four accepted requests (ciphertext
     * block + decrypted salt). Survives session resets; cleared
     * by fp_init. */
    uint8_t last_requests[4][16];
    uint8_t last_salts[4][2];
    int replay_count;          /* entries used, 0..4 */
    int replay_next;           /* ring insert position */
    uint32_t local_passkey;
    int local_passkey_set;
    uint32_t seeker_passkey;
    int seeker_passkey_set;
    uint8_t temp_key[16];
    int have_temp_key;
    uint8_t own_ble_addr[6];
    uint8_t own_public_addr[6];
    uint8_t filter_salt[FP_FILTER_SALT_SIZE];
    unsigned fail_count;
    int locked_out;
} fp_state_t;

static fp_state_t fp_state;

/* ---- NV record -------------------------------------------------- */

static void fp_nv_default(fp_nv_record_t *rec)
{
    fp_memset(rec, 0, sizeof(*rec));
    rec->magic = FP_RECORD_MAGIC;
    rec->version = FP_RECORD_VERSION;
    rec->enable = 0; /* runtime toggle default OFF (plan 5.4b) */
    for (int i = 0; i < 3; i++)
        rec->battery[i] = 0xFF;
}

static void fp_load_nv(void)
{
    uint32_t len = sizeof(fp_state.nv);
    int32_t rc = fw_nvkey_read(FP_NVKEY_RECORD,
                               (uint8_t *)&fp_state.nv, &len);
    if (rc != 0 || len != sizeof(fp_state.nv) ||
        fp_state.nv.magic != FP_RECORD_MAGIC ||
        fp_state.nv.version != FP_RECORD_VERSION) {
        fp_nv_default(&fp_state.nv);
        fw_nvkey_write(FP_NVKEY_RECORD,
                       (const uint8_t *)&fp_state.nv,
                       sizeof(fp_state.nv));
    }
    fp_state.nv_loaded = 1;
}

static void fp_save_nv(void)
{
    fw_nvkey_write(FP_NVKEY_RECORD, (const uint8_t *)&fp_state.nv,
                   sizeof(fp_state.nv));
}

/* ---- lifecycle ---------------------------------------------------- */

void fp_session_reset(void)
{
    fp_secure_zero(fp_state.session_key, sizeof(fp_state.session_key));
    fp_state.session_state = FP_SESSION_IDLE;
    fp_state.bonding_required = 0;
    fp_state.seeker_passkey = 0;
    fp_state.seeker_passkey_set = 0;
    /* The replay memory deliberately survives a session reset:
     * it is per-device attempt state, and clearing it here would
     * let a captured request be replayed in the next session -
     * the exact class plan 1.3 names. fp_init clears it. */
}

void fp_init(void)
{
    fp_load_nv();
    fp_session_reset();
    fp_secure_zero(fp_state.last_requests, sizeof(fp_state.last_requests));
    fp_secure_zero(fp_state.last_salts, sizeof(fp_state.last_salts));
    fp_state.replay_count = 0;
    fp_state.replay_next = 0;
    fp_state.pairing_mode = 0;
    fp_state.local_passkey = 0;
    fp_state.local_passkey_set = 0;
    fp_state.have_temp_key = 0;
    fp_secure_zero(fp_state.temp_key, sizeof(fp_state.temp_key));
    fp_state.fail_count = 0;
    fp_state.locked_out = 0;
    fp_rotate_filter_salt();
}

int fp_is_enabled(void)
{
    if (!fp_state.nv_loaded)
        fp_load_nv();
    return fp_state.nv.enable != 0;
}

void fp_set_enabled(int on)
{
    if (!fp_state.nv_loaded)
        fp_load_nv();
    fp_state.nv.enable = on ? 1 : 0;
    fp_save_nv();
    if (!on)
        fp_session_reset();
}

void fp_set_pairing_mode(int in_pairing_mode)
{
    if (in_pairing_mode && !fp_state.pairing_mode) {
        /* A fresh pairing-mode entry is a physical user action;
         * it clears the failure lockout (SDK reject-timeout
         * class, adapted to the module's eventless core). */
        fp_state.fail_count = 0;
        fp_state.locked_out = 0;
    }
    fp_state.pairing_mode = in_pairing_mode ? 1 : 0;
}

int fp_in_pairing_mode(void)
{
    return fp_state.pairing_mode;
}

void fp_set_own_addresses(const uint8_t ble[6],
                          const uint8_t public_addr[6])
{
    fp_memcpy(fp_state.own_ble_addr, ble, 6);
    fp_memcpy(fp_state.own_public_addr, public_addr, 6);
}

void fp_rotate_filter_salt(void)
{
    fp_random(fp_state.filter_salt, FP_FILTER_SALT_SIZE);
}

int fp_has_identity(void)
{
#ifdef FP_IDENTITY_PROVISIONED
    return 1;
#else
    return 0;
#endif
}

uint32_t fp_model_id(void)
{
    return FP_MODEL_ID_VALUE;
}

/* ---- failure accounting ------------------------------------------- */

static void fp_note_failure(void)
{
    if (++fp_state.fail_count >= FP_MAX_FAILURES)
        fp_state.locked_out = 1;
}

/* ---- account-key list (LRU) ---------------------------------------- */

static int fp_key_find(const uint8_t key[16])
{
    for (int i = 0; i < (int)FP_ACCOUNT_KEY_MAX; i++)
        if (fp_state.nv.keys[i].valid &&
            fp_memcmp(fp_state.nv.keys[i].key, key, 16) == 0)
            return i;
    return -1;
}

static void fp_key_touch(int idx)
{
    fp_state.nv.keys[idx].last_used = ++fp_state.nv.lru_clock;
}

/* Insert a key (dedupe + touch, free slot, or LRU eviction).
 * Returns the slot index. */
static int fp_key_insert(const uint8_t key[16])
{
    int idx = fp_key_find(key);
    if (idx >= 0) {
        fp_key_touch(idx);
        return idx;
    }
    idx = -1;
    for (int i = 0; i < (int)FP_ACCOUNT_KEY_MAX; i++)
        if (!fp_state.nv.keys[i].valid) {
            idx = i;
            break;
        }
    if (idx < 0) {
        uint32_t oldest = 0xFFFFFFFFu;
        for (int i = 0; i < (int)FP_ACCOUNT_KEY_MAX; i++)
            if (fp_state.nv.keys[i].last_used <= oldest) {
                oldest = fp_state.nv.keys[i].last_used;
                idx = i;
            }
    } else {
        fp_state.nv.key_count++;
    }
    fp_memcpy(fp_state.nv.keys[idx].key, key, 16);
    fp_state.nv.keys[idx].valid = 1;
    fp_key_touch(idx);
    return idx;
}

/* ---- advertising frames --------------------------------------------- */

uint16_t fp_build_service_data(uint8_t *out, uint16_t cap)
{
    if (!fp_is_enabled())
        return 0;

    if (fp_state.pairing_mode && fp_has_identity()) {
        /* Discoverable: exactly the 3-byte Model ID, big-endian. */
        if (cap < 3)
            return 0;
        uint32_t mid = fp_model_id();
        out[0] = (uint8_t)(mid >> 16);
        out[1] = (uint8_t)(mid >> 8);
        out[2] = (uint8_t)mid;
        return 3;
    }

    /* Not discoverable: account-key filter frame. Collect the
     * filter key set: the temporary key (most recent) plus stored
     * keys, most-recently-used first, capped at FP_ACCOUNT_KEY_MAX
     * (the filter length nibble caps the size at 15 bytes). */
    const uint8_t *keys[FP_ACCOUNT_KEY_MAX];
    int n = 0;
    if (fp_state.have_temp_key)
        keys[n++] = fp_state.temp_key;
    {
        int order[FP_ACCOUNT_KEY_MAX];
        int m = 0;
        for (int i = 0; i < (int)FP_ACCOUNT_KEY_MAX; i++)
            if (fp_state.nv.keys[i].valid)
                order[m++] = i;
        /* insertion sort by last_used, descending (m <= 10) */
        for (int i = 1; i < m; i++) {
            int v = order[i];
            int j = i - 1;
            while (j >= 0 &&
                   fp_state.nv.keys[order[j]].last_used <
                       fp_state.nv.keys[v].last_used) {
                order[j + 1] = order[j];
                j--;
            }
            order[j + 1] = v;
        }
        for (int i = 0; i < m && n < (int)FP_ACCOUNT_KEY_MAX; i++)
            keys[n++] = fp_state.nv.keys[order[i]].key;
    }
    if (n == 0)
        return 0;

    uint16_t s = (uint16_t)((6 * n + 15) / 5); /* filter bytes */
    int have_battery = fp_state.nv.battery[0] != 0xFF ||
                       fp_state.nv.battery[1] != 0xFF ||
                       fp_state.nv.battery[2] != 0xFF;
    uint16_t total = (uint16_t)(1 + 1 + s + 1 + FP_FILTER_SALT_SIZE +
                                (have_battery ? 4 : 0));
    if (cap < total)
        return 0;

    uint8_t *p = out;
    *p++ = 0x00; /* flags byte */
    *p++ = (uint8_t)((s << 4) | FP_LT_TYPE_FILTER_NO_UI);
    uint8_t *filter = p;
    fp_memset(filter, 0, s);
    p += s;
    *p++ = FP_LT_SALT;
    fp_memcpy(p, fp_state.filter_salt, FP_FILTER_SALT_SIZE);
    p += FP_FILTER_SALT_SIZE;
    uint8_t *battery_field = NULL;
    if (have_battery) {
        battery_field = p;
        *p++ = FP_LT_BATTERY_UI;
        for (int i = 0; i < 3; i++) {
            uint8_t lvl = fp_state.nv.battery[i];
            *p++ = (lvl == 0xFF) ? 0x7F : (uint8_t)(lvl & 0x7F);
        }
    }

    /* Bloom filter (SDK construction): per key, SHA-256 over
     * key || salt || battery LT field (with header, when present);
     * eight bit positions from the big-endian 32-bit words of the
     * hash, modulo s*8. */
    for (int k = 0; k < n; k++) {
        uint8_t hash[32];
        fp_sha256_ctx_t ctx;
        fp_sha256_init(&ctx);
        fp_sha256_update(&ctx, keys[k], 16);
        fp_sha256_update(&ctx, fp_state.filter_salt,
                         FP_FILTER_SALT_SIZE);
        if (battery_field)
            fp_sha256_update(&ctx, battery_field, 4);
        fp_sha256_final(&ctx, hash);
        for (int j = 0; j < 8; j++) {
            uint32_t x = ((uint32_t)hash[4 * j] << 24) |
                         ((uint32_t)hash[4 * j + 1] << 16) |
                         ((uint32_t)hash[4 * j + 2] << 8) |
                         (uint32_t)hash[4 * j + 3];
            uint32_t bit = x % ((uint32_t)s * 8u);
            filter[bit / 8] |= (uint8_t)(1u << (bit % 8));
        }
        fp_secure_zero(hash, sizeof(hash));
    }
    return total;
}

/* ---- GATT enrollment (gate 2 surface) ------------------------------- */

int fp_gatt_enroll(void)
{
    if (!fp_is_enabled())
        return -1;
    /* Register descriptor (gate 2): u16 start handle at +0, u8 at
     * +2 copied into the manager's slot table. */
    struct {
        uint16_t start_handle;
        uint8_t attr_count;
        uint8_t reserved;
    } desc;
    desc.start_handle = FP_HANDLE_BASE;
    desc.attr_count = FP_HANDLE_COUNT;
    desc.reserved = 0;
    return (int)fw_gatts_message(FP_GATTS_MSG_REGISTER, 0, &desc);
}

int fp_gatt_unenroll(void)
{
    /* Unregister descriptor (gate 2): the handle sits at +1. */
    uint8_t desc[3];
    desc[0] = 0;
    desc[1] = (uint8_t)(FP_HANDLE_BASE & 0xFF);
    desc[2] = (uint8_t)(FP_HANDLE_BASE >> 8);
    return (int)fw_gatts_message(FP_GATTS_MSG_UNREGISTER, 0, desc);
}

/* ---- formed-list node (gate 2b surface) ------------------------------
 * The walker in bt_gatts_service_get_attribute_value consumes a
 * 0-terminated array of node pointers. Node layout (pinned from
 * the converted handler, RESULTS-KX item 1): +0 u16 start handle,
 * +2 u16 end handle, +4 u32 attribute count, +8 u32 pointer to an
 * array of attribute-record pointers indexed by (handle - start).
 * Record layout: +0 u32 type-descriptor pointer (the thumb-bit
 * form, as stock records store it), +5 u8 value length for the
 * declaration types, +8 value bytes. The walker serialises a
 * 4-byte header {handle, descriptor UUID word} plus the value for
 * the ten 16-bit declaration/descriptor types it matches by
 * 16-byte memcmp against its ladder, and SKIPS any record whose
 * descriptor matches none of the ten - which is every stock value
 * attribute and every FP value attribute below. */
#define FP_FORM_NODE_HDR   12u
#define FP_FORM_RECORD     28u

static void fp_wr16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

static void fp_wr32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

/* Module-built value-attribute descriptors, in the stock 16-byte
 * layout (the walker's memcmp reads all 16 bytes); the UUID word
 * carries the characteristic's 128-bit suffix, which matches none
 * of the ladder's ten 16-bit types, so the walker skips these
 * records - the same treatment stock value attributes get. */
#define FP_VALUE_DESC(suffix) { \
    0x00, 0xFB, 0x34, 0x9B, 0x5F, 0x80, 0x00, 0x00, \
    0x80, 0x00, 0x10, 0x00, 0x00, \
    (uint8_t)(suffix), (uint8_t)((suffix) >> 8), 0x00 }
static const uint8_t fp_desc_model_id[16] =
    FP_VALUE_DESC(FP_UUID_MODEL_ID);
static const uint8_t fp_desc_key_pairing[16] =
    FP_VALUE_DESC(FP_UUID_KEY_PAIRING);
static const uint8_t fp_desc_passkey[16] =
    FP_VALUE_DESC(FP_UUID_PASSKEY);
static const uint8_t fp_desc_account_key[16] =
    FP_VALUE_DESC(FP_UUID_ACCOUNT_KEY);

static const uint8_t *fp_value_desc(uint16_t suffix)
{
    switch (suffix) {
    case FP_UUID_MODEL_ID:    return fp_desc_model_id;
    case FP_UUID_KEY_PAIRING: return fp_desc_key_pairing;
    case FP_UUID_PASSKEY:     return fp_desc_passkey;
    default:                  return fp_desc_account_key;
    }
}

/* The 128-bit characteristic UUID in ATT wire order
 * (little-endian serialisation of FE2Cxxxx-8366-4814-8EB0-
 * 01DE32100BEA with the suffix in the xxxx position). */
static void fp_uuid128_le(uint16_t suffix, uint8_t out[16])
{
    static const uint8_t base[16] = {
        0xEA, 0x0B, 0x10, 0x32, 0xDE, 0x01, 0xB0, 0x8E,
        0x14, 0x48, 0x66, 0x83, 0x00, 0x00, 0x2C, 0xFE
    };
    fp_memcpy(out, base, 16);
    out[12] = (uint8_t)suffix;
    out[13] = (uint8_t)(suffix >> 8);
}

void *fp_gatt_form_node(void *storage, uint32_t storage_len)
{
    if (storage == NULL || storage_len < FP_FORM_STORAGE_BYTES)
        return NULL;
    uint8_t *node = (uint8_t *)storage;
    uint8_t *ptrs = node + FP_FORM_NODE_HDR;
    uint8_t *records = ptrs + FP_HANDLE_COUNT * 4u;

    fp_wr16(node + 0, FP_HANDLE_BASE);
    fp_wr16(node + 2, (uint16_t)(FP_HANDLE_BASE + FP_HANDLE_COUNT - 1u));
    fp_wr32(node + 4, FP_HANDLE_COUNT);
    fp_wr32(node + 8, (uint32_t)(uintptr_t)ptrs);

    for (uint32_t i = 0; i < FP_HANDLE_COUNT; i++) {
        uint8_t *rec = records + i * FP_FORM_RECORD;
        const fp_attr_def_t *a = &fp_attrs[i];
        fp_memset(rec, 0, FP_FORM_RECORD);
        fp_wr32(ptrs + i * 4u, (uint32_t)(uintptr_t)rec);
        if (a->uuid_suffix == 0x2800) {
            /* Service declaration: stock 0x2800 descriptor,
             * 2-byte value = the 0xFE2C service UUID. */
            fp_wr32(rec + 0, FP_ADDR_DESC_SERVICE_DECL);
            rec[5] = 2;
            fp_wr16(rec + 8, 0xFE2Cu);
        } else if (a->uuid_suffix == 0x2803) {
            /* Characteristic declaration: stock 0x2803
             * descriptor, 19-byte value = properties + value
             * handle + the 128-bit UUID of the next table row. */
            const fp_attr_def_t *v = &fp_attrs[i + 1];
            fp_wr32(rec + 0, FP_ADDR_DESC_CHAR_DECL);
            rec[5] = 0x13;
            rec[8] = v->properties;
            fp_wr16(rec + 9, v->handle);
            fp_uuid128_le(v->uuid_suffix, rec + 11);
        } else {
            /* Value attribute: module-built descriptor; the
             * walker skips it (see the layout note above). */
            fp_wr32(rec + 0,
                    (uint32_t)(uintptr_t)fp_value_desc(a->uuid_suffix));
        }
    }
    return node;
}

/* ---- advertising-set acquire (gate 1b surface) -----------------------
 * The allocator's argument blocks, module-owned constants: a
 * 6-byte field block, the mandatory non-null config-A pointer,
 * and the interval/params structs whose first u16 the allocator
 * bounds against the GAP maximum. Their on-air meaning belongs
 * to the advertising-content wiring; the acquire contract proven
 * in gate 1b is the precondition discipline below. */
static const uint8_t fp_adv_params6[6] = { 0, 0, 0, 0, 0, 0 };
static const uint8_t fp_adv_cfg_a[16] = { 0 };
static const uint16_t fp_adv_interval[2] = { 0x0020u, 0 };
static const uint16_t fp_adv_params[2] = { 0x0010u, 0 };

int fp_adv_acquire(void)
{
    /* One-request-at-a-time (RESULTS-JZ gate 1): if a GAP
     * request is already in flight, the allocator would refuse
     * with 0x03FFFFF4 - the module reports busy WITHOUT entering
     * it, so the refusal is the module's own contract and the
     * allocator's state is untouched (gate 1b proves both). */
    const volatile uint32_t *pending = (const volatile uint32_t *)
        (uintptr_t)(FP_ADDR_GAP_CTX + FP_GAP_PENDING_OFFSET);
    if (*pending != 0)
        return FP_ADV_BUSY;
    return (int)fw_adv_allocate_set(FP_ADV_HANDLE, 0, 0,
                                    fp_adv_params6, fp_adv_cfg_a,
                                    fp_adv_interval, fp_adv_params);
}

/* ---- Key-based Pairing ------------------------------------------------ */

static int fp_address_accepted(const uint8_t field[6])
{
    return fp_memcmp(field, fp_state.own_ble_addr, 6) == 0 ||
           fp_memcmp(field, fp_state.own_public_addr, 6) == 0;
}

static uint16_t fp_emit_pairing_response(const uint8_t *plain,
                                         uint8_t *rsp)
{
    uint8_t raw[16];
    raw[0] = (plain[1] & FP_FLAG_SEEKER_SUPPORTS_BLE)
                 ? FP_MSG_KEY_PAIRING_RESPONSE_EXT
                 : FP_MSG_KEY_PAIRING_RESPONSE;
    int i = 1;
    if (raw[0] == FP_MSG_KEY_PAIRING_RESPONSE_EXT) {
        raw[i++] = 0; /* extended-response flags */
        raw[i++] = 1; /* one provider address */
    }
    fp_memcpy(raw + i, fp_state.own_public_addr, 6);
    i += 6;
    for (; i < 16; i++)
        fp_random(raw + i, 1);
    fp_aes_ecb_encrypt(fp_state.session_key, raw, rsp);
    fp_secure_zero(raw, sizeof(raw));
    return 16;
}

static uint16_t fp_accept_request(const uint8_t *cipher,
                                  const uint8_t *plain, uint8_t *rsp)
{
    /* INVARIANT (replay rejection, plan 1.3): an encrypted block
     * identical to any of the last four accepted requests, or a
     * fresh block reusing any of their salts, is rejected. The
     * SDK leaves this as a TODO; the plan requires it. */
    for (int i = 0; i < fp_state.replay_count; i++) {
        if (fp_memcmp(cipher, fp_state.last_requests[i], 16) == 0 ||
            fp_memcmp(plain + 14, fp_state.last_salts[i], 2) == 0) {
            fp_note_failure();
            return 0;
        }
    }
    fp_memcpy(fp_state.last_requests[fp_state.replay_next], cipher, 16);
    fp_memcpy(fp_state.last_salts[fp_state.replay_next], plain + 14, 2);
    fp_state.replay_next = (fp_state.replay_next + 1) % 4;
    if (fp_state.replay_count < 4)
        fp_state.replay_count++;
    fp_state.bonding_required = (plain[1] & FP_FLAG_INITIATE_PAIRING) != 0;
    fp_state.session_state = FP_SESSION_KEY_ESTABLISHED;
    fp_state.fail_count = 0;
    return fp_emit_pairing_response(plain, rsp);
}

uint16_t fp_handle_key_pairing(const uint8_t *req, uint16_t len,
                               uint8_t *rsp)
{
    uint8_t plain[16];

    if (!fp_is_enabled() || fp_state.locked_out)
        return 0;

    if (len == 16 + 64) {
        /* Case 1 (ECDH). INVARIANT (pairing-mode predicate, plan
         * 1.3 - the WhisperPair class): the ECDH path is accepted
         * only in pairing mode. The SDK accepts it whenever the
         * request decrypts; the plan is stricter and wins. */
        if (!fp_state.pairing_mode || !fp_has_identity())
            return 0;
        uint8_t key[16];
        if (fp_create_session_key(req + 16, key) != 0)
            return 0;
        fp_aes_ecb_decrypt(key, req, plain);
        if (plain[0] != FP_MSG_KEY_PAIRING_REQUEST ||
            !fp_address_accepted(plain + 2)) {
            /* A Seeker without the real anti-spoofing public key
             * derives a different K; its address field decrypts
             * to noise and a correct provider stays silent. */
            fp_secure_zero(key, sizeof(key));
            fp_note_failure();
            return 0;
        }
        fp_memcpy(fp_state.session_key, key, 16);
        fp_secure_zero(key, sizeof(key));
        return fp_accept_request(req, plain, rsp);
    }

    if (len == 16) {
        /* Case 2: try the temporary key, then each stored account
         * key, as K. No pairing mode required - this is the
         * subsequent-pairing path. A match also proves the type
         * byte and the address field. */
        if (fp_state.have_temp_key) {
            fp_aes_ecb_decrypt(fp_state.temp_key, req, plain);
            if (plain[0] == FP_MSG_KEY_PAIRING_REQUEST &&
                fp_address_accepted(plain + 2)) {
                fp_memcpy(fp_state.session_key, fp_state.temp_key, 16);
                return fp_accept_request(req, plain, rsp);
            }
        }
        for (int i = 0; i < (int)FP_ACCOUNT_KEY_MAX; i++) {
            if (!fp_state.nv.keys[i].valid)
                continue;
            fp_aes_ecb_decrypt(fp_state.nv.keys[i].key, req, plain);
            if (plain[0] == FP_MSG_KEY_PAIRING_REQUEST &&
                fp_address_accepted(plain + 2)) {
                fp_memcpy(fp_state.session_key,
                          fp_state.nv.keys[i].key, 16);
                fp_key_touch(i);
                fp_save_nv();
                return fp_accept_request(req, plain, rsp);
            }
        }
        fp_note_failure();
        return 0;
    }

    return 0;
}

/* ---- Passkey ----------------------------------------------------------- */

void fp_set_local_passkey(uint32_t passkey)
{
    fp_state.local_passkey = passkey & 0xFFFFFFu;
    fp_state.local_passkey_set = 1;
}

int fp_passkey_verified(void)
{
    return fp_state.local_passkey_set && fp_state.seeker_passkey_set &&
           fp_state.local_passkey == fp_state.seeker_passkey;
}

uint16_t fp_handle_passkey(const uint8_t *req, uint16_t len,
                           uint8_t *rsp)
{
    uint8_t plain[16];
    uint8_t raw[16];

    if (!fp_is_enabled() ||
        fp_state.session_state != FP_SESSION_KEY_ESTABLISHED ||
        len != 16)
        return 0;
    fp_aes_ecb_decrypt(fp_state.session_key, req, plain);
    if (plain[0] != FP_MSG_SEEKER_PASSKEY)
        return 0;
    fp_state.seeker_passkey = ((uint32_t)plain[1] << 16) |
                              ((uint32_t)plain[2] << 8) | plain[3];
    fp_state.seeker_passkey_set = 1;

    /* E4 DEPENDENCY: the provider passkey value originates in the
     * stock BR/EDR SSP flow, whose passkey surface is open
     * evidence (RESULTS-JL E4). Phase 2 mapped the whole GAP auth
     * surface (RESULTS-KX item 5): it carries no passkey-shaped
     * field, so the seam cannot be fed at GAP level and the
     * remaining gap is the controller/LM layer below the GAP auth
     * dispatcher, for the E4 HCI capture to settle.
     * fp_set_local_passkey is the seam; until it is fed, the
     * emitted block carries 0 and fp_passkey_verified() stays 0
     * (fail closed), and the BR/EDR layer remains the comparison
     * of record. */
    raw[0] = FP_MSG_PROVIDER_PASSKEY;
    raw[1] = (uint8_t)(fp_state.local_passkey >> 16);
    raw[2] = (uint8_t)(fp_state.local_passkey >> 8);
    raw[3] = (uint8_t)fp_state.local_passkey;
    for (int i = 4; i < 16; i++)
        fp_random(raw + i, 1);
    fp_aes_ecb_encrypt(fp_state.session_key, raw, rsp);
    fp_secure_zero(raw, sizeof(raw));
    fp_state.session_state = FP_SESSION_PASSKEY_OK;
    return 16;
}

/* ---- Account Key -------------------------------------------------------- */

int fp_handle_account_key(const uint8_t *req, uint16_t len)
{
    uint8_t plain[16];

    if (!fp_is_enabled() || len != 16)
        return -1;
    /* INVARIANT (passkey-gated account-key writes, plan 1.3): on
     * a bonding-required flow the write is accepted only after
     * the passkey step completed. A write in any other state is
     * rejected, never parked. */
    if (fp_state.session_state == FP_SESSION_KEY_ESTABLISHED &&
        fp_state.bonding_required)
        return -1;
    if (fp_state.session_state != FP_SESSION_KEY_ESTABLISHED &&
        fp_state.session_state != FP_SESSION_PASSKEY_OK)
        return -1;
    fp_aes_ecb_decrypt(fp_state.session_key, req, plain);
    if (plain[0] == FP_MSG_TEMPORARY_KEY) {
        /* Temporary session key: used for the filter and Case 2
         * while held in RAM, never stored. */
        fp_memcpy(fp_state.temp_key, plain, 16);
        fp_state.have_temp_key = 1;
        fp_secure_zero(plain, sizeof(plain));
        fp_state.session_state = FP_SESSION_DONE;
        fp_secure_zero(fp_state.session_key, sizeof(fp_state.session_key));
        return 0;
    }
    if (plain[0] != FP_MSG_ACCOUNT_KEY) {
        fp_secure_zero(plain, sizeof(plain));
        return -1;
    }
    /* The stored account key IS the decrypted block, type byte
     * included (SDK construction; the filter hashes it whole). */
    fp_key_insert(plain);
    fp_save_nv();
    fp_rotate_filter_salt();
    fp_secure_zero(plain, sizeof(plain));
    fp_state.session_state = FP_SESSION_DONE;
    /* K is never reused after the pairing completes (plan 1.3). */
    fp_secure_zero(fp_state.session_key, sizeof(fp_state.session_key));
    return 0;
}

/* ---- Additional Data (personalized name) -------------------------------- */

int fp_handle_additional_data(const uint8_t *req, uint16_t len)
{
    /* Wire: [8 truncated HMAC][8 nonce][AES-CTR payload], payload
     * = [data id][name bytes]. Length bounds: 16 + 1 + 1 .. 16 + 1
     * + FP_NAME_MAX. */
    if (!fp_is_enabled() || len < 18 ||
        len > (uint16_t)(16 + 1 + FP_NAME_MAX))
        return -1;
    if (fp_state.session_state != FP_SESSION_KEY_ESTABLISHED &&
        fp_state.session_state != FP_SESSION_PASSKEY_OK &&
        fp_state.session_state != FP_SESSION_DONE)
        return -1;

    uint8_t work[16 + 1 + FP_NAME_MAX];
    uint8_t mac[32];
    const uint8_t *try_keys[1 + FP_ACCOUNT_KEY_MAX];
    int n_try = 0;
    if (fp_state.session_state != FP_SESSION_DONE)
        try_keys[n_try++] = fp_state.session_key;
    for (int i = 0; i < (int)FP_ACCOUNT_KEY_MAX; i++)
        if (fp_state.nv.keys[i].valid)
            try_keys[n_try++] = fp_state.nv.keys[i].key;

    for (int t = 0; t < n_try; t++) {
        if (fp_hmac_sha256(try_keys[t], 16, req + 8, len - 8, mac) != 0)
            continue;
        if (fp_memcmp(mac, req, 8) != 0)
            continue;
        fp_memcpy(work, req, len);
        fp_aes_ctr_crypt(work + 8, len - 8, try_keys[t]);
        if (work[16] != FP_DATA_ID_PERSONALIZED_NAME) {
            fp_secure_zero(work, sizeof(work));
            return -1;
        }
        uint16_t name_len = (uint16_t)(len - 17);
        fp_memcpy(fp_state.nv.name, work + 17, name_len);
        fp_state.nv.name_len = (uint8_t)name_len;
        fp_save_nv();
        fp_secure_zero(work, sizeof(work));
        fp_secure_zero(mac, sizeof(mac));
        return 0;
    }
    return -1;
}
