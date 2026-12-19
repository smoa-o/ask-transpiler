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
#ifndef INCLUDE_ASKT_CNTR_ARRAY_LIST_H
#define INCLUDE_ASKT_CNTR_ARRAY_LIST_H
INCLUDE_ASKT_CNTR_ARRAY_LIST_H

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "askt/macros.h"

#ifdef NDEBUG
#  define _askt_cntr_array_list_define__s2(name)
#else
#  define _askt_cntr_array_list_define__s2(name) \
	name##_init(self)
#endif

#define _askt_cntr_array_list_define__s1(pre) \
	do { if (newcap <= (pre)) { return false; } } while (0)

#define _askt_cntr_array_list_define(type, name, pre) \
	_Static_assert((pre), "'pre' argument shouldn't be zero"); \
	typedef struct name { \
		type* _data; \
		size_t size; \
		size_t capacity; \
		type _svo[(pre) > 0 ? (pre) : 1]; /* Small Vector Optimization */ \
	} name##_t; \
	ASKT_INLINE void name##_init(name##_t* self) { \
		self->_data = nullptr; \
		self->size = 0; \
		self->capacity = (pre); \
		memset(self->_svo, 0, sizeof(self->_svo)); \
	} \
	ASKT_INLINE bool name##_allocate(name##_t* self, size_t newcap) { \
		_askt_cntr_array_list_define__s1(pre); \
		size_t realcap = newcap - (pre) + 1; \
		size_t allocap = realcap * sizeof(type); \
		if (!self->_data) { \
			self->_data = (type*)malloc(allocap); \
			if (!self->_data) return false; \
		} else { \
			type* newdat = (type*)realloc(self->_data, allocap); \
			if (!newdat) return false; \
			self->_data = newdat; \
		} \
		self->capacity = newcap; \
		return true; \
	} \
	ASKT_INLINE bool name##_push(name##_t* self, type value) { \
		if (self->size < (pre)) { \
			self->_svo[self->size++] = value; \
			return true; \
		} \
		if (self->size == self->capacity) \
			if (!name##_allocate(self, self->capacity + self->capacity / 2)) \
				return false; \
		self->_data[self->size++ - (pre)] = value; \
		return true; \
	} \
	static ASKT_INLINE const type* name##_getaddr(const name##_t* self, size_t idx) { \
		if (idx < (pre)) return (type*)self->_svo + idx; \
		return self->_data + (idx - (pre)); \
	} \
	static ASKT_INLINE type* name##_mgetaddr(name##_t* self, size_t idx) { \
		return (type*)name##_getaddr((const name##_t*)self, idx); \
	} \
	ASKT_INLINE type name##_get(const name##_t* self, size_t idx) { \
		return *name##_getaddr(self, idx); \
	} \
	ASKT_INLINE void name##_set(name##_t* self, size_t idx, type val) { \
		*name##_mgetaddr(self, idx) = val; \
	} \
	ASKT_INLINE bool name##_safe(const name##_t* self, size_t idx) { \
		return idx < self->size; \
	} \
	ASKT_INLINE void name##_free(name##_t* self) { \
		free(self->_data); \
		_askt_cntr_array_list_define__s2(name); \
	}

#define _askt_array_list_make__dispatch(_1, _2, func, ...) func
#define _askt_array_list_make__s2(type, pre, ...) \
	_askt_cntr_array_list_define(type, askt_al_##type##_##pre, pre)
#define _askt_array_list_make__s1(type, ...) \
	_askt_cntr_array_list_define(type, askt_al_##type, 1)

#define askt_array_list_make(type, ...) \
	_askt_array_list_make__dispatch(type, __VA_ARGS__, \
		_askt_array_list_make__s1, _askt_array_list_make__s2)(type, __VA_ARGS__)

#endif
