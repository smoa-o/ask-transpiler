// implemnetation
#include "askt/cntr/string/view.h"
#include "askt/macros.h"
#include <stddef.h>

#include <string.h>
#include <stdio.h>

void askt_strview_set(askt_strview_t* self, const char* ptr, size_t n) {
	self->ptr = ptr;
	self->len = n;
}

void askt_strview_clear(askt_strview_t* self) {
	askt_strview_set(self, nullptr, 0);
}

char* askt_strview_copy_to(const askt_strview_t* self) {
	return strndup(self->ptr, self->len);
}

bool askt_strview_to_buffer(const askt_strview_t* self, char* ptr, size_t n) {
	for (typeof(n) i = 0; i < n; ++i) {
		if (n <= i) return false;
		if (snprintf(ptr + i, n - i, "%c", self->ptr[i]) < 0)
			return false;
	}
	return true;
}

char askt_strview_front(const askt_strview_t* self) {
	return self->ptr[0];
}

char askt_strview_back(const askt_strview_t* self) {
	return self->ptr[self->len - 1];
}

char askt_strview_at(const askt_strview_t* self, size_t n) {
	return self->ptr[n];
}

char askt_strview_at_b(const askt_strview_t* self, ptrdiff_t n) {
	return self->ptr[n < 0 ? self->len - (size_t)n : (size_t)n];
}

bool askt_strview_remove_pre(askt_strview_t* self, size_t n) {
	if (n > self->len) return false;
	
	self->ptr += n;
	return true;
}

bool askt_strview_remove_suf(askt_strview_t* self, size_t n) {
	if (n > self->len) return false;
	
	self->len -= n;
	return true;
}

bool askt_strview_remove_sub(askt_strview_t* self, size_t pre, size_t suf) {
	if (!askt_strview_remove_pre(self, pre)) return false;
	if (!askt_strview_remove_suf(self, suf)) return false;
	return true;
}

ASKT_INLINE bool askt_strview_empty(const askt_strview_t* self) {
	return self->len == 0;
}

ASKT_INLINE size_t askt_strview_length(const askt_strview_t* self) {
	return self->len;
}
