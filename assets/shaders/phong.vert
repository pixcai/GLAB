layout(location = 0) in vec3 in_position;
layout(location = 1) in vec3 in_normal;
layout(location = 2) in vec2 in_uv;

uniform mat4 model_matrix;
uniform mat4 view_matrix;
uniform mat4 projection_matrix;

out vec3 world_position;
out vec3 world_normal;

void main() {
    vec4 position = model_matrix * vec4(in_position, 1.0);
    world_position = position.xyz;
    mat3 normal_matrix = transpose(inverse(mat3(model_matrix)));
    world_normal = normal_matrix * in_normal;
    gl_Position = projection_matrix * view_matrix * position;
}
