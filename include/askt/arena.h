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
