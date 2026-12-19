#ifndef INCLUDE_ASKT_SOURCE_LOCATION_H
#define INCLUDE_ASKT_SOURCE_LOCATION_H

struct askt_source_location {
	const char* function;
	const char* filename;
	unsigned int line;
};

#define askt_current_source_location() \
	(struct askt_source_location) {__func__, __FILE__, __LINE__}

#endif
