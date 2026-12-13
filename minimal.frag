#version 330 core

out vec4 FragColor;
in vec3 color;
in vec2 TexCoord;
uniform sampler2D face;

void main() {
    FragColor = texture(face, TexCoord);
}
