#include <vitaGL.h>
#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>
#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static const float vertices[] = {
    // x,     y,     z,    u,    v
    -0.5f,  0.9f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.9f, 0.0f, 0.0f, 0.0f,
     0.5f,  0.9f, 0.0f, 1.0f, 1.0f,
     0.5f, -0.9f, 0.0f, 1.0f, 0.0f
};

static GLuint vbo, program, normalMapTex;
static GLint u_time_loc, u_normalMap_loc;

// Carga un archivo de texto (para los shaders)
static char* load_file(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) {
        printf("Failed to open: %s\n", path);
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* buf = malloc(size + 1);
    fread(buf, 1, size, f);
    buf[size] = 0;
    fclose(f);
    return buf;
}

// Compila un shader desde archivo
static GLuint load_shader(const char* path, GLenum type) {
    char* source = load_file(path);
    if (!source) return 0;
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, (const GLchar**)&source, NULL);
    glCompileShader(shader);

    GLint compiled = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (!compiled) {
        char log[2048];
        GLsizei len;
        glGetShaderInfoLog(shader, sizeof(log), &len, log);
        printf("Shader error (%s): %.*s\n", path, (int)len, log);
    }
    free(source);
    return shader;
}

// Carga una textura PNG usando stb_image y glTexImage2D
static GLuint load_texture(const char* path) {
    int width, height, channels;
    // Forzamos 4 canales (RGBA) para asegurar compatibilidad
    unsigned char* data = stbi_load(path, &width, &height, &channels, 4);
    if (!data) {
        printf("Failed to load texture: %s\n", path);
        return 0;
    }

    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, data);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    stbi_image_free(data);
    return tex;
}

int main() {
    vglInit(0x80000);

    GLuint vs = load_shader("app0:/shaders/water_reflection.vert", GL_VERTEX_SHADER);
    GLuint fs = load_shader("app0:/shaders/water_reflection.frag", GL_FRAGMENT_SHADER);

    program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glBindAttribLocation(program, 0, "aPosition");
    glBindAttribLocation(program, 1, "aTexCoord");
    glLinkProgram(program);

    GLint linked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[2048];
        GLsizei len;
        glGetProgramInfoLog(program, sizeof(log), &len, log);
        printf("Link error: %.*s\n", (int)len, log);
    }

    glUseProgram(program);
    u_time_loc = glGetUniformLocation(program, "u_time");
    u_normalMap_loc = glGetUniformLocation(program, "u_normalMap");

    // Cargar la textura usando la nueva función
    normalMapTex = load_texture("app0:/textures/water_normal.png");
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, normalMapTex);
    glUniform1i(u_normalMap_loc, 0);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));

    SceCtrlData pad;
    while (1) {
        sceCtrlPeekBufferPositive(0, &pad, 1);
        if (pad.buttons & SCE_CTRL_START) break;

        glClearColor(0.02f, 0.05f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float time = (float)(sceKernelGetProcessTimeWide() / 1000000.0);
        glUniform1f(u_time_loc, time);

        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        vglSwapBuffers(GL_TRUE);
    }

    // vglEnd() ya no está declarada en la API actual;
    // vglSwapBuffers es suficiente para cerrar el bucle.
    sceKernelExitProcess(0);
    return 0;
}
