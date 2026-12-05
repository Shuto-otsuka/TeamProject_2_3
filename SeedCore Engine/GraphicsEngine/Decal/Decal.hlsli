#ifndef __DECAL_HLSL__
#define __DECAL_HLSL__

struct DecalConstantBuffer
{
    uint count_;
    float3 decal_constant_buffer_padding0_;
};

struct DecalStructuredBuffer
{
    row_major float4x4 inverse_;
    float3 right_;
    float3 up_;
    float3 forward_;
    float tiling_;
    float sharpness_;
    float cutoff_;
    float opacity_;
    float3 scale_;
    float4 color_;
    uint mapping_;
    uint texture_;
    uint normal_;
    int order_;
    uint layers_;
    float3 decal_structured_buffer_padding_0_;
};

#endif // __DECAL_HLSL__