#ifndef INCLUDE_ASKT_CNTR_STRING_VIEW_H
#define INCLUDE_ASKT_CNTR_STRING_VIEW_H

#include "askt/macros.h"
#include <stddef.h>

typedef struct askt_strview {
	const char* ptr;
	size_t len;
} askt_strview_t;

void askt_strview_set(askt_strview_t* self, const char* ptr, size_t n);
void askt_strview_clear(askt_strview_t* self);

char* askt_strview_copy_to(const askt_strview_t* self);
bool askt_strview_to_buffer(const askt_strview_t* self, char* ptr, size_t n);

char askt_strview_front(const askt_strview_t* self);
char askt_strview_back(const askt_strview_t* self);
char askt_strview_at(const askt_strview_t* self, size_t n);
char askt_strview_at_b(const askt_strview_t* self, ptrdiff_t n);

bool askt_strview_remove_pre(askt_strview_t* self, size_t n);
bool askt_strview_remove_suf(askt_strview_t* self, size_t n);
bool askt_strview_remove_sub(askt_strview_t* self, size_t pre, size_t suf);

ASKT_INLINE bool askt_strview_empty(const askt_strview_t* self);
ASKT_INLINE size_t askt_strview_length(const askt_strview_t* self);

#endif
