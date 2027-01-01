#pragma once
#include "toy/canvas.hpp"

/// Saves the canvas at its real size as a BMP image.
void saveScreenshot(const toy::Canvas& canvas, const char* filePath);
