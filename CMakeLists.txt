cmake_minimum_required(VERSION 3.16)
project(voxel_clone LANGUAGES C CXX)

# Some fetched third-party projects (e.g. older glad releases) declare a very
# old cmake_minimum_required(); newer CMake refuses to configure those
# without an explicit policy floor.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "" FORCE)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

include(${CMAKE_SOURCE_DIR}/cmake/FetchDeps.cmake)

add_executable(voxel_clone
    src/main.cpp
    src/App.cpp
    src/Window.cpp
    src/Shader.cpp
    src/TextureAtlas.cpp
    src/Camera.cpp
    src/Block.cpp
    src/Chunk.cpp
    src/ChunkMesh.cpp
    src/World.cpp
    src/TerrainGenerator.cpp
    src/Raycaster.cpp
    src/Player.cpp
)

target_include_directories(voxel_clone PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/third_party/stb
    ${CMAKE_SOURCE_DIR}/third_party/fastnoise
)

target_link_libraries(voxel_clone PRIVATE
    glfw
    glad
    glm::glm
)

if(UNIX AND NOT APPLE)
    target_link_libraries(voxel_clone PRIVATE ${CMAKE_DL_LIBS})
endif()

target_compile_definitions(voxel_clone PRIVATE GLM_ENABLE_EXPERIMENTAL)

# Copy shaders and assets next to the built binary so relative paths resolve.
add_custom_command(TARGET voxel_clone POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:voxel_clone>/shaders
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:voxel_clone>/assets
    COMMENT "Copying shaders and assets next to voxel_clone binary"
)
