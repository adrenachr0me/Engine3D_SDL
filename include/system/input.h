//
// Created by telep on 12/2/2026.
//

#ifndef ENGINE3D_SDL__INPUT_H
#define ENGINE3D_SDL__INPUT_H
#pragma once

#include <SDL3/SDL.h>
#include <array>
class Input
{
private:
    std::array<bool, SDL_SCANCODE_COUNT> keys{};
    std::array<bool, SDL_SCANCODE_COUNT> prevKeys{};
    bool mouseButtons[8] = {false};

    float mouseX = 0.0f;
    float mouseY = 0.0f;
    float mouseDX = 0.0f;
    float mouseDY = 0.0f;
    float wheelY = 0.0f;

public:
    Input() = default;
    void HandleEvent(const SDL_Event& event);
    void EndFrame();

    bool IsKeyPressed(SDL_Scancode scancode) const;

    void GetMouseDelta(float& dx, float& dy) const;
    bool IsKeyDown(SDL_Scancode scancode) const;
    bool IsMouseButtonDown(Uint8 button) const;
    void GetMousePos(float& x, float& y) const;
    float GetMouseWheel() const;
};

#endif //ENGINE3D_SDL__INPUT_H