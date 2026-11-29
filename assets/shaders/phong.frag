in vec3 world_position;
in vec3 world_normal;

out vec4 out_color;

uniform vec3 camera_position;

// Directional Light
uniform vec3 light_direction;
uniform vec3 light_color;

// Material
uniform vec4 color;
uniform float ambient_strength;
uniform float specular_strength;
uniform float shininess;

void main() {
    vec3 normal = normalize(world_normal);
    vec3 light_dir = normalize(-light_direction);
    vec3 view_dir = normalize(camera_position - world_position);
    vec3 albedo = color.rgb;
    vec3 ambient = ambient_strength * albedo * light_color;
    float diffuse_factor = max(dot(normal, light_dir), 0.0);
    vec3 diffuse = diffuse_factor * albedo * light_color;
    vec3 halfway_dir = normalize(light_dir + view_dir);
    float specular_factor = 0.0;

    if (diffuse_factor > 0.0) {
        specular_factor = pow(max(dot(normal, halfway_dir), 0.0), shininess);
    }

    vec3 specular = specular_strength * specular_factor * light_color;
    out_color = vec4(ambient + diffuse + specular, color.a);
}
