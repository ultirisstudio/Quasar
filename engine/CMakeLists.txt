add_library(Quasar STATIC)
add_library(Quasar::Engine ALIAS Quasar)

target_sources(Quasar
    PRIVATE
        src/Version.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            include/quasar/Version.h
            include/quasar/core/EntryPoint.h
)

add_library(QuasarEntryPoint STATIC src/core/EntryPoint.cpp)
add_library(Quasar::EntryPoint ALIAS QuasarEntryPoint)
target_link_libraries(QuasarEntryPoint PUBLIC Quasar::Engine PRIVATE Quasar::CompileOptions)
set_target_properties(QuasarEntryPoint PROPERTIES FOLDER "Engine")

if(NOT WIN32 AND NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "Quasar only supports Windows and Linux.")
endif()

target_include_directories(Quasar PRIVATE src)

target_link_libraries(Quasar PRIVATE Quasar::CompileOptions)

target_compile_definitions(Quasar PRIVATE
    QUASAR_VERSION="${PROJECT_VERSION}"
)

set_target_properties(Quasar PROPERTIES FOLDER "Engine")

get_target_property(QUASAR_ENGINE_SOURCES Quasar SOURCES)
get_target_property(QUASAR_ENGINE_HEADERS Quasar HEADER_SET)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${QUASAR_ENGINE_SOURCES} ${QUASAR_ENGINE_HEADERS})
