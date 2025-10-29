#pragma once
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <GFX_Layer.hpp>
#define MATRIX_WIDTH 64
#define MATRIX_HEIGHT 32

void matrix_init();

extern MatrixPanel_I2S_DMA *matrix;
