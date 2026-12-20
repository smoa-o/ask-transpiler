#ifndef INCLUDE_ASKT_CNTR_STRING_BUILDER_H
#define INCLUDE_ASKT_CNTR_STRING_BUILDER_H

#include "askt/macros.h"
#include <stddef.h>

typedef struct askt_strbld askt_strbld_t;

bool askt_strbld_create(askt_strbld_t* self, size_t capacity);
void askt_strbld_delete(askt_strbld_t* self);
void askt_strbld_clear(askt_strbld_t* self);

bool askt_strbld_push(askt_strbld_t* self, const char* str);
bool askt_strbld_format(askt_strbld_t* self, const char* fmt, ...);
bool askt_strbld_push_n(askt_strbld_t* self, const char* str, size_t n);

char* askt_strbld_copy_to(const askt_strbld_t* self);
int askt_strbld_to_buffer(const askt_strbld_t* self, char* output, size_t n);

ASKT_INLINE size_t askt_strbld_length(const askt_strbld_t* self);
ASKT_INLINE size_t askt_strbld_capacity(const askt_strbld_t* self);

#endif
