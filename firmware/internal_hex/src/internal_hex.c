/**
 * @file
 * @brief Internal HEX files embedded in the firmware image.
 * @internal
 *
 * @copyright (C) 2026 Melexis N.V.
 *
 * Melexis N.V. is supplying this code for use with Melexis N.V. processor based microcontrollers only.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS".  NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY,
 * INCLUDING, BUT NOT LIMITED TO, IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE.  MELEXIS N.V. SHALL NOT IN ANY CIRCUMSTANCES,
 * BE LIABLE FOR SPECIAL, INCIDENTAL, OR CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 *
 * @endinternal
 *
 * @details Access to the Intel-HEX files which were embedded at build time.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "intelhex.h"

#include "internal_hex.h"

/* embedded from internal_hex/slot<N>.hex (EMBED_TXTFILES adds a null terminator) */
#ifdef MCM_INTERNAL_HEX_SLOT1
extern const char internal_hex_slot1[] asm("_binary_slot1_hex_start");
#define INTERNAL_HEX_DATA1 internal_hex_slot1
#else
#define INTERNAL_HEX_DATA1 NULL
#define MCM_INTERNAL_HEX_LABEL1 ""
#endif

#ifdef MCM_INTERNAL_HEX_SLOT2
extern const char internal_hex_slot2[] asm("_binary_slot2_hex_start");
#define INTERNAL_HEX_DATA2 internal_hex_slot2
#else
#define INTERNAL_HEX_DATA2 NULL
#define MCM_INTERNAL_HEX_LABEL2 ""
#endif

#ifdef MCM_INTERNAL_HEX_SLOT3
extern const char internal_hex_slot3[] asm("_binary_slot3_hex_start");
#define INTERNAL_HEX_DATA3 internal_hex_slot3
#else
#define INTERNAL_HEX_DATA3 NULL
#define MCM_INTERNAL_HEX_LABEL3 ""
#endif

#ifdef MCM_INTERNAL_HEX_SLOT4
extern const char internal_hex_slot4[] asm("_binary_slot4_hex_start");
#define INTERNAL_HEX_DATA4 internal_hex_slot4
#else
#define INTERNAL_HEX_DATA4 NULL
#define MCM_INTERNAL_HEX_LABEL4 ""
#endif

#ifdef MCM_INTERNAL_HEX_SLOT5
extern const char internal_hex_slot5[] asm("_binary_slot5_hex_start");
#define INTERNAL_HEX_DATA5 internal_hex_slot5
#else
#define INTERNAL_HEX_DATA5 NULL
#define MCM_INTERNAL_HEX_LABEL5 ""
#endif

typedef struct internal_hex_slot_s {
    const char * data;      /**< null terminated Intel-HEX file, NULL if the slot is empty */
    const char * label;     /**< null terminated label */
} internal_hex_slot_t;

static const internal_hex_slot_t internal_hex_slots[INTERNAL_HEX_MAX_SLOTS] = {
    { INTERNAL_HEX_DATA1, MCM_INTERNAL_HEX_LABEL1 },
    { INTERNAL_HEX_DATA2, MCM_INTERNAL_HEX_LABEL2 },
    { INTERNAL_HEX_DATA3, MCM_INTERNAL_HEX_LABEL3 },
    { INTERNAL_HEX_DATA4, MCM_INTERNAL_HEX_LABEL4 },
    { INTERNAL_HEX_DATA5, MCM_INTERNAL_HEX_LABEL5 },
};

/* an Intel-HEX record holds at most 255 data bytes: 11 + 2 * 255 characters */
#define INTERNAL_HEX_MAX_LINE 528u

static const internal_hex_slot_t * internal_hex_get_slot(uint8_t slot) {
    const internal_hex_slot_t * retval = NULL;
    if ((slot >= 1u) && (slot <= INTERNAL_HEX_MAX_SLOTS) && (internal_hex_slots[slot - 1u].data != NULL)) {
        retval = &internal_hex_slots[slot - 1u];
    }
    return retval;
}

bool internal_hex_available(uint8_t slot) {
    return internal_hex_get_slot(slot) != NULL;
}

bool internal_hex_any_available(void) {
    bool retval = false;
    for (uint8_t slot = 1u; slot <= INTERNAL_HEX_MAX_SLOTS; slot++) {
        retval = retval || internal_hex_available(slot);
    }
    return retval;
}

const char * internal_hex_label(uint8_t slot) {
    const internal_hex_slot_t * entry = internal_hex_get_slot(slot);
    return (entry != NULL) ? entry->label : "";
}

ihexContainer_t * internal_hex_load(uint8_t slot) {
    ihexContainer_t * first_container = NULL;
    const internal_hex_slot_t * entry = internal_hex_get_slot(slot);

    if (entry != NULL) {
        /* the embedded file is located in read-only flash and intelhex_readLine() may modify its
         * input, so every line is parsed from a small RAM copy; callers hold the bootloader
         * interface of the bus manager, so the static buffer is not used concurrently */
        static char line[INTERNAL_HEX_MAX_LINE + 1u];
        ihexContainer_t * prev_container = NULL;
        uint32_t extended_address = 0u;
        bool ok = true;
        const char * pos = entry->data;

        while ((*pos != '\0') && ok) {
            size_t len = strcspn(pos, "\r\n");
            if (len > INTERNAL_HEX_MAX_LINE) {
                ok = false;
            } else if (len > 0u) {
                memcpy(line, pos, len);
                line[len] = '\0';
                ihexContainer_t * container = NULL;
                if (intelhex_readLine(line, &extended_address, &container) == true) {
                    if (container != NULL) {
                        container->prev = prev_container;
                        if (prev_container != NULL) {
                            prev_container->next = container;
                        } else {
                            first_container = container;
                        }
                        prev_container = container;
                    }
                } else {
                    ok = false;
                }
            }
            pos += len;
            pos += strspn(pos, "\r\n");
        }

        if (!ok) {
            intelhex_free(first_container);
            first_container = NULL;
        }
    }

    return first_container;
}
