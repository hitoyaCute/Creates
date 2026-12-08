#ifndef INCLUDE_UTILS_TRANSFORM_H_
#define INCLUDE_UTILS_TRANSFORM_H_

#include <clay.h>

Clay_Vector2 world_to_screen(float wx, float wy, Clay_Vector2 focus, Clay_Dimensions win, float zoom);
Clay_Vector2 screen_to_world(float wx, float wy, Clay_Vector2 focus, Clay_Dimensions win, float zoom);

#endif // INCLUDE_UTILS_TRANSFORM_H_
