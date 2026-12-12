add_library(version OBJECT version.cpp)

# Reconfigure when the optional local file is added, edited, or removed.
file(GLOB lcd_version_suffix_file CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/lcd-version-suffix.txt")
if(lcd_version_suffix_file)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${lcd_version_suffix_file}")
  file(READ "${lcd_version_suffix_file}" lcd_version_suffix)
  string(STRIP "${lcd_version_suffix}" lcd_version_suffix)
  if(lcd_version_suffix MATCHES "[\r\n]")
    message(FATAL_ERROR "lcd-version-suffix.txt must contain a single line")
  endif()
else()
  set(lcd_version_suffix "-custom")
endif()

string(REPLACE "\\" "\\\\" lcd_version_suffix "${lcd_version_suffix}")
file(CONFIGURE
  OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/lcd_version_suffix.h"
  CONTENT "#pragma once\n#define FW_LCD_VERSION_SUFFIX \"@lcd_version_suffix@\"\n"
  ESCAPE_QUOTES
  @ONLY
  )

target_compile_definitions(
  version
  PRIVATE FW_BUILD_NUMBER=${BUILD_NUMBER}
          FW_VERSION_FULL=${PROJECT_VERSION_FULL}
          FW_VERSION=${PROJECT_VERSION}
          FW_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
          FW_VERSION_MINOR=${PROJECT_VERSION_MINOR}
          FW_VERSION_PATCH=${PROJECT_VERSION_PATCH}
          FW_VERSION_SUFFIX=${PROJECT_VERSION_SUFFIX}
          FW_VERSION_SUFFIX_SHORT=${PROJECT_VERSION_SUFFIX_SHORT}
          FW_COMMIT_HASH=${FW_COMMIT_HASH}
          FW_COMMIT_DIRTY=$<BOOL:${FW_COMMIT_DIRTY}>
          PRINTER_CODE=${PRINTER_CODE}
  )

target_link_libraries(version PRIVATE options printers)

target_include_directories(
  version
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
  )
