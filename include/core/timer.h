
#ifndef ENGINE3D_SDL__TIMER_H
#define ENGINE3D_SDL__TIMER_H
#pragma once
#include <cstdint>

class Timer {
public:
    Timer();
    void Tick();
    double GetDT() const;
    float GetFPS() const;
    void SetTargetFPS(int x);
    void LimitFPS();

private:
    uint64_t lastTime = 0;
    double deltaTime = 0.0;
    float fps = 0.0f;
    uint64_t frequency = 0;
    int targetFPS = 0;
};
#endif //ENGINE3D_SDL__TIMER_H