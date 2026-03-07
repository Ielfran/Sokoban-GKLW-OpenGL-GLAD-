#pragma once

constexpr int width = 800;
constexpr int height = 800;

struct GLFWwindow;

GLFWwindow* window_create(int w, int h, const char* title);
