#include <vitaGL.h>
#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>
#include <stdio.h>
#include <stdlib.h>

static const float vertices[] = {
    // x,     y,     z,    u,    v
    -0.5f,  0.9f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.9f, 0.0f, 0.0f, 0.0f,
     0.5f,  0.9f, 0.0f, 1.0f, 1.0f,
     0.5f, -0.9f, 0.0f, 1.0f, 0.0f
};

static GLuint vbo, program, normalMapTex;
static GLint u_time_loc, u_normalMap_loc;

static char* load_file(const char* path, size_t* out_size) {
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
    if (out_size) *out_size = size;
    fclose(f);
    return buf;
}

static GLuint load_shader(const char* path, GLenum type) {
    char* source = load_file(path, NULL);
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

    normalMapTex = vglLoadTexture("app0:/textures/water_normal.png", 0, NULL);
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

    vglEnd();
    sceKernelExitProcess(0);
    return 0;
}
