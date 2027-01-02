#pragma once

/*
    Editor controls:

    * W: move camera forward
    * S: move camera backward
    * D: move camera to the right
    * A: move camera to the left
    * SPACE: move camera up
    * LSHIFT: move camera down
    * CTRL+E: switch to normal mode

    * N: get nothing
    * G: get the grid
    * T: get a texture

    * MOUSE LEFT: place element
*/

#include "camera.h"
#include "crosshair.h"
#include "map.h"

static constexpr int EDITOR_ELEMENT_NAME_LENGTH = 25;

enum editor_element_type {
    EDITOR_NONE,
    EDITOR_GRID,
    EDITOR_TEXTURE
};

struct editor_element {
    enum editor_element_type type;
    char name[EDITOR_ELEMENT_NAME_LENGTH];
    Vector3 position;
    Mesh mesh;
    Model model;
    Texture2D texture;
};

void init_editor();

/*
    Free allocated structures.
*/
void close_editor();

void toggle_editor_mode();
bool editor_mode_enabled();

void draw_editor_ui();
void editor_draw_elements();

void editor_handle_input(struct crosshair *crosshair, struct camera *camera, struct map *map);