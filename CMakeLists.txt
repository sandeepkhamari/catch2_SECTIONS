cmake_minimum_required(VERSION 3.15)
project(Catch2_Sections)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- use submodule to get Catch2 ----

set(CATCH2_DIR "${CMAKE_SOURCE_DIR}/extern/Catch2")

if(NOT EXISTS "$CATCH2_DIR/CMakeLists.txt")
  message(STATUS "Catch2 submodule not found - adding and fetching via git...")

  # --- First add the submodule if not registered
  execute_process(
     COMMAND git submodule add https://github.com/catchorg/Catch2.git extern/Catch2
     WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
     RESULT_VARIABLE ADD_RESULT
  )

  if(NOT ADD_RESULT EQUAL 0)
    message(WARNING "Failed to add submodule. It may already exist. Trying to update instead.")
  endif()

  # Then initialize and update recursively.
  execute_process(
     COMMAND git submodule update --init --recursive extern/Catch2
     WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
     RESULT_VARIABLE GIT_RESULT
  )

  if(NOT GIT_RESULT EQUAL 0)
    message(FATAL_ERROR "Failed to fetch Catch2 submodule via git.")
  endif()
endif()

add_subdirectory(${CATCH2_DIR})

# ---- End adding submodule ----

# ---- Enable testing ----
enable_testing()
include(CTest)

add_executable(test_catch2_sections Catch2_section_demo.cpp)

#target_include_directories(test_catch2_sections)
target_link_libraries(test_catch2_sections PRIVATE Catch2::Catch2WithMain)
target_compile_options(test_catch2_sections PRIVATE -Wall -Wextra -O2)
target_compile_definitions(test_catch2_sections PRIVATE TEST_MACRO)

# register the tests to CTest.
add_test(NAME Catch2SectionTest COMMAND test_catch2_sections)

