#include <metal_stdlib>
using namespace metal;
kernel void ref_compute(device float2* points [[buffer(0)]],
                        uint i [[thread_position_in_grid]]) {
    const float2 triangle[3]={float2(-.6,-.5),float2(.6,-.5),float2(0,.65)};
    if (i<3) points[i]=triangle[i];
}
struct Vertex {float4 position [[position]];};
vertex Vertex ref_vertex(const device float2* points [[buffer(0)]],
                         uint i [[vertex_id]]) {
    return Vertex{float4(points[i],0,1)};
}
fragment float4 ref_fragment() {return float4(.24,.8,.67,1);}
