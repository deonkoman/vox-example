cmake_minimum_required(VERSION 3.15)

project(openGL-Slop VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# --- openGL --- #
find_package(OpenGL REQUIRED)

# --- glad --- #
set(GLAD_INCLUDE_DIRS "${CMAKE_SOURCE_DIR}/glad/include")
set(GLAD_SRC "${CMAKE_SOURCE_DIR}/glad/src/glad.c")

# --- glfw --- #
if (WIN32)
    set(GLFW3_INCLUDE_DIRS "${CMAKE_SOURCE_DIR}/GLFW3-win64/include")
    set(GLFW3_LIBRARY "${CMAKE_SOURCE_DIR}/GLFW3-win64/lib-vc2022/glfw3.lib")
else() 
    find_package(glfw3 3.3 REQUIRED)
    set(GLFW3_LIBRARY glfw)
endif()

# --- ImGui --- #
set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/imgui")
set(IMGUI_INCLUDE_DIRS "${IMGUI_DIR}/backends" ${IMGUI_DIR} "${IMGUI_DIR}/misc/cpp")
set(IMGUI_SOURCES
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/misc/cpp/imgui_stdlib.cpp
)

# --- ImGuizmo --- #
set(IMGUIZMO_DIR "${CMAKE_SOURCE_DIR}/ImGuizmo")
set(IMGUIZMO_INCLUDE_DIRS ${IMGUIZMO_DIR})
set(IMGUIZMO_SOURCES
    ${IMGUIZMO_DIR}/ImGuizmo.cpp
    ${IMGUIZMO_DIR}/GraphEditor.cpp
    ${IMGUIZMO_DIR}/ImCurveEdit.cpp
    ${IMGUIZMO_DIR}/ImGradient.cpp
    ${IMGUIZMO_DIR}/ImSequencer.cpp
)

# --- Vox --- #
add_subdirectory(libvox)
set(VOX_DIR "${CMAKE_SOURCE_DIR}/libvox")
set(VOX_INCLUDE_DIRS "${VOX_DIR}/include")

# --- glm --- #
add_subdirectory(glm)

file(GLOB ALL_SOURCES
     "src/*.cpp"
)

include_directories(${GLAD_INCLUDE_DIRS})
include_directories(${OPENGL_INCLUDE_DIRS})
include_directories(${GLFW3_INCLUDE_DIRS})
include_directories(${IMGUI_INCLUDE_DIRS})
include_directories(${IMGUIZMO_INCLUDE_DIRS})
include_directories(${VOX_INCLUDE_DIRS})

add_executable(${PROJECT_NAME} ${ALL_SOURCES} ${GLAD_SRC} ${IMGUI_SOURCES} ${IMGUIZMO_SOURCES})

if (WIN32)
    target_link_libraries(${PROJECT_NAME} ${OPENGL_gl_LIBRARY} ${GLFW3_LIBRARY} glm::glm libvox)
else()
    target_link_libraries(${PROJECT_NAME} OpenGL ${GLFW3_LIBRARY} glm::glm libvox)
endif()
# bring over assets/data
file(COPY "${CMAKE_SOURCE_DIR}/data" DESTINATION "${CMAKE_BINARY_DIR}")
