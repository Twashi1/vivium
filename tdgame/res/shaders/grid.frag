#version 450

layout(location = 0) out vec4 color;
layout(location = 0) in vec2 vTextureCoords;
layout(location = 1) in float vOpacity;

layout(binding = 1) uniform sampler2D spriteSheet;

void main() {
	color = texture(spriteSheet, vTextureCoords);
  color.a *= vOpacity;
	// color = vec4(1.0, 1.0, 0.0, 1.0);
}
