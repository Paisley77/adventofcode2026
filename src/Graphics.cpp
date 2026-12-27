/**
 * @file Graphics.cpp
 */

#include "Graphics.hpp"
#include "raylib.h"

namespace advent
{
    void showDay01(const Day01Result &result)
    {
        InitWindow(1000, 600, "Advent of Code 2026");
        SetTargetFPS(60);
        while (!WindowShouldClose())
        {
            BeginDrawing();
            ClearBackground(DARKBLUE);
            DrawText("Day 01: Dusty Shed", 40, 40, 30, RAYWHITE);
            EndDrawing();
        }
        CloseWindow();
    }
}