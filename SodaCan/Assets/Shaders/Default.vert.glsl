#version 460

const vec3 positions[3] = vec3[](vec3(0.0f, 0.5f, 0.0f),   // Top
                                 vec3(-0.5f, -0.5f, 0.0f), // Bottom-Left
                                 vec3(0.5f, -0.5f, 0.0f)   // Bottom-Right
);

const vec4 colors[3] = vec4[](vec4(1.0f, 0.0f, 0.0f, 1.0f), // Red
                              vec4(0.0f, 1.0f, 0.0f, 1.0f), // Green
                              vec4(0.0f, 0.0f, 1.0f, 1.0f)  // Blue
);

layout(location = 0) out vec4 outColor;

void main()
{
  gl_Position = vec4(positions[gl_VertexIndex], 1.0f);
  outColor = colors[gl_VertexIndex];
}