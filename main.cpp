#include <windows.h>

#include <cstdio>
#include <cstring>

#include "matrix_renderer.hpp"
#include "renderer.hpp"

Renderer *g_renderer = nullptr;
MatrixRenderer *g_matrix_renderer = nullptr;

BOOL WINAPI handle_signal(DWORD signal) {
    if (signal == CTRL_C_EVENT) {
        if (g_renderer) g_renderer->stop();
        if (g_matrix_renderer) g_matrix_renderer->stop();
        return TRUE;
    }
    return FALSE;
}

int main(int argc, char *argv[]) {
    SetConsoleCtrlHandler(handle_signal, TRUE);
    SetConsoleOutputCP(CP_UTF8);

    bool matrix_mode = (argc > 1 && std::strcmp(argv[1], "--matrix") == 0);

    if (matrix_mode) {
        MatrixRenderer renderer;
        g_matrix_renderer = &renderer;
        if (!renderer.init()) {
            std::fprintf(stderr, "Failed to initialize matrix renderer\n");
            return 1;
        }
        renderer.run();
        renderer.stop();
    } else {
        Renderer renderer;
        g_renderer = &renderer;
        if (!renderer.init()) {
            std::fprintf(stderr, "Failed to initialize renderer\n");
            return 1;
        }
        renderer.run();
        renderer.stop();
    }

    return 0;
}