#include "askt/debug.h"
#include "askt/source_location.h"
#include <stdio.h>
#include <stdarg.h>

void _askt_debug_impl(struct askt_source_location loc, const char* fmt, ...)
	ASKT_ATTR(format(printf, 2, 3))
{
#ifndef NDEBUG
	printf("[%s:%d] ", loc.filename, loc.line);
	va_list args;
	va_start(args, fmt);
	vprintf(fmt, args);
	va_end(args);
	putchar('\n');
#endif
}
