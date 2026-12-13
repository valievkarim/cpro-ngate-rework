#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "gost_engine" for configuration "Release"
set_property(TARGET gost_engine APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(gost_engine PROPERTIES
  IMPORTED_COMMON_LANGUAGE_RUNTIME_RELEASE ""
  IMPORTED_LOCATION_RELEASE "/Users/karim/wd/wd-2026-12-12/cpro-ngate/thirdparty/mac-gost/lib/gost.dylib"
  IMPORTED_NO_SONAME_RELEASE "TRUE"
  )

list(APPEND _cmake_import_check_targets gost_engine )
list(APPEND _cmake_import_check_files_for_gost_engine "/Users/karim/wd/wd-2026-12-12/cpro-ngate/thirdparty/mac-gost/lib/gost.dylib" )

# Import target "lib_gost_engine" for configuration "Release"
set_property(TARGET lib_gost_engine APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(lib_gost_engine PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libgost.dylib"
  IMPORTED_SONAME_RELEASE "@rpath/libgost.dylib"
  )

list(APPEND _cmake_import_check_targets lib_gost_engine )
list(APPEND _cmake_import_check_files_for_lib_gost_engine "${_IMPORT_PREFIX}/lib/libgost.dylib" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
