#include "clay_get_pointer_impl.h"
#include "common.h"
#include "gates/gates.h"
#include "layouts.h"
#include "utils/transform.h"

#include <clay.h>
#include <math.h>
#include <raylib.h>
#include <stdio.h>
#include <string.h>

#define ZOOM_MIN 0.1f
#define ZOOM_MAX 1.5f
#define ZOOM_STEP 0.8f

char x_buf[16] = {0};
char y_buf[16] = {0};
char fps_buf[16] = {0};
static unsigned int frame_counter = 0;
static int mouse_x_old = 0;
static int mouse_y_old = 0;
static int dragging = -1;
static char panning = 0;
static Clay_Vector2 grab_off = {0, 0}; // cursor-to-gate offset, in world units

static Clay_Vector2 focus = {0, 0};
static float zoom = 1;

Clay_RenderCommandArray draw_main_window(int mouse_x, int mouse_y, GatesArray *gates, Clay_Dimensions win) {
    snprintf(x_buf, sizeof x_buf, "%d", mouse_x);
    snprintf(y_buf, sizeof y_buf, "%d", mouse_y);

    // release ends any interaction
    if (!IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        dragging = -1;
        panning = 0;
    }

    // apply the active interaction BEFORE building the layout
    if (dragging >= 0 && (size_t)dragging < gates->lenght) {
        Clay_Vector2 m = screen_to_world(mouse_x, mouse_y, focus, win, zoom);
        gates->data[dragging].x = m.x - grab_off.x;
        gates->data[dragging].y = m.y - grab_off.y;
    } else if (panning) {
        focus.x -= (mouse_x - mouse_x_old) / zoom;
        focus.y -= (mouse_y - mouse_y_old) / zoom;
    }

    if (!Clay_PointerOver(CLAY_ID("top_bar"))) {
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            // world point under the cursor before zooming
            Clay_Vector2 before = screen_to_world(mouse_x, mouse_y, focus, win, zoom);

            zoom *= powf(ZOOM_STEP, wheel);
            if (zoom < ZOOM_MIN)
                zoom = ZOOM_MIN;
            if (zoom > ZOOM_MAX)
                zoom = ZOOM_MAX;

            // same point after zooming, then shift focus so they match
            Clay_Vector2 after = screen_to_world(mouse_x, mouse_y, focus, win, zoom);
            focus.x += before.x - after.x;
            focus.y += before.y - after.y;
        }
    }

    Clay_BeginLayout();

    CLAY({
        .id = CLAY_ID("window"),
        .backgroundColor = {75, 75, 75, 255},
        .layout = {.sizing = max_size},
    }) {
        char hovered = 0;
        int to_remove = -1;
        // draw boxes
        for (size_t i = 0; i < gates->lenght; i++) {
            Clay_Vector2 p = world_to_screen(gates->data[i].x, gates->data[i].y, focus, win, zoom);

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
                if (Clay_Hovered()) {
                    hovered = 1;
                    if (dragging < 0 && !panning && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        dragging = (int)i;
                        Clay_Vector2 m = screen_to_world(mouse_x, mouse_y, focus, win, zoom);
                        grab_off.x = m.x - gates->data[i].x;
                        grab_off.y = m.y - gates->data[i].y;
                    }
                    if (IsKeyPressed(KEY_X))
                        to_remove = i;
                }
            }
        }
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && dragging < 0 && !hovered && Clay_Hovered())
            panning = 1;

        if (to_remove != -1)
            Gates_remove(gates, gates->linear[to_remove]);
        if (IsKeyPressed(KEY_A) && (hovered || Clay_Hovered())) {
            Clay_Vector2 trans_mouse = screen_to_world(mouse_x, mouse_y, focus, win, zoom);
            Gates_append(gates,
                         (Gate){.x = trans_mouse.x - GATE_SIZE * 0.5, .y = trans_mouse.y - GATE_SIZE * 0.5});
        }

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
            if (frame_counter % 15 == 0)
                snprintf(fps_buf, sizeof fps_buf, "%.1f", 1.f / GetFrameTime());
            // testing
            CLAY_TEXT(
                ((Clay_String){.length = strlen(y_buf), .chars = y_buf}),
                CLAY_TEXT_CONFIG(
                    {.fontId = FONT_ID_BODY_16, .fontSize = 32, .letterSpacing = 5, .textColor = {0, 0, 0, 255}}));
            CLAY_TEXT(
                ((Clay_String){.length = strlen(x_buf), .chars = x_buf}),
                CLAY_TEXT_CONFIG(
                    {.fontId = FONT_ID_BODY_16, .fontSize = 32, .letterSpacing = 5, .textColor = {0, 0, 0, 255}}));
            CLAY_TEXT(
                ((Clay_String){.length = strlen(fps_buf), .chars = fps_buf}),
                CLAY_TEXT_CONFIG(
                    {.fontId = FONT_ID_BODY_16, .fontSize = 32, .letterSpacing = 5, .textColor = {0, 0, 0, 255}}));
        }
    }
    mouse_x_old = mouse_x;
    mouse_y_old = mouse_y;
    frame_counter++;
    return Clay_EndLayout();
}
