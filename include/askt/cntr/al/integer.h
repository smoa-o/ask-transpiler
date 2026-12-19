/*
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef INCLUDE_ASKT_CNTR_AL_INTEGER_H
#define INCLUDE_ASKT_CNTR_AL_INTEGER_H
INCLUDE_ASKT_CNTR_AL_INTEGER_H

#include "askt/cntr/array_list.h"
#include <stdint.h>

// single
_askt_cntr_array_list_define(char, askt_charlist, 1)
_askt_cntr_array_list_define(bool, askt_boollist, 1)

// signed
_askt_cntr_array_list_define(signed char, askt_scharlist, 1)
_askt_cntr_array_list_define(signed short, askt_shortlist, 1)
_askt_cntr_array_list_define(signed int, askt_intlist, 1)
_askt_cntr_array_list_define(signed long, askt_longlist, 1)
_askt_cntr_array_list_define(signed long long, askt_llonglist, 1)

// unsigned
_askt_cntr_array_list_define(unsigned char, askt_ucharlist, 1)
_askt_cntr_array_list_define(unsigned short, askt_ushortlist, 1)
_askt_cntr_array_list_define(unsigned int, askt_uintlist, 1)
_askt_cntr_array_list_define(unsigned long, askt_ulonglist, 1)
_askt_cntr_array_list_define(unsigned long long, askt_ullonglist, 1)

// least
_askt_cntr_array_list_define(int_least8_t, askt_lxcharlist, 1)
_askt_cntr_array_list_define(int_least16_t, askt_lxshortlist, 1)
_askt_cntr_array_list_define(int_least32_t, askt_lxintlist, 1)
_askt_cntr_array_list_define(int_least64_t, askt_lxllonglist, 1)
_askt_cntr_array_list_define(uint_least8_t, askt_lxucharlist, 1)
_askt_cntr_array_list_define(uint_least16_t, askt_lxushortlist, 1)
_askt_cntr_array_list_define(uint_least32_t, askt_lxuintlist, 1)
_askt_cntr_array_list_define(uint_least64_t, askt_lxullonglist, 1)

// fast
_askt_cntr_array_list_define(int_fast8_t, askt_fxcharlist, 1)
_askt_cntr_array_list_define(int_fast16_t, askt_fxshortlist, 1)
_askt_cntr_array_list_define(int_fast32_t, askt_fxintlist, 1)
_askt_cntr_array_list_define(int_fast64_t, askt_fxllonglist, 1)
_askt_cntr_array_list_define(uint_fast8_t, askt_fxucharlist, 1)
_askt_cntr_array_list_define(uint_fast16_t, askt_fxushortlist, 1)
_askt_cntr_array_list_define(uint_fast32_t, askt_fxuintlist, 1)
_askt_cntr_array_list_define(uint_fast64_t, askt_fxullonglist, 1)

// max
_askt_cntr_array_list_define(intmax_t, askt_imaxlist, 1)
_askt_cntr_array_list_define(uintmax_t, askt_umaxlist, 1)

#endif
