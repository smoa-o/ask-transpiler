add_library(${cfgtari_this} SHARED debug.c)
target_compile_options(${cfgtari_this} PRIVATE -UNDEBUG)
set_prop("${cfgtari_this}" ${cfgcmki_this_cstd} ${cfgcmki_this_csyn} ${cfgcmki_this_cext} ${cfgcmki_this_optm})
target_include_directories(${cfgtari_this} PRIVATE
	${CMAKE_SOURCE_DIR}/${cfgdiri}
)
