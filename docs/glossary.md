# Glossary

## `Test-type` in commit messages

- **ATS** -- **A**utomatic **T**est **S**uccessful.
- **ATU** -- **A**utomatic **T**est **U**nsuccessful.
- **INC** -- **Inc**ompletable.
- **MTS** -- **M**anual **T**est **S**uccessful.
- **MTU** -- **M**anual **T**est **U**nsuccessful.
- **NTR** -- **N**o **T**est **R**equired, default test-type.
- **NTT** -- **N**o **T**esting **T**emporarily.
- **CNE** -- **C**ompile **N**o **E**rror
- **CHE** -- **C**ompile **H**as **E**rror

*real e.g.*
```git-commit
Add debug infrastructure with source location and formatting macros

Introduce a shared debug library (askt_dev) providing debug logging
with source location info, compile-time optimization levels, and
GCC attribute macros. Extend the CMake build system to support
include directories, shared library targets, and per-target C
standard/optimization configuration via config.json.

- Add include/askt/ with debug.c, debug.h, source_location.h, macros.h
- Add shared library target (askt_dev) with debug implementation
- Add askt_debug() macro with printf-style formatting and source location
- Extend CMakeLists.txt with set_prop() supporting optimization level and debug format
- Add include directory configuration and target linking in app/CMakeLists.txt
- Update config.json with include directories, shared target, and optimization settings
- Fix typo "Applucation" -> "Application" in CMake status messages
- Fix json_read() BOOL handling to properly set variable values
- Add debug call in cli.c main() using askt_debug()

Test-type: MTS
Signed-off-by: SeaMc <sauthm_2015@qq.com>
```
