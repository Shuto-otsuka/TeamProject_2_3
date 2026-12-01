#include <GraphicsEngine/Shader/Scene.hlsli>

struct WiperConstantBuffer
{
    float progress_;
    float softness_;
    float angle_;
    float cell_;
    float2 center_;
    uint rule_;
    uint pattern_;
    uint invert_;
    uint rule_texture_;
    uint pattern_texture_;
    uint cover_texture_;
    float4 color_;
};

struct WiperResolveBindings
{
    uint wiper_constants_;
    uint wiper_cover_;
};
ConstantBuffer<WiperResolveBindings> bindings : register(b0, space1);

[numthreads(8, 8, 1)]
void main(uint3 dtid : SV_DispatchThreadID)
{
    RWTexture2D<float4> cover = ResourceDescriptorHeap[bindings.wiper_cover_];
    ConstantBuffer<WiperConstantBuffer> constants = ResourceDescriptorHeap[bindings.wiper_constants_];

    uint width, height;
    cover.GetDimensions(width, height);
    if (dtid.x >= width || dtid.y >= height)
    {
        return;
    }

    float2 size = float2(width, height);
    float2 pixel = float2(dtid.xy) + 0.5;
    bool cells = constants.cell_ > 0.0;
    float2 cell = cells ? floor(pixel / constants.cell_) : floor(pixel);
    float2 position = cells ? (cell + 0.5) * constants.cell_ : pixel;
    float2 local = cells ? frac(pixel / constants.cell_) - 0.5 : float2(0.0, 0.0);

    uint rule = constants.rule_;
    if (rule == 4 && constants.rule_texture_ == 0xFFFFFFFF)
    {
        rule = 0;
    }

    float arrival = 0.0;
    if (rule == 0)
    {
        float2 direction = float2(cos(constants.angle_), sin(constants.angle_));
        float4 corners = float4(0.0, direction.x * size.x, direction.y * size.y, dot(direction, size));
        float lowest = min(min(corners.x, corners.y), min(corners.z, corners.w));
        float highest = max(max(corners.x, corners.y), max(corners.z, corners.w));
        arrival = (dot(position, direction) - lowest) / max(highest - lowest, 0.00001);
    }
    else if (rule == 1)
    {
        float2 center = constants.center_ * size;
        float2 farthest = max(center, size - center);
        arrival = length(position - center) / max(length(farthest), 0.00001);
    }
    else if (rule == 2)
    {
        float2 offset = position - constants.center_ * size;
        arrival = frac(atan2(offset.y, offset.x) / 6.28318531 + 0.25);
    }
    else if (rule == 3)
    {
        uint seed = uint(cell.x) * 1664525u + uint(cell.y) * 22695477u;
        seed = seed * 747796405u + 2891336453u;
        seed = ((seed >> ((seed >> 28u) + 4u)) ^ seed) * 277803737u;
        seed = (seed >> 22u) ^ seed;
        arrival = float(seed) / 4294967295.0;
    }
    else
    {
        Texture2D<float4> rule_texture = ResourceDescriptorHeap[NonUniformResourceIndex(constants.rule_texture_)];
        arrival = rule_texture.SampleLevel(sampler_linear_clamp, position / size, 0.0).r;
    }

    float softness = max(constants.softness_, 0.001);
    float coverage = saturate((constants.progress_ * (1.0 + softness) - saturate(arrival)) / softness);
    if (constants.invert_ != 0)
    {
        coverage = 1.0 - coverage;
    }

    uint pattern = cells ? constants.pattern_ : 0;
    if (pattern == 4 && constants.pattern_texture_ == 0xFFFFFFFF)
    {
        pattern = 0;
    }

    float mask = coverage;
    if (pattern != 0)
    {
        float shape = 0.0;
        if (pattern == 1)
        {
            shape = length(local) / 0.70710678;
        }
        else if (pattern == 2)
        {
            shape = abs(local.x) + abs(local.y);
        }
        else if (pattern == 3)
        {
            shape = 2.0 * max(abs(local.x), abs(local.y));
        }
        else
        {
            Texture2D<float4> pattern_texture = ResourceDescriptorHeap[NonUniformResourceIndex(constants.pattern_texture_)];
            shape = pattern_texture.SampleLevel(sampler_linear_clamp, local + 0.5, 0.0).r;
        }
        float edge = 1.0 / constants.cell_;
        mask = saturate((coverage * (1.0 + edge) - shape) / edge);
    }

    float4 color = constants.color_;
    if (constants.cover_texture_ != 0xFFFFFFFF)
    {
        Texture2D<float4> cover_texture = ResourceDescriptorHeap[NonUniformResourceIndex(constants.cover_texture_)];
        color *= cover_texture.SampleLevel(sampler_linear_clamp, pixel / size, 0.0);
    }

    float alpha = mask * color.a;
    cover[dtid.xy] = float4(color.rgb * alpha, alpha);
}