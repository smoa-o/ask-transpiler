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

add_executable(${cfgtar_app} cli.c)
set_prop("${cfgtar_app}" ${cfgcmk_app_cstd} ${cfgcmk_app_csyn} ${cfgcmk_app_cext} ${cfgcmk_app_optm})
target_link_libraries(${cfgtar_app} PRIVATE ${cfgtari_this})
target_compile_options(${cfgtari_this} PRIVATE -UNDEBUG)
target_include_directories(${cfgtar_app} PRIVATE
	${CMAKE_SOURCE_DIR}/${cfgdiri}
)
