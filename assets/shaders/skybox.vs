#version 330

// Input vertex attributes
in vec3 vertexPosition;

// Input uniform values
uniform mat4 matProjection;
uniform mat4 matView;

// Output vertex attributes (to fragment shader)
out vec3 frag_position;

void main()
{
    // Calculate fragment position based on model transformations
    frag_position = vertexPosition;

    // Remove translation from the view matrix
    mat4 rot_view = mat4(mat3(matView));
    vec4 clip_pos = matProjection * rot_view * vec4(vertexPosition, 1.0);

    // Calculate final vertex position
    gl_Position = clip_pos;
}