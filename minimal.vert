#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec3 color;
out vec2 TexCoord;

uniform mat4 view_projection;
uniform mat4 model;

void main() {
    TexCoord = aTexCoord;
    gl_Position = view_projection * model * vec4(aPos, 1.0);
}
