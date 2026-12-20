// implementation
#include "askt/cntr/string/builder.h"
#include "askt/macros.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>

struct askt_strbld {
	char* base;
	size_t length, capacity;
};

static bool _askt_strbld_grow(askt_strbld_t* self, size_t minimum) {
	auto capacity = self->capacity;
	
	auto newcapacity = capacity;
	while (newcapacity < minimum)
		newcapacity += newcapacity/2;
	++newcapacity;
	
	char* newbase = realloc(self->base, newcapacity);
	if (!newbase) return false;
	self->base = newbase;

	self->capacity = newcapacity;
	return true;
}

bool askt_strbld_create(askt_strbld_t* self, size_t capacity) {
	memset(self, 0, sizeof *self);
	if (!capacity) return true;

	self->base = malloc(capacity);
	if (!self->base) return false;

	self->capacity = capacity;
	return true;
}

void askt_strbld_delete(askt_strbld_t* self) {
	free(self->base);
	ASKT_WHEN_DEBUG(memset(self, 0, sizeof *self));
}

void askt_strbld_clear(askt_strbld_t* self) {
	askt_strbld_delete(self);
	askt_strbld_create(self, 0);
}

bool askt_strbld_push_n(askt_strbld_t* self, const char* str, size_t n) {
	if (self->length - n -1 >= self->capacity
		&& !_askt_strbld_grow(self, n))
		return false;

	memcpy(self->base + self->length, str, n);
	self->length += n;
	return true;
}

bool askt_strbld_push(askt_strbld_t* self, const char* str) {
	return askt_strbld_push_n(self, str, strlen(str));
}

bool askt_strbld_format(askt_strbld_t* self, const char* fmt, ...) {
	va_list args;
	
	va_start(args, fmt);
	auto needed = (size_t)vsnprintf(NULL, 0, fmt, args);
	va_end(args);

	va_start(args, fmt);
	char* formatted = malloc(needed + 1
	);
	ASKT_WHEN_DEBUG(if ASKT_LPAREN)
	vsnprintf(formatted, needed, fmt, args)
	ASKT_WHEN_DEBUG(< 0 ASKT_RPAREN return false);
	va_end(args);

	return askt_strbld_push(self, formatted);
}

char* askt_strbld_copy_to(const askt_strbld_t* self) {
	return strdup(self->base);
}

int askt_strbld_to_buffer(const askt_strbld_t* self, char* output, size_t n) {
	return snprintf(output, (size_t)n, "%s", self->base);
}

ASKT_INLINE size_t askt_strbld_length(const askt_strbld_t* self) {
	return self->length;
}

ASKT_INLINE size_t askt_strbld_capacity(const askt_strbld_t* self) {
	return self->capacity;
}
