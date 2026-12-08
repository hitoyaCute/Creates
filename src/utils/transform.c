#include "transform.h"

#include <clay.h>

Clay_Vector2 world_to_screen(float wx, float wy, Clay_Vector2 focus, Clay_Dimensions win, float zoom) {
    return (Clay_Vector2){
        (wx - focus.x) * zoom + win.width * 0.5f,
        (wy - focus.y) * zoom + win.height * 0.5f,
    };
}
// sp = z (wp - f) + ws / 2
// sp - ws/2 = z (wp - f)
// (sp - ws/2) / z = wp - f
// (sp - ws/2) / z + f = wp
Clay_Vector2 screen_to_world(float sx, float sy, Clay_Vector2 focus, Clay_Dimensions win, float zoom) {
    return (Clay_Vector2){
        (sx - win.width * 0.5f) / zoom + focus.x,
        (sy - win.height * 0.5f) / zoom + focus.y,
    };
}
