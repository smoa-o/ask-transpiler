#ifndef INCLUDE_ASKT_MACROS_H
#define INCLUDE_ASKT_MACROS_H

#if defined(__GNUC__)
#  define ASKT_ATTR(...) \
	_Pragma("GCC diagnostic push") \
	_Pragma("GCC diagnostic ignored \"-Wpedantic\"") \
	__attribute__((__VA_ARGS__)) \
	_Pragma("GCC diagnostic pop")
#else
#  define ASKT_ATTR(...)
#endif

#endif
