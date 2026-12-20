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
#ifndef INCLUDE_ASKT_ARENA_H
#define INCLUDE_ASKT_ARENA_H

#include <stddef.h>

typedef struct askt_bump_chunk askt_bump_chunk_t;

typedef struct askt_bump_allocator {
	askt_bump_chunk_t *head, *tail, *curr;
	bool _owns_current;
	size_t default_chunk_size;
	size_t used, committed, peak, allocations;
	bool usable;
} askt_bump_allocator_t;


// Create / Delete / Reset
bool askt_bump_create(
	askt_bump_allocator_t* self,
	void* buffer,
	size_t size,
	size_t default_chunk_size
);

void askt_bump_delete(askt_bump_allocator_t* self);
void askt_bump_reset(askt_bump_allocator_t* self);

// Allocation
void* askt_bump_alloc(
	askt_bump_allocator_t* self,
	size_t size,
	size_t align
);

void* askt_bump_calloc(
	askt_bump_allocator_t* self,
	size_t count,
	size_t size,
	size_t align
);

// checkpoint/rollback => scope-like lifetime
typedef struct askt_bump_checkpoint askt_bump_checkpoint_t;

askt_bump_checkpoint_t askt_bump_checkpoint(askt_bump_allocator_t* self);
void askt_bump_rollback(askt_bump_allocator_t* self, askt_bump_checkpoint_t cp);

#endif
