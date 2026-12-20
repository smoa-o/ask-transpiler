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

// implementation
#include "askt/arena.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define _askt_bump_alignup(p, a) \
	((((uintptr_t)(p)) + ((a) - 1)) & ~((uintptr_t)(a) - 1))

#define _askt_chunk_data(c) ((void*)((char*)(c) + sizeof(askt_bump_chunk_t)))

struct askt_bump_chunk {
	void *cur, *end;
	askt_bump_chunk_t *next;
	size_t cap;
};

struct askt_bump_checkpoint {
	askt_bump_chunk_t *chunk;
	void *cur;
	size_t used, committed, allocations;
};

static askt_bump_chunk_t* _askt_chunk_new(size_t cap) {
	askt_bump_chunk_t *c = (askt_bump_chunk_t*)
		malloc(sizeof(askt_bump_chunk_t) + cap);
	if (!c) return nullptr;
	c->next = nullptr;
	c->cap  = cap;
	c->cur  = _askt_chunk_data(c);
	c->end  = (char*)c->cur + cap;
	return c;
}

bool askt_bump_create(
	askt_bump_allocator_t* self,
	void* buffer,
	size_t size,
	size_t default_chunk_size
) {
	memset(self, 0, sizeof *self);
	if (!default_chunk_size) default_chunk_size = 4096;

	if (buffer && size) {
		askt_bump_chunk_t *c = (askt_bump_chunk_t*)
			malloc(sizeof(askt_bump_chunk_t));
		if (!c) return false;
		c->next = nullptr;
		c->cap  = size;
		c->cur  = buffer;
		c->end  = (char*)buffer + size;

		self->head = self->tail = self->curr = c;
		self->committed = size;
		self->_owns_current = false;
	} else {
		askt_bump_chunk_t *c = _askt_chunk_new(default_chunk_size);
		if (!c) return false;
		self->head = self->tail = self->curr = c;
		self->committed = default_chunk_size;
		self->_owns_current = true;
	}

	self->default_chunk_size = default_chunk_size;
	self->usable = true;
	return true;
}

void askt_bump_delete(askt_bump_allocator_t* self) {
	askt_bump_chunk_t *c = self->head;
	if (!c) goto cleanup;

	if (!self->_owns_current) {
		askt_bump_chunk_t *h = self->head;
		c = h->next;
		free(h);
	}

	while (c) {
		askt_bump_chunk_t *n = c->next;
		free(c);
		c = n;
	}

cleanup:
	memset(self, 0, sizeof *self);
}

void askt_bump_reset(askt_bump_allocator_t* self) {
	askt_bump_chunk_t *c = self->head;

	if (c && !self->_owns_current)
		c->cur = _askt_chunk_data(c);

	c = self->head;
	if (c) {
		if (!self->_owns_current)
			c->cur = (char*)c->end - c->cap;
		else
			c->cur = _askt_chunk_data(c);
		c = c->next;
	}
	for (; c; c = c->next)
		c->cur = _askt_chunk_data(c);

	self->curr = self->head;
	self->used = 0;
	self->allocations = 0;
}

static bool _askt_bump_reserve(askt_bump_allocator_t* self, size_t need, size_t align) {
	askt_bump_chunk_t *c = self->curr;
	if (!c) return false;

	uintptr_t start = _askt_bump_alignup((uintptr_t)c->cur, align);
	uintptr_t end   = start + need;

	if (end <= (uintptr_t)c->end)
		return true;

	size_t cap = self->default_chunk_size;
	if (cap < need) cap = need;

	askt_bump_chunk_t *nc = _askt_chunk_new(cap);
	if (!nc) return false;

	c->next = nc;
	self->tail = nc;
	self->curr = nc;
	self->committed += cap;
	return true;
}

void* askt_bump_alloc(
	askt_bump_allocator_t* self,
	size_t size,
	size_t align
) {
	if (!align) align = sizeof(void*);
	if (!self || !self->usable) return nullptr;

	askt_bump_chunk_t *c = self->curr;
	if (!c) return nullptr;

	uintptr_t start = _askt_bump_alignup((uintptr_t)c->cur, align);
	uintptr_t end   = start + size;

	if (end > (uintptr_t)c->end) {
		if (!_askt_bump_reserve(self, size, align)) return nullptr;
		c = self->curr;
		start = _askt_bump_alignup((uintptr_t)c->cur, align);
		end   = start + size;
	}

	c->cur = (void*)end;

	self->used += size;
	++self->allocations;
	if (self->used > self->peak)
		self->peak = self->used;
	return (void*)start;
}

void* askt_bump_calloc(
	askt_bump_allocator_t* self,
	size_t count,
	size_t size,
	size_t align
) {
	if (!count || !size) return nullptr;
	if (count > SIZE_MAX/size) return nullptr;
	size_t realsize = count * size;

	void* p = askt_bump_alloc(self, realsize, align);
	if (!p) return nullptr;

	memset(p, 0, realsize);
	return p;
}

askt_bump_checkpoint_t askt_bump_checkpoint(askt_bump_allocator_t* self) {
	askt_bump_checkpoint_t cp = {0};
	cp.chunk       = self->curr;
	cp.cur         = self->curr ? self->curr->cur : nullptr;
	cp.used        = self->used;
	cp.committed   = self->committed;
	cp.allocations = self->allocations;
	return cp;
}

void askt_bump_rollback(askt_bump_allocator_t* self, askt_bump_checkpoint_t cp) {
	self->curr = cp.chunk;
	if (self->curr) self->curr->cur = cp.cur;
	self->used = cp.used;
	self->committed = cp.committed;
	self->allocations = cp.allocations;
}
