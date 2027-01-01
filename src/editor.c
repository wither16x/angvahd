#include "editor.h"
#include "raylib.h"
#include "raymath.h"
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

static bool editor_enabled = false;
static enum editor_element_type current_element = EDITOR_NONE;

static struct editor_element *elements_list = nullptr;
static int curr_element = 0;
static int max_elements = 0;

static const char *elements_str[] = {
    "None",
    "Grid"
};

static void draw_grid(int cols, int rows, float cell_size, Vector3 pos)
{
    float x0 = pos.x - (float)cols * cell_size / 2;
    float z0 = pos.z - (float)rows * cell_size / 2;

    for (int i = 0; i <= cols; i++) {
        float x = x0 + (float)i * cell_size;
        DrawLine3D((Vector3){x, pos.y, z0},
            (Vector3){x, pos.y, z0 + (float)rows * cell_size}, WHITE);
    }
    for (int j = 0; j <= rows; j++) {
        float z = z0 + (float)j * cell_size;
        DrawLine3D((Vector3){x0, pos.y, z},
            (Vector3){x0 + (float)cols * cell_size, pos.y, z}, WHITE);
    }
}

static void append_element(const char *name, enum editor_element_type type, Vector3 pos)
{
    struct editor_element element;
    strcpy(element.name, name);
    element.type = type;
    element.position = pos;

    if (curr_element >= max_elements) {
        max_elements *= 2;
        elements_list = realloc(elements_list, (size_t)max_elements * sizeof(*elements_list));
    }

    elements_list[curr_element] = element;
    ++curr_element;
}

void init_editor()
{
    max_elements = 1;
    elements_list = malloc((size_t)max_elements * sizeof(*elements_list));
}

void close_editor()
{
    free(elements_list);
}

void toggle_editor_mode()
{
    editor_enabled = !editor_enabled;
}

bool editor_mode_enabled()
{
    return editor_enabled;
}

void draw_editor_ui()
{
    const char *element_name = elements_str[current_element];
    int font_size = 40;

    DrawText("Editor", 0, 0, font_size, GREEN);
    DrawText(element_name,
        GetScreenWidth() - (int)strlen(element_name) * font_size,
        0,
        font_size,
        BLACK
    );
}

void editor_draw_elements()
{
    for (int i = 0; i < curr_element; i++) {
        switch (elements_list[i].type) {
        case EDITOR_NONE:
            break;
        case EDITOR_GRID:
            draw_grid(10, 10, 2.0f, elements_list[i].position);
            break;
        }
    }
}

void editor_handle_input(struct crosshair *crosshair, struct camera *camera, struct map *map)
{
    if (IsKeyPressed(KEY_N)) {
        current_element = EDITOR_NONE;
    }
    if (IsKeyPressed(KEY_G)) {
        current_element = EDITOR_GRID;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Ray ray = throw_ray_from_crosshair(crosshair, camera);

        switch (current_element) {
        case EDITOR_NONE:
            break;
        case EDITOR_GRID:
            Matrix transform = MatrixTranslate(-512.0f, 0.0f, -512.0f);
            RayCollision collision = GetRayCollisionMesh(ray, map->model.meshes[0], transform);

            if (collision.hit) {
                append_element("grid", EDITOR_GRID, collision.point);
            }
            break;
        }
    }
}