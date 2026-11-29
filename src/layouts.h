#ifndef INCLUDE_SRC_LAYOUTS_H_
#define INCLUDE_SRC_LAYOUTS_H_

#include "gates/gates.h"
#include <clay.h>

#define GATE_SIZE 50.f

Clay_RenderCommandArray draw_main_window(int mouse_x, int mouse_y, GatesArray *gates, Clay_Vector2 focus,
                                         float zoom, Clay_Dimensions win);

#endif // INCLUDE_SRC_LAYOUTS_H_
