#version 450
layout(set=0,binding=0,std430) readonly buffer Vertices { vec2 points[]; };
void main() {gl_Position=vec4(points[gl_VertexIndex],0,1);}
