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
cmake_minimum_required(VERSION 3.28)

set(ASKT_CONFIG_FILE "config.json" CACHE STRING "askt config file path")


function(set_std target cstd csyn cext)
	set_target_properties(${target} PROPERTIES
		C_STANDARD ${cstd}
		C_STANDARD_REQUIRED ${csyn}
		C_EXTENSIONS ${cext}
	)
endfunction()

function(json_read ctnt)
	set(args ${ARGN})
	list(GET args -1 type)
	list(GET args -2 out)
	list(REMOVE_AT args -1)
	list(REMOVE_AT args -1)

	string(JSON val GET "${ctnt}" ${args})
	
	if("${type}" STREQUAL "BOOL")
		if ("${val}" STREQUAL "true")
			set(${val} ON)
		elseif("${val}" STREQUAL "false")
			set(${val} OFF)
		endif()
	endif()

	set(${out} ${val} PARENT_SCOPE)
endfunction()

file(READ ${ASKT_CONFIG_FILE} cfgctnt)

json_read("${cfgctnt}" "basic" "status" cfg_status STR)

json_read("${cfgctnt}" "project" "name" cfg_name STR)
json_read("${cfgctnt}" "project" "version" cfg_ver VER)
json_read("${cfgctnt}" "project" "description" cfg_desc STR)

json_read("${cfgctnt}" "directories" "application" cfgdir_app STR)

json_read("${cfgctnt}" "targets" "application" cfgtar_app STR)

set(cfgsyn "requisites" "standard")
set(cfgext "requisites" "extensions")
json_read("${cfgctnt}" "attribute" "application" "c" "standard" cfgcmk_app_cstd INT)
json_read("${cfgctnt}" "attribute" "application" "c" ${cfgsyn} cfgcmk_app_csyn BOOL)
json_read("${cfgctnt}" "attribute" "application" "c" ${cfgext} cfgcmk_app_cext BOOL)

message(STATUS "Configs:")
message(STATUS " Basic:")
message(STATUS "  Status: ${cfg_status}")
message(STATUS " Project:")
message(STATUS "  Name: ${cfg_name}")
message(STATUS "  Version: ${cfg_ver}")
message(STATUS "  Description: ${cfg_desc}")
message(STATUS " Directories:")
message(STATUS "  Application: ${cfgdir_app}")
message(STATUS " Targets:")
message(STATUS "  Applucation: ${cfgtar_app}")
message(STATUS " Attribute:")
message(STATUS "  Application:")
message(STATUS "   C:")
message(STATUS "    Standard: ${cfgcmk_app_cstd}")
message(STATUS "    Requisites:")
message(STATUS "     Standard: ${cfgcmk_app_csyn}")
message(STATUS "     Extensions: ${cfgcmk_app_cext}")

project(${cfg_name}
	VERSION ${cfg_ver}
	DESCRIPTION "${cfg_desc}"
	LANGUAGES C
)

add_subdirectory(${cfgdir_app})

set_std("${cfgtar_app}" ${cfgcmk_app_cstd} ${cfgcmk_app_csyn} ${cfgcmk_app_cext})
