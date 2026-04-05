cmake_minimum_required(VERSION 3.10)
project(MyImGuiProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DVK_PROTOTYPES")

# 设置路径
set(GLFW_DIR D:/imgui/glfw)
set(VULKAN_SDK C:/VulkanSDK/1.4.341.1)

# 包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/src/imgui/backends
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${GLFW_DIR}/include
    ${VULKAN_SDK}/Include
)

# 只包含需要的源文件（重要！）
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/read-json.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/AppInit/AppInit.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/imgui/imgui.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/imgui/imgui_draw.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/imgui/imgui_widgets.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/imgui/imgui_tables.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/imgui/imgui_demo.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/imgui/backends/imgui_impl_glfw.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/imgui/backends/imgui_impl_vulkan.cpp
)

# 添加可执行文件
add_executable(application ${SOURCES})

# 链接库
target_link_libraries(application
    ${GLFW_DIR}/build_clang/src/libglfw3.a
    ${VULKAN_SDK}/Lib/vulkan-1.lib
    gdi32
    user32
    shell32
)

# 禁用所有警告（可选）
# if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
#     target_compile_options(my_app PRIVATE -Wno-unused-parameter)
# endif()