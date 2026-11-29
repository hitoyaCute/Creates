#include "clay_get_pointer_impl.h"
#include "common.h"
#include "gates/gates.h"
#include "layouts.h"
#include "utils/transform.h"

#include <clay.h>
#include <raylib.h>
#include <stdio.h>
#include <string.h>

static char x_buf[16];
static char y_buf[16];
static int mouse_x_old = 0;
static int mouse_y_old = 0;

Clay_RenderCommandArray draw_main_window(int mouse_x, int mouse_y, GatesArray *gates, Clay_Vector2 focus,
                                         float zoom, Clay_Dimensions win) {
    snprintf(x_buf, sizeof x_buf, "%d", mouse_x);
    snprintf(y_buf, sizeof y_buf, "%d", mouse_y);

    Clay_BeginLayout();

    CLAY({
        .id = CLAY_ID("window"),
        .backgroundColor = {75, 75, 75, 255},
        .layout = {.sizing = max_size},
    }) {
        // draw boxes
        for (size_t i = 0; i < gates->count; i++) {
            Clay_Vector2 p = world_to_screen(gates->items[i].x, gates->items[i].y, focus, win, zoom);

            CLAY({
                .id = CLAY_IDI("gate", i),
                .backgroundColor = {255, 255, 255, 255},
                .layout = {.sizing = {CLAY_SIZING_FIXED(GATE_SIZE * zoom), CLAY_SIZING_FIXED(GATE_SIZE * zoom)}},
                .floating =
                    {
                        .attachTo = CLAY_ATTACH_TO_ROOT,
                        .attachPoints = {CLAY_ATTACH_POINT_LEFT_TOP, CLAY_ATTACH_POINT_LEFT_TOP},
                        .offset = {p.x, p.y},
                        .zIndex = 1,
                    },
            }) {
                Clay_PointerData ptr_data = Clay_GetPointerState();
                if (ptr_data.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME)
                    printf("testing %d\n", (int)i);
            }
        }
        CLAY({
            .id = CLAY_IDI("gate", -1),
            .backgroundColor = COLOR_PINK,
            .cornerRadius = CLAY_CORNER_RADIUS((GATE_SIZE / 2)),
            .layout = {.sizing = {CLAY_SIZING_FIXED(GATE_SIZE * zoom), CLAY_SIZING_FIXED(GATE_SIZE * zoom)}},
            .floating =
                {
                    .attachTo = CLAY_ATTACH_TO_ROOT,
                    .attachPoints = {CLAY_ATTACH_POINT_LEFT_TOP, CLAY_ATTACH_POINT_LEFT_TOP},
                    .offset = {mouse_x - (GATE_SIZE / 2), mouse_y - (GATE_SIZE / 2)},
                    .zIndex = 1,
                },
        }) {}

        // floating
        CLAY({
            .id = CLAY_ID("top_bar"),
            .backgroundColor = {200, 200, 200, 255},
            .cornerRadius = CLAY_CORNER_RADIUS(20),
            .layout =
                {
                    .sizing = {CLAY_SIZING_FIXED(win.width - 20), CLAY_SIZING_FIXED(100)},
                    .padding = {.left = 15, .right = 15, .top = 0, .bottom = 0},
                    .layoutDirection = CLAY_TOP_TO_BOTTOM,
                },
            .floating =
                {
                    .attachTo = CLAY_ATTACH_TO_ROOT,
                    .attachPoints = {CLAY_ATTACH_POINT_LEFT_TOP, CLAY_ATTACH_POINT_LEFT_TOP},
                    .offset = {10, 10},
                    .zIndex = 99,
                },
        }) {
            // testing
            CLAY_TEXT(
                ((Clay_String){.length = strlen(y_buf), .chars = y_buf}),
                CLAY_TEXT_CONFIG(
                    {.fontId = FONT_ID_BODY_16, .fontSize = 32, .letterSpacing = 5, .textColor = {0, 0, 0, 255}}));
            CLAY_TEXT(
                ((Clay_String){.length = strlen(x_buf), .chars = x_buf}),
                CLAY_TEXT_CONFIG(
                    {.fontId = FONT_ID_BODY_16, .fontSize = 32, .letterSpacing = 5, .textColor = {0, 0, 0, 255}}));
        }
    }
    mouse_x_old = mouse_x;
    mouse_y_old = mouse_y;
    return Clay_EndLayout();
}
