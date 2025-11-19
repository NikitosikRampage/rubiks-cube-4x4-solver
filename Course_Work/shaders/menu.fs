#version 330 core
in vec2 TexCoord;
out vec4 FragColor;
uniform sampler2D buttonTexture;

void main() {
    vec4 texColor = texture(buttonTexture, TexCoord);
    if (texColor.a < 0.1) {
        discard; 
    }
    FragColor = texColor;
}