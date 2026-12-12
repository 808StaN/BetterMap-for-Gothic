cmake_minimum_required(VERSION 3.21)
project(BetterMap VERSION 0.4.0 LANGUAGES C CXX)

if(NOT WIN32 OR NOT MSVC OR NOT CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "X86")
    message(FATAL_ERROR "BetterMap requires MSVC x86. Use --preset g2a-x86 or g1-x86.")
endif()

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_POLICY_VERSION_MINIMUM 3.5) # For pinned SDK dependencies with older CMake baselines.
include(CTest)
include(FetchContent)

# These are the SDK revisions paired by the upstream Union plugin template.
set(GENERATE_UNION_API_LIB ON CACHE BOOL "Build the SDK's static targets" FORCE)
set(GENERATE_UNION_API_DLL OFF CACHE BOOL "Do not ship a shared UnionAPI.dll" FORCE)
set(GENERATE_UNION_API_EXE OFF CACHE BOOL "No SDK tools" FORCE)
FetchContent_Declare(union_api
    GIT_REPOSITORY https://gitlab.com/union-framework/union-api.git
    GIT_TAG 167c5573653a8d89c1fee01865b1ac4502935e3f)
option(BETTERMAP_G1 "Build for Gothic I Classic" OFF)
set(GOTHIC_API_G1 ${BETTERMAP_G1})
if(BETTERMAP_G1)
    set(GOTHIC_API_G2A OFF)
else()
    set(GOTHIC_API_G2A ON)
endif()
FetchContent_Declare(gothic_api
    GIT_REPOSITORY https://gitlab.com/union-framework/gothic-api.git
    GIT_TAG 6e554b0acb199c9544037fb7136e07fad44a2fc4)
FetchContent_MakeAvailable(union_api gothic_api)

# No RTTI crosses the engine boundary. Keep the upstream engine identification
# and bindings, without its implicit process-wide RTTI patch at DLL load.
set(api_cpp "${gothic_api_SOURCE_DIR}/ZenGin/zGothicAPI.cpp")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${api_cpp}")
file(READ "${api_cpp}" gothic_binding)
set(rtti_start "static const char* GothicNamespace = nullptr;")
string(FIND "${gothic_binding}" "${rtti_start}" rtti_offset)
if(rtti_offset LESS 0)
    message(FATAL_ERROR "Review the Gothic API RTTI opt-out for this revision")
endif()
string(SUBSTRING "${gothic_binding}" 0 ${rtti_offset} gothic_binding)
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/gothic_binding.cpp" CONTENT "${gothic_binding}" @ONLY)
set_property(TARGET gothic_api PROPERTY INTERFACE_SOURCES "${CMAKE_CURRENT_BINARY_DIR}/gothic_binding.cpp")

if(BETTERMAP_G1)
    add_compile_definitions(BETTERMAP_ENGINE_NAMESPACE=Gothic_I_Classic BETTERMAP_G1)
else()
    add_compile_definitions(BETTERMAP_ENGINE_NAMESPACE=Gothic_II_Addon)
endif()

add_library(map_preview STATIC src/map/preview.cpp src/map/hud_layout.cpp src/map/texture.cpp
    src/map/interior_plan.cpp src/map/world_map_interior.cpp src/map/exploration.cpp)
target_include_directories(map_preview PUBLIC src)
target_compile_features(map_preview PUBLIC cxx_std_20)
target_compile_options(map_preview PRIVATE /W4)

function(add_minimap target)
    add_library(${target} SHARED
        src/engine/plugin.cpp src/engine/bsp_capture.cpp src/engine/hud.cpp src/engine/world_texture.cpp src/core/log.cpp)
    target_link_libraries(${target} PRIVATE gothic_api detours map_preview)
    target_include_directories(${target} PRIVATE src "${gothic_api_SOURCE_DIR}/ZenGin")
    target_compile_features(${target} PRIVATE cxx_std_20)
    target_compile_definitions(${target} PRIVATE GOTHIC_MINIMAP_VERSION="${PROJECT_VERSION}")
    target_compile_options(${target} PRIVATE /W3)
endfunction()

function(add_union_probe target directory)
    add_library(${target} SHARED src/engine/union_loop_probe.cpp src/core/log.cpp)
    target_link_libraries(${target} PRIVATE gothic_api)
    target_include_directories(${target} PRIVATE src "${gothic_api_SOURCE_DIR}/ZenGin")
    target_compile_features(${target} PRIVATE cxx_std_20)
    target_compile_definitions(${target} PRIVATE GOTHIC_MINIMAP_UNION_LOOP ${ARGN})
    target_compile_options(${target} PRIVATE /W3)
    set_target_properties(${target} PROPERTIES OUTPUT_NAME BetterMap
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${directory}"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${directory}")
endfunction()

add_union_probe(GothicMinimapUnionBsp union-bsp GOTHIC_MINIMAP_UNION_BSP)
if(BUILD_TESTING)
    add_test(NAME union_bsp.pe32_x86 COMMAND "${CMAKE_COMMAND}"
        "-DDLL=$<TARGET_FILE:GothicMinimapUnionBsp>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_pe.cmake")

    add_executable(map_preview_tests tests/map_preview_tests.cpp)
    target_link_libraries(map_preview_tests PRIVATE map_preview)
    add_test(NAME map.preview COMMAND map_preview_tests)

    add_executable(tile_disk_cache_tests tests/tile_disk_cache_tests.cpp src/engine/tile_disk_cache.cpp
        src/engine/world_map_disk.cpp)
    target_link_libraries(tile_disk_cache_tests PRIVATE map_preview)
    add_test(NAME hud.tile_disk_cache COMMAND tile_disk_cache_tests)
endif()

if(NOT BETTERMAP_G1)
    add_minimap(GothicMinimap)
    set_target_properties(GothicMinimap PROPERTIES OUTPUT_NAME BetterMap)
    add_minimap(GothicMinimapDiag)
    target_compile_definitions(GothicMinimapDiag PRIVATE GOTHIC_MINIMAP_DIAG)
    set_target_properties(GothicMinimapDiag PROPERTIES OUTPUT_NAME BetterMap
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/diagnostic"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/diagnostic")

    add_union_probe(GothicMinimapUnionLoop union-loop)
    add_union_probe(GothicMinimapUnionBmp union-bmp GOTHIC_MINIMAP_UNION_BMP)
    target_sources(GothicMinimapUnionBmp PRIVATE src/engine/bsp_capture.cpp)
    target_link_libraries(GothicMinimapUnionBmp PRIVATE map_preview)
    add_union_probe(GothicMinimapUnionPair union-pair GOTHIC_MINIMAP_UNION_BMP GOTHIC_MINIMAP_UNION_PAIR)
    target_sources(GothicMinimapUnionPair PRIVATE src/engine/bsp_capture.cpp src/engine/world_texture.cpp)
    target_link_libraries(GothicMinimapUnionPair PRIVATE map_preview)
endif()

add_union_probe(GothicMinimapUnionHud union-hud GOTHIC_MINIMAP_UNION_BMP GOTHIC_MINIMAP_UNION_PAIR GOTHIC_MINIMAP_UNION_HUD)
target_sources(GothicMinimapUnionHud PRIVATE
    src/engine/bsp_capture.cpp src/engine/world_texture.cpp src/engine/union_hud_probe.cpp
    src/engine/tile_disk_cache.cpp src/engine/interior_map.cpp src/engine/zoom_keys.cpp
    src/engine/settings_menu_scroll.cpp src/engine/exploration.cpp
    src/engine/world_map.cpp src/engine/world_map_autorun.cpp src/engine/world_map_route.cpp
    src/engine/world_map_disk.cpp src/engine/world_map_npcs.cpp src/engine/world_map_portrait.cpp)
target_link_libraries(GothicMinimapUnionHud PRIVATE detours map_preview)

if(BUILD_TESTING AND NOT BETTERMAP_G1)
    add_test(NAME plugin.pe32_x86 COMMAND "${CMAKE_COMMAND}"
        "-DDLL=$<TARGET_FILE:GothicMinimap>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_pe.cmake")
    add_test(NAME diagnostic.pe32_x86 COMMAND "${CMAKE_COMMAND}"
        "-DDLL=$<TARGET_FILE:GothicMinimapDiag>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_pe.cmake")
    add_test(NAME union_loop.pe32_x86 COMMAND "${CMAKE_COMMAND}"
        "-DDLL=$<TARGET_FILE:GothicMinimapUnionLoop>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_pe.cmake")
    add_test(NAME union_bmp.pe32_x86 COMMAND "${CMAKE_COMMAND}"
        "-DDLL=$<TARGET_FILE:GothicMinimapUnionBmp>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_pe.cmake")
    add_test(NAME union_pair.pe32_x86 COMMAND "${CMAKE_COMMAND}"
        "-DDLL=$<TARGET_FILE:GothicMinimapUnionPair>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_pe.cmake")
endif()
if(BUILD_TESTING)
    add_test(NAME union_hud.pe32_x86 COMMAND "${CMAKE_COMMAND}"
        "-DDLL=$<TARGET_FILE:GothicMinimapUnionHud>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_pe.cmake")
endif()
