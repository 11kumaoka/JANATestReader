
cmake_minimum_required(VERSION 3.9)
project(JANATestReader_project)

if(NOT "${CMAKE_CXX_STANDARD}")
  set(CMAKE_CXX_STANDARD 17)
endif()
set(CMAKE_POSITION_INDEPENDENT_CODE ON)   # Enable -fPIC for all targets

# Expose custom cmake modules
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")

# Set install directory to $JANA_HOME
set(CMAKE_INSTALL_PREFIX $ENV{JANA_HOME} CACHE PATH "magic incantation" FORCE)

# Find dependencies
find_package(JANA REQUIRED)

find_package(EDM4HEP REQUIRED)
find_package(EDM4EIC QUIET)
find_package(nlohmann_json REQUIRED)


# According to the internet, CMake authors discourage the use
# of GLOB for identifying source files. IMHO, this is due to
# the flawed use of cache files in CMake itself. Here, GLOB
# is used as the default. What this means is you can add source
# files and re-run cmake (after clearing the cache file) and
# they will be found without needing to modify this file.
# You also have the option of switching the following to "false"
# and managing the source file list manually the way they recommend.
if(true)
  # Automatically determine source file list.
  file(GLOB mysourcefiles *.cpp *.cc *.c  *.hpp *.hh *.h)
  set( JANATestReader_PLUGIN_SOURCES ${mysourcefiles} )    
else()
  # Manually manage source file list
  set (JANATestReader_PLUGIN_SOURCES
        JANATestReader.cc
  )
endif()

add_library(JANATestReader_plugin SHARED ${JANATestReader_PLUGIN_SOURCES})

target_include_directories(JANATestReader_plugin PUBLIC ${CMAKE_SOURCE_DIR} ${JANA_INCLUDE_DIR} )
target_link_libraries(JANATestReader_plugin ${JANA_LIB} EDM4HEP::edm4hep nlohmann_json::nlohmann_json)
set_target_properties(JANATestReader_plugin PROPERTIES PREFIX "" OUTPUT_NAME "JANATestReader" SUFFIX ".so")

if(EDM4EIC_FOUND)
    target_link_libraries(JANATestReader_plugin EDM4EIC::edm4eic)
endif()

set_target_properties(JANATestReader_plugin PROPERTIES 
    PREFIX "" 
    OUTPUT_NAME "JANATestReader" 
    SUFFIX ".so"
)

install(TARGETS JANATestReader_plugin DESTINATION plugins)

file(GLOB my_headers "*.h*")
install(FILES ${my_headers} DESTINATION include/JANATestReader)

# For root dictionaries
file(GLOB my_pcms "${CMAKE_CURRENT_BINARY_DIR}/*.pcm")
install(FILES ${my_pcms} DESTINATION plugins)

