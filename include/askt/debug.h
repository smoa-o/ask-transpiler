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
#ifndef INCLUDE_ASKT_DEBUG_H
#define INCLUDE_ASKT_DEBUG_H
INCLUDE_ASKT_DEBUG_H

#include "askt/source_location.h"
#include "askt/macros.h"

void _askt_debug_impl(struct askt_source_location loc, const char* fmt, ...)
	ASKT_ATTR(format(printf, 2, 3));

#define askt_debug(fmt, ...) _askt_debug_impl( \
	askt_current_source_location(), fmt __VA_OPT__(,) __VA_ARGS__)

#endif
