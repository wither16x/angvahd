#include "sky.h"
#include "rlgl.h"
#include "raymath.h"
#include <stdlib.h>

static unsigned int setup_framebuffer(TextureCubemap *cubemap, int size, int format)
{
    unsigned int rbo = rlLoadTextureDepth(size, size, true);
    cubemap->id = rlLoadTextureCubemap(0, size, format, 1);

    unsigned int fbo = rlLoadFramebuffer();
    rlFramebufferAttach(fbo, rbo, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_RENDERBUFFER, 0);
    rlFramebufferAttach(fbo, cubemap->id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_CUBEMAP_POSITIVE_X, 0);

    return fbo;
}

static void draw_to_framebuffer(Shader *shader, int size, Texture2D *panorama,
    unsigned int fbo, TextureCubemap *cubemap)
{
    rlEnableShader(shader->id);

    // Define projection matrix and send it to shader
    Matrix mat_fbo_projection = MatrixPerspective(90.0f * DEG2RAD, 1.0, rlGetCullDistanceNear(), rlGetCullDistanceFar());
    rlSetUniformMatrix(shader->locs[SHADER_LOC_MATRIX_PROJECTION], mat_fbo_projection);

    // Define view matrix for every side of the cubemap
    Matrix fbo_views[6] = {
        MatrixLookAt((Vector3){0}, (Vector3){1.0f, 0.0f, 0.0f}, (Vector3){0.0f, -1.0f, 0.0f}),
        MatrixLookAt((Vector3){0}, (Vector3){-1.0f, 0.0f, 0.0f}, (Vector3){0.0f, -1.0f, 0.0f}),
        MatrixLookAt((Vector3){0}, (Vector3){0.0f, 1.0f, 0.0f}, (Vector3){0.0f, 0.0f, 1.0f}),
        MatrixLookAt((Vector3){0}, (Vector3){0.0f, -1.0f, 0.0f}, (Vector3){0.0f, 0.0f, -1.0f}),
        MatrixLookAt((Vector3){0}, (Vector3){0.0f, 0.0f, 1.0f}, (Vector3){0.0f, -1.0f, 0.0f}),
        MatrixLookAt((Vector3){0}, (Vector3){0.0f, 0.0f, -1.0f}, (Vector3){0.0f, -1.0f, 0.0f})
    };

    // Set viewport to current fbo dimensions
    rlViewport(0, 0, size, size);

    // Activate and enable texture for drawing to cubemap faces
    rlActiveTextureSlot(0);
    rlEnableTexture(panorama->id);

    for (int i = 0; i < 6; i++) {
        // Set the view matrix for the current cube face
        rlSetUniformMatrix(shader->locs[SHADER_LOC_MATRIX_VIEW], fbo_views[i]);

        // Select the current cubemap face attachment for the fbo
        // WARNING: This function by default enables->attach->disables fbo!!!
        rlFramebufferAttach(fbo, cubemap->id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_CUBEMAP_POSITIVE_X + i, 0);
        rlEnableFramebuffer(fbo);

        // Load and draw a cube, it uses the current enabled texture
        rlClearScreenBuffers();
        rlLoadDrawCube();
    }
}

static void unload_framebuffer(unsigned int fbo)
{
    rlDisableShader(); // Unbind shader
    rlDisableTexture(); // Unbind texture
    rlDisableFramebuffer(); // Unbind framebuffer
    rlUnloadFramebuffer(fbo); // Unload framebuffer (and automatically attached depth texture/renderbuffer)

    // Reset viewport dimensions to default
    rlViewport(0, 0, rlGetFramebufferWidth(), rlGetFramebufferHeight());
    rlEnableBackfaceCulling();
}

static TextureCubemap gen_texture_cubemap(Shader *shader, Texture2D *panorama, int size, int format)
{
    TextureCubemap cubemap = {0};

    rlDisableBackfaceCulling();     // Disable backface culling to render inside the cube

    unsigned int fbo = setup_framebuffer(&cubemap, size, format);
    draw_to_framebuffer(shader, size, panorama, fbo, &cubemap);
    unload_framebuffer(fbo);

    cubemap.width = size;
    cubemap.height = size;
    cubemap.mipmaps = 1;
    cubemap.format = format;

    return cubemap;
}

struct sky *load_sky(const char *vs_path, const char *fs_path, const char *panorama_path,
    const char *cubemap_vs_path, const char *cubemap_fs_path)
{
    struct sky *sky = calloc(1, sizeof(*sky));

    sky->mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    sky->model = LoadModelFromMesh(sky->mesh);

    sky->model.materials[0].shader = LoadShader(vs_path, fs_path);
    SetShaderValue(sky->model.materials[0].shader, GetShaderLocation(sky->model.materials[0].shader, "environment_map"), (int[1]){MATERIAL_MAP_CUBEMAP}, SHADER_UNIFORM_INT);
    SetShaderValue(sky->model.materials[0].shader, GetShaderLocation(sky->model.materials[0].shader, "do_gamma"), (int[1]){0}, SHADER_UNIFORM_INT);
    SetShaderValue(sky->model.materials[0].shader, GetShaderLocation(sky->model.materials[0].shader, "vflipped"), (int[1]){1}, SHADER_UNIFORM_INT);

    sky->cubemap_shader = LoadShader(cubemap_vs_path, cubemap_fs_path);
    SetShaderValue(sky->cubemap_shader, GetShaderLocation(sky->cubemap_shader, "equirectangular_map"), (int[1]){0}, SHADER_UNIFORM_INT);

    Texture2D panorama = LoadTexture(panorama_path);
    sky->model.materials[0].maps[MATERIAL_MAP_CUBEMAP].texture = gen_texture_cubemap(&sky->cubemap_shader, &panorama, 1024, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    UnloadTexture(panorama);

    return sky;
}

void unload_sky(struct sky *sky)
{
    UnloadShader(sky->model.materials[0].shader);
    UnloadTexture(sky->model.materials[0].maps[MATERIAL_MAP_CUBEMAP].texture);
    UnloadModel(sky->model);
    UnloadShader(sky->cubemap_shader);
    free(sky);
    sky = nullptr;
}

void draw_sky(struct sky *sky)
{
    /*
        Disable backface culling because we are inside the model.
    */
    rlDisableBackfaceCulling();
    rlDisableDepthMask();
    DrawModel(sky->model, (Vector3){0}, 1.0f, WHITE);
    rlEnableBackfaceCulling();
    rlEnableDepthMask();
}