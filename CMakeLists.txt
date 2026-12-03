cmake_minimum_required(VERSION 3.10)
project(WaterReflectionDemo C)

set(CMAKE_C_STANDARD 11)

include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

set(VITA_APP_NAME "Water Reflection Demo")
set(VITA_TITLEID "WTRFL0001")

add_executable(${PROJECT_NAME} main.c)

target_link_libraries(${PROJECT_NAME}
    vitagl
    SceShaccCg_stub
    SceKernelDmacMgr_stub
    SceCtrl_stub
    SceDisplay_stub
    SceKernelThreadMgr_stub
    SceIofilemgr_stub
    SceSysmodule_stub
    SceSysmem_stub
    SceAppMgr_stub
    m
)

vita_create_self(${PROJECT_NAME}.self ${PROJECT_NAME} UNSAFE)

vita_create_vpk(${PROJECT_NAME}.vpk ${VITA_TITLEID} ${PROJECT_NAME}.self
    VERSION 1.0
    NAME ${VITA_APP_NAME}
    FILE textures/water_normal.png textures/water_normal.png
    FILE shaders/water_reflection.vert shaders/water_reflection.vert
    FILE shaders/water_reflection.frag shaders/water_reflection.frag
)
