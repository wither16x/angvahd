#include "editor.h"
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include "path.h"
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

static bool editor_enabled = false;
static enum editor_element_type current_element = EDITOR_NONE;

static struct editor_element *elements_list = nullptr;
static int element_idx = 0;
static int max_elements = 0;

static const char *elements_str[] = {
    "None",
    "Grid",
    "Texture"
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

static void draw_texture(struct editor_element *element)
{
    /*
        We need to adjust the height of the texture a little bit when drawing
        because otherwise it would be drawn at the same height than the map, which
        would lead in blinking textures.
    */
    Vector3 aligned_pos = element->position;
    aligned_pos.y += 0.02f;
    DrawModel(element->model, aligned_pos, 1.0f, WHITE);
}

static void append_element(const char *name, enum editor_element_type type, Vector3 pos)
{
    struct editor_element element;
    strcpy(element.name, name);
    element.type = type;
    element.position = pos;

    switch (element.type) {
    case EDITOR_NONE:
        break;
    case EDITOR_GRID:
        break;
    case EDITOR_TEXTURE:
        /*
            To be drawn correctly in a 3D environment, textures need to be applied
            to a plane mesh.
        */
        element.mesh = GenMeshPlane(2.0f, 2.0f, 50.0f, 50.0f);
        element.model = LoadModelFromMesh(element.mesh);
        element.texture = LoadTexture(GET_TEXTURE(grass));
        element.model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = element.texture;
        break;
    }

    if (element_idx >= max_elements) {
        max_elements *= 2;
        elements_list = realloc(elements_list, (size_t)max_elements * sizeof(*elements_list));
    }

    elements_list[element_idx] = element;
    ++element_idx;
}

/*
    In order to place tiles confortably, we need them to automatically align
    themselves on an invisible grid.
*/

static Vector3 snap_to_grid(Vector3 pos)
{
    pos.x = (floorf(pos.x / 2.0f) + 0.5f) * 2.0f;
    pos.z = (floorf(pos.z / 2.0f) + 0.5f) * 2.0f;
    return pos;
}

static bool grid_has_tile(Vector3 pos)
{
    for (int i = 0; i < element_idx; i++) {
        if (elements_list[i].type == EDITOR_TEXTURE
            && fabsf(elements_list[i].position.x - pos.x) < 0.1f
            && fabsf(elements_list[i].position.z - pos.z) < 0.1f) {
            return true;
        }
    }
    return false;
}

void init_editor()
{
    max_elements = 1;
    elements_list = malloc((size_t)max_elements * sizeof(*elements_list));
    elements_list->type = EDITOR_NONE;
    strcpy(elements_list->name, "None");
    elements_list->position = (Vector3){0};
}

void close_editor()
{
    for (int i = 0; i < element_idx; i++) {
        UnloadTexture(elements_list[i].texture);
        UnloadModel(elements_list[i].model);
    }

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
    for (int i = 0; i < element_idx; i++) {
        switch (elements_list[i].type) {
        case EDITOR_NONE:
            break;
        case EDITOR_GRID:
            draw_grid(10, 10, 2.0f, elements_list[i].position);
            break;
        case EDITOR_TEXTURE:
            draw_texture(&elements_list[i]);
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
    if (IsKeyPressed(KEY_T)) {
        current_element = EDITOR_TEXTURE;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Ray ray = throw_ray_from_crosshair(crosshair, camera);
        Matrix transform = MatrixTranslate(-512.0f, 0.0f, -512.0f);
        RayCollision collision = GetRayCollisionMesh(ray, map->model.meshes[0], transform);

        if (collision.hit) {
            switch (current_element) {
            case EDITOR_NONE:
                break;
            case EDITOR_GRID:
                append_element("grid", EDITOR_GRID, collision.point);
                break;
            case EDITOR_TEXTURE:
                Vector3 aligned_pos = snap_to_grid(collision.point);
                if (!grid_has_tile(aligned_pos)) {
                    append_element("texture", EDITOR_TEXTURE, aligned_pos);
                }
                break;
            }
        }
    }
}