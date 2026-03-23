#include <windows.h>

#include <cstdio>

#include "renderer.hpp"

Renderer *g_renderer = nullptr;

BOOL WINAPI handle_signal(DWORD signal) {
    if (signal == CTRL_C_EVENT) {
        if (g_renderer) { g_renderer->stop(); }
        return TRUE;
    }
    return FALSE;
}

int main() {
    SetConsoleCtrlHandler(handle_signal, TRUE);
    SetConsoleOutputCP(CP_UTF8);

    Renderer renderer;
    g_renderer = &renderer;

    if (!renderer.init()) {
        std::fprintf(stderr, "Failed to initialize renderer\n");
        return 1;
    }

    renderer.run();
    renderer.stop();

    return 0;
}