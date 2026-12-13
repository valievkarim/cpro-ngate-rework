#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "gost_prov" for configuration "Release"
set_property(TARGET gost_prov APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(gost_prov PROPERTIES
  IMPORTED_COMMON_LANGUAGE_RUNTIME_RELEASE ""
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/ossl-modules/gostprov.dylib"
  IMPORTED_NO_SONAME_RELEASE "TRUE"
  )

list(APPEND _cmake_import_check_targets gost_prov )
list(APPEND _cmake_import_check_files_for_gost_prov "${_IMPORT_PREFIX}/lib/ossl-modules/gostprov.dylib" )

# Import target "lib_gost_prov" for configuration "Release"
set_property(TARGET lib_gost_prov APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(lib_gost_prov PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libgostprov.dylib"
  IMPORTED_SONAME_RELEASE "@rpath/libgostprov.dylib"
  )

list(APPEND _cmake_import_check_targets lib_gost_prov )
list(APPEND _cmake_import_check_files_for_lib_gost_prov "${_IMPORT_PREFIX}/lib/libgostprov.dylib" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
