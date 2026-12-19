#ifndef INCLUDE_ASKT_DEBUG_H
#define INCLUDE_ASKT_DEBUG_H

#include "askt/source_location.h"
#include "askt/macros.h"

void _askt_debug_impl(struct askt_source_location loc, const char* fmt, ...)
	ASKT_ATTR(format(printf, 2, 3));

#define askt_debug(fmt, ...) _askt_debug_impl( \
	askt_current_source_location(), fmt __VA_OPT__(,) __VA_ARGS__)

#endif
