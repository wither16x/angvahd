#include "editor.h"
#include "raylib.h"

static bool editor_enabled = false;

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
    DrawText("Editor", 0, 0, 20, GREEN);
}