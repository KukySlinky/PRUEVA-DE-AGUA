cmake_minimum_required(VERSION 3.10)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "Vita toolchain")
endif()

project(WaterReflectionDemo C)
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

set(CMAKE_C_STANDARD 11)
set(VITA_APP_NAME "Water Reflection Demo")
set(VITA_TITLEID "WTRF00001")

add_executable(${PROJECT_NAME} main.c)

target_link_libraries(${PROJECT_NAME}
    vitaGL
    vitashark
    SceShaccCgExt
    mathneon
    SceShaccCg_stub
    taihen_stub
    SceGxm_stub
    SceDisplay_stub
    SceCtrl_stub
    SceCommonDialog_stub
    SceAppMgr_stub
    SceSysmodule_stub
    SceKernelDmacMgr_stub
    SceKernelThreadMgr_stub
    SceIofilemgr_stub
    SceSysmem_stub
    stdc++
    m
)

vita_create_self(${PROJECT_NAME}.self ${PROJECT_NAME} UNSAFE)

vita_create_vpk(${PROJECT_NAME}.vpk ${VITA_TITLEID} ${PROJECT_NAME}.self
    VERSION 01.00
    NAME ${VITA_APP_NAME}
    FILE textures/water_normal.png textures/water_normal.png
    FILE shaders/water_reflection.vert shaders/water_reflection.vert
    FILE shaders/water_reflection.frag shaders/water_reflection.frag
)
