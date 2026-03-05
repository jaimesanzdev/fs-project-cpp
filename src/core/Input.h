#pragma once
#include <cstdint>

enum class Action : uint8_t {
    Up, Down, Left, Right,
    A, B, X, Y,
    Count
};

struct ButtonState {
    bool down = false;
    bool pressed = false;
    bool released = false;
};

struct InputState {
    ButtonState a[(int)Action::Count];

    // Llamar 1 vez por frame antes de procesar eventos
    void BeginFrame() {
        for (auto &b : a) { b.pressed = false; b.released = false; }
    }

    // Actualiza estado: gestiona pressed/released automáticamente
    void Set(Action act, bool isDown) {
        auto &b = a[(int)Action::Count == 0 ? 0 : (int)act];
        if (isDown && !b.down) b.pressed = true;
        if (!isDown && b.down) b.released = true;
        b.down = isDown;
    }
};