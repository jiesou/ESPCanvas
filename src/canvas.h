#pragma once
#include <stdint.h>
#include "GFX_Layer.hpp"

void canvas_init();
void canvas_update();
void canvas_clear();

extern GFX_Layer *canvas;
