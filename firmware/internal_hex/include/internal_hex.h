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
 * @details A firmware built with internal_hex/slot<N>.hex contains up to 5 Intel-HEX files. They can be
 * programmed into a slave without sending the file over any interface; their content is never exported.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "intelhex.h"

#ifdef __cplusplus
extern "C" {
#endif

/** maximum number of internal HEX files (slots are numbered 1..INTERNAL_HEX_MAX_SLOTS) */
#define INTERNAL_HEX_MAX_SLOTS 5u

/** maximum label length in characters (without null terminator) */
#define INTERNAL_HEX_MAX_LABEL 80u

/** check whether this firmware contains an internal HEX file in a slot
 *
 * @param[in]  slot  slot number 1..INTERNAL_HEX_MAX_SLOTS.
 * @retval  true  an internal HEX file is available in this slot.
 * @retval  false  otherwise.
 */
bool internal_hex_available(uint8_t slot);

/** check whether this firmware contains any internal HEX file
 *
 * @retval  true  at least one slot holds an internal HEX file.
 * @retval  false  otherwise.
 */
bool internal_hex_any_available(void);

/** get the label of an internal HEX file
 *
 * @param[in]  slot  slot number 1..INTERNAL_HEX_MAX_SLOTS.
 * @returns  null terminated label, empty string when the slot holds no internal HEX file.
 */
const char * internal_hex_label(uint8_t slot);

/** parse an internal HEX file
 *
 * @param[in]  slot  slot number 1..INTERNAL_HEX_MAX_SLOTS.
 * @returns  intelhex object which the caller must release with intelhex_free(),
 *           NULL if the slot holds no internal HEX file or parsing failed.
 */
ihexContainer_t * internal_hex_load(uint8_t slot);

#ifdef __cplusplus
}
#endif
