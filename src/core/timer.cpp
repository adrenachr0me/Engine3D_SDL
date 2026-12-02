#include "../include/core/timer.h"
#include <SDL3/SDL.h>

Timer::Timer()
{
    lastTime = SDL_GetPerformanceCounter();
    deltaTime = 0.0;
    fps = 0.0f;
    frequency = SDL_GetPerformanceFrequency();
    targetFPS = 0;
}

void Timer::Tick() {
    Uint64 currentTime = SDL_GetPerformanceCounter();
    double rawDT = static_cast<double>(currentTime - lastTime) / static_cast<double>(frequency);
    deltaTime = rawDT;

    lastTime = currentTime;

    if (deltaTime > 0.05) {
        deltaTime = 0.05;
    }

    if (rawDT > 0.0)
    {
        fps = static_cast<float>(1.0 / rawDT);
    }
}

double Timer::GetDT() const{
    return deltaTime;
}
void Timer::SetTargetFPS(int x) {
    targetFPS = x;
    if (x<=0) {
        targetFPS = 0;
    }
}
void Timer::LimitFPS() {
    if (this->targetFPS <= 0) {
        return;
    }
    double targetFrameTime = 1.0/targetFPS;
    Uint64 currentTime = SDL_GetPerformanceCounter();
    double timed = static_cast<double>(currentTime - lastTime) / static_cast<double>(frequency);
    if (timed < targetFrameTime) {
        double remain = targetFrameTime - timed;
        uint64_t remain_in_ns = static_cast<uint64_t>(remain * 1000000000.0);
        SDL_DelayNS(remain_in_ns);
    }
}

float Timer::GetFPS() const {
    return fps;
}