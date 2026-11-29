#include "transform.h"

#include <clay.h>

Clay_Vector2 world_to_screen(float wx, float wy, Clay_Vector2 focus, Clay_Dimensions win, float zoom) {
    return (Clay_Vector2){
        (wx - focus.x) * zoom + win.width * 0.5f,
        (wy - focus.y) * zoom + win.height * 0.5f,
    };
}
