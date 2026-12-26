#version 330

// Input vertex attributes (from vertex shader)
in vec3 frag_position;

// Input uniform values
uniform sampler2D equirectangular_map;

// Output fragment color
out vec4 final_color;

vec2 sample_spherical_map(vec3 v)
{
    vec2 uv = vec2(atan(v.z, v.x), asin(v.y));
    uv *= vec2(0.1591, 0.3183);
    uv += 0.5;
    return uv;
}

void main()
{
    // Normalize local position
    vec2 uv = sample_spherical_map(normalize(frag_position));

    // Fetch color from texture map
    vec3 color = texture(equirectangular_map, uv).rgb;

    // Calculate final fragment color
    final_color = vec4(color, 1.0);
}