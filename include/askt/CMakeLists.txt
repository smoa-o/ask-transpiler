#[[
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
]]
add_library(${cfgtari_this} SHARED debug.c)
target_compile_options(${cfgtari_this} PRIVATE -UNDEBUG)
set_prop("${cfgtari_this}" ${cfgcmki_this_cstd} ${cfgcmki_this_csyn} ${cfgcmki_this_cext} ${cfgcmki_this_optm})
target_include_directories(${cfgtari_this} PRIVATE
	${CMAKE_SOURCE_DIR}/${cfgdiri}
)
