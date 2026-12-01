cmake_minimum_required(VERSION 3.22)

set(PROJECT_NAME ProyectoFinal)
set(CODE_PATH src)

set(CMAKE_CXX_STANDARD 20)
set(EXECUTABLE_OUTPUT_PATH "${CMAKE_SOURCE_DIR}/build")

project(${PROJECT_NAME})

set(GLEW_PATH      libraries/glew)
set(GLFW_PATH      libraries/glfw)
set(GLM_PATH       libraries/glm)
set(ASSIMP_PATH    libraries/assimp)
set(FREEIMAGE_PATH libraries/freeimage)
set(DLLS_PATH      libraries/dlls_msvc)

include_directories(
    ${CODE_PATH}
    ${GLEW_PATH}/include
    ${GLFW_PATH}/include
    ${GLM_PATH}/include
    ${ASSIMP_PATH}/include
    ${FREEIMAGE_PATH}/include
)

link_directories(
    ${GLEW_PATH}/lib
    ${GLFW_PATH}/lib
    ${GLM_PATH}/lib
    ${ASSIMP_PATH}/lib
    ${FREEIMAGE_PATH}/lib
)

set(CODE_FILES
    ${CODE_PATH}/main.cpp
    ${CODE_PATH}/Shaders.cpp
    ${CODE_PATH}/Model.cpp
    ${CODE_PATH}/Camera.cpp
    ${CODE_PATH}/Scene.cpp
)

add_executable(${PROJECT_NAME} ${CODE_FILES})
target_link_libraries(${PROJECT_NAME} opengl32 glu32 glew32 glfw3 assimp-vc143-mt FreeImage)

if(MSVC)
    add_compile_options(/std:c++20)
endif()

# Copiar DLLs y recursos junto al ejecutable (build/ y binary/ para entrega)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/${DLLS_PATH}/glfw3.dll
        ${CMAKE_SOURCE_DIR}/${DLLS_PATH}/glew32.dll
        ${CMAKE_SOURCE_DIR}/${DLLS_PATH}/assimp-vc143-mt.dll
        ${CMAKE_SOURCE_DIR}/${DLLS_PATH}/FreeImage.dll
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/resources
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_SOURCE_DIR}/binary
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:${PROJECT_NAME}>
        ${CMAKE_SOURCE_DIR}/${DLLS_PATH}/glfw3.dll
        ${CMAKE_SOURCE_DIR}/${DLLS_PATH}/glew32.dll
        ${CMAKE_SOURCE_DIR}/${DLLS_PATH}/assimp-vc143-mt.dll
        ${CMAKE_SOURCE_DIR}/${DLLS_PATH}/FreeImage.dll
        ${CMAKE_SOURCE_DIR}/binary
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        ${CMAKE_SOURCE_DIR}/binary/resources
)
