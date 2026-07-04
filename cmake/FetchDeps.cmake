# Fetches/downloads all third-party dependencies for the voxel clone.
include(FetchContent)

# --- GLFW (window/input) -----------------------------------------------
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
# Prefer X11-only on Linux to avoid requiring wayland-scanner/wayland-protocols
# on build machines that only have X11 dev headers installed.
if(UNIX AND NOT APPLE)
    set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
endif()

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)

# --- GLM (math) -----------------------------------------------------------
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm
    GIT_TAG 1.0.1
    GIT_SHALLOW TRUE
)

# --- GLAD (GL 3.3 core loader, generated via Dav1dde/glad's CMake API) ----
# Using glad v0.1.36 (the "glad1" generator) which exposes GLAD_PROFILE /
# GLAD_API / GLAD_GENERATOR cache variables and produces a `glad` target
# with headers included as <glad/glad.h> and <KHR/khrplatform.h>.
set(GLAD_PROFILE "core" CACHE STRING "" FORCE)
set(GLAD_API "gl=3.3" CACHE STRING "" FORCE)
set(GLAD_GENERATOR "c" CACHE STRING "" FORCE)
set(GLAD_EXTENSIONS "" CACHE STRING "" FORCE)
set(GLAD_SPEC "gl" CACHE STRING "" FORCE)
set(GLAD_ALL_EXTENSIONS OFF CACHE BOOL "" FORCE)
set(GLAD_REPRODUCIBLE ON CACHE BOOL "" FORCE)
set(GLAD_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad
    GIT_TAG v0.1.36
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glfw glm glad)

# --- stb_image.h (header-only image loader) --------------------------------
set(STB_DIR "${CMAKE_SOURCE_DIR}/third_party/stb")
file(MAKE_DIRECTORY ${STB_DIR})
if(NOT EXISTS "${STB_DIR}/stb_image.h")
    file(DOWNLOAD
        https://raw.githubusercontent.com/nothings/stb/master/stb_image.h
        "${STB_DIR}/stb_image.h"
        STATUS STB_DOWNLOAD_STATUS
    )
    list(GET STB_DOWNLOAD_STATUS 0 STB_DOWNLOAD_CODE)
    if(NOT STB_DOWNLOAD_CODE EQUAL 0)
        message(WARNING "Failed to download stb_image.h automatically; place it manually at ${STB_DIR}/stb_image.h")
    endif()
endif()

# --- FastNoiseLite.h (header-only noise library) ---------------------------
set(FASTNOISE_DIR "${CMAKE_SOURCE_DIR}/third_party/fastnoise")
file(MAKE_DIRECTORY ${FASTNOISE_DIR})
if(NOT EXISTS "${FASTNOISE_DIR}/FastNoiseLite.h")
    file(DOWNLOAD
        https://raw.githubusercontent.com/Auburn/FastNoiseLite/master/Cpp/FastNoiseLite.h
        "${FASTNOISE_DIR}/FastNoiseLite.h"
        STATUS FN_DOWNLOAD_STATUS
    )
    list(GET FN_DOWNLOAD_STATUS 0 FN_DOWNLOAD_CODE)
    if(NOT FN_DOWNLOAD_CODE EQUAL 0)
        message(WARNING "Failed to download FastNoiseLite.h automatically; place it manually at ${FASTNOISE_DIR}/FastNoiseLite.h")
    endif()
endif()
