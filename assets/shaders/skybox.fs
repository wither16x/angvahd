#version 330

// Input vertex attributes (from vertex shader)
in vec3 frag_position;

// Input uniform values
uniform samplerCube environment_map;
uniform bool vflipped;
uniform bool do_gamma;

// Output fragment color
out vec4 final_color;

void main()
{
    // Fetch color from texture map
    vec3 color = vec3(0.0);

    if (vflipped)
        color = texture(environment_map, vec3(frag_position.x, -frag_position.y, frag_position.z)).rgb;
    else
        color = texture(environment_map, frag_position).rgb;

    if (do_gamma) // Apply gamma correction
    {
        color = color / (color + vec3(1.0));
        color = pow(color, vec3(1.0 / 2.2));
    }

    // Calculate final fragment color
    final_color = vec4(color, 1.0);
}