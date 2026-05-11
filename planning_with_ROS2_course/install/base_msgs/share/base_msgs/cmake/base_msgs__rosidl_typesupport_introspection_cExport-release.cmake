#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "base_msgs::base_msgs__rosidl_typesupport_introspection_c" for configuration "Release"
set_property(TARGET base_msgs::base_msgs__rosidl_typesupport_introspection_c APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(base_msgs::base_msgs__rosidl_typesupport_introspection_c PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libbase_msgs__rosidl_typesupport_introspection_c.so"
  IMPORTED_SONAME_RELEASE "libbase_msgs__rosidl_typesupport_introspection_c.so"
  )

list(APPEND _cmake_import_check_targets base_msgs::base_msgs__rosidl_typesupport_introspection_c )
list(APPEND _cmake_import_check_files_for_base_msgs::base_msgs__rosidl_typesupport_introspection_c "${_IMPORT_PREFIX}/lib/libbase_msgs__rosidl_typesupport_introspection_c.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
