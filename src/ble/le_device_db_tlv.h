/*
 * Copyright (C) 2014 BlueKitchen GmbH
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the copyright holders nor the names of
 *    contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 * 4. Any redistribution, use, or modification is done solely for
 *    personal benefit and not for any commercial purpose or for
 *    monetary gain.
 *
 * THIS SOFTWARE IS PROVIDED BY BLUEKITCHEN GMBH AND CONTRIBUTORS
 * ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL BLUEKITCHEN
 * GMBH OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
 * THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * Please inquire about commercial licensing options at 
 * contact@bluekitchen-gmbh.com
 *
 */

/**
 * @title Device Database TLV
 * 
 * @TLV 'BTD' x
 */

#ifndef LE_DEVICE_DB_TLV_H
#define LE_DEVICE_DB_TLV_H

#include "btstack_util.h"
#include "btstack_tlv.h"

#if defined __cplusplus
extern "C" {
#endif

/* API_START */

/**
 * @brief configure le device db for use with btstack tlv instance
 * @param btstack_tlv_impl to use
 * @param btstack_tlv_context
 */

void le_device_db_tlv_configure(const btstack_tlv_t * btstack_tlv_impl, void * btstack_tlv_context);

/**
 * @brief decides whether a stored entry is visible, e.g. to keep the bonds made under different local identities apart
 * @param index of the entry
 * @param addr_type and addr of the entry
 * @return false to hide it: btstack sees it as absent, but it keeps its slot and isn't overwritten unless evicted
 */
typedef bool (*le_device_db_tlv_filter_t)(int index, int addr_type, const bd_addr_t addr);

/**
 * @brief set the filter (NULL shows everything) and re-evaluate every entry
 */
void le_device_db_tlv_set_filter(le_device_db_tlv_filter_t filter);

/**
 * @brief re-evaluate every entry against the filter, after what it depends on changed
 */
void le_device_db_tlv_refresh(void);

/* API_END */

#if defined __cplusplus
}
#endif

#endif // LE_DEVICE_DB_TLV_H
