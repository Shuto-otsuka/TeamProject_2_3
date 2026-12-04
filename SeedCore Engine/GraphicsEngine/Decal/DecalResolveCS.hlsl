#include <GraphicsEngine/Decal/Decal.hlsli>
#include <GraphicsEngine/Model/Material/MaterialMapping.hlsli>
#include <GraphicsEngine/Model/Model.hlsli>
#include <GraphicsEngine/Shader/Scene.hlsli>

struct DecalResolveBindings
{
    uint decal_list_;
    uint decal_constants_;
    uint geometry_depth_;
    uint geometry_visibility_id_;
    uint geometry_instances_;
    uint material_base_color_;
    uint material_normal_roughness_;
    uint material_tangent_;
};
ConstantBuffer<DecalResolveBindings> bindings : register(b0, space1);

[numthreads(8, 8, 1)]
void main(uint3 dtid : SV_DispatchThreadID)
{
    Texture2D<float> depth_texture = ResourceDescriptorHeap[bindings.geometry_depth_];
    uint width, height;
    depth_texture.GetDimensions(width, height);
    if (dtid.x >= width || dtid.y >= height)
    {
        return;
    }

    uint2 pixel = dtid.xy;
    float depth = depth_texture.Load(int3(pixel, 0));
    if (depth == 0.0)
    {
        return;
    }

    Texture2D<uint2> visibility_id = ResourceDescriptorHeap[bindings.geometry_visibility_id_];
    StructuredBuffer<ModelStructuredBuffer> instances = ResourceDescriptorHeap[bindings.geometry_instances_];
    uint visibility = visibility_id.Load(int3(pixel, 0)).x;
    if (visibility == 0)
    {
        return;
    }
    uint layer = instances[visibility - 1].shading_.layer_;

    SceneConstantBuffer scene = GetSceneConstantBuffer();
    float2 uv = (float2(pixel) + 0.5) / float2(width, height);
    float4 world = mul(float4(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, depth, 1.0), scene.inverse_view_projection_);
    float3 world_position = world.xyz / world.w;

    RWTexture2D<float4> surface_base_color = ResourceDescriptorHeap[bindings.material_base_color_];
    RWTexture2D<uint> surface_normal_roughness = ResourceDescriptorHeap[bindings.material_normal_roughness_];
    RWTexture2D<uint> surface_tangent = ResourceDescriptorHeap[bindings.material_tangent_];
    float4 base_color = surface_base_color[pixel];
    uint normal_roughness = surface_normal_roughness[pixel];
    float3 surface_normal = OctNormalDecode(float2(normal_roughness&0xFFF, (normal_roughness>>12)&0xFFF) / 4095.0);
    float3 normal = surface_normal;

    float3 sample_positions[3];
    sample_positions[0] = world_position;
    float2 pixel_offsets[2] = { float2(1.0, 0.0), float2(0.0, 1.0) };
    for (uint offset_index = 0; offset_index < 2;offset_index++)
    {
        float2 offset_uv = (float2(pixel) + 0.5 + pixel_offsets[offset_index]) / float2(width, height);
        float4 offset_world = mul(float4(offset_uv.x * 2.0 - 1.0, 1.0 - offset_uv.y * 2.0, depth, 1.0), scene.inverse_view_projection_);
        float3 ray = offset_world.xyz / offset_world.w - scene.camera_position_.xyz;
        float facing = dot(ray, surface_normal);
        float hit = abs(facing) > 1e-6 ? dot(world_position - scene.camera_position_.xyz, surface_normal) / facing : 1.0;
        sample_positions[offset_index + 1] = scene.camera_position_.xyz + ray * hit;
    }

    StructuredBuffer<DecalStructuredBuffer> decals = ResourceDescriptorHeap[bindings.decal_list_];
    ConstantBuffer<DecalConstantBuffer> constants = ResourceDescriptorHeap[bindings.decal_constants_];
    bool changed = false;
    for (uint decal_index = 0; decal_index < constants.count_;decal_index++)
    {
        DecalStructuredBuffer decal = decals[decal_index];
        float3 local_position = mul(float4(world_position, 1.0), decal.inverse_).xyz;
        if (any(abs(local_position) > 0.5))
        {
            continue;
        }

        float facing = dot(surface_normal, -decal.forward_);
        float weight = saturate((facing - decal.cutoff_) / 0.1 + 1.0) * saturate((0.5 - local_position.z) * 10.0) * decal.opacity_;
        if(weight <= 0.0)
        {
            continue;
        }

        if (((decal.layers_ >> layer) & 1) == 0)
        {
            continue;
        }

        float3 object_normal = float3(dot(surface_normal, decal.right_), dot(surface_normal, decal.up_), dot(surface_normal, decal.forward_)) * decal.scale_;
        MaterialMappingCoordinate mappings[3];
        for (uint mapping_index = 0; mapping_index < 3;mapping_index++)
        {
            float3 sample_local = mul(float4(sample_positions[mapping_index], 1.0), decal.inverse_).xyz;
            float2 texcoord = float2(sample_local.x + 0.5, 0.5 - sample_local.y);
            mappings[mapping_index] = ResolveMaterialMapping(decal.mapping_, decal.tiling_, decal.sharpness_, texcoord, sample_local, object_normal, float3(1.0, 0.0, 0.0), float3(0.0, 1.0, 0.0), decal.scale_, sample_positions[mapping_index], surface_normal);
        }

        float coverage = weight;
        if (decal.texture_ != 0xFFFFFFFF)
        {
            Texture2D<float4> decal_texture = ResourceDescriptorHeap[decal.texture_];
            float4 color = SampleMaterialMappingGrad(decal_texture, sampler_linear_wrap, mappings[0], mappings[1], mappings[2]) * decal.color_;
            coverage = color.a * weight;
            base_color.rgb = lerp(base_color.rgb, color.rgb, coverage);
            base_color.a = lerp(base_color.a, 0.0, coverage);
        }

        if (decal.normal_ != 0xFFFFFFFF)
        {
            Texture2D<float4> normal_texture = ResourceDescriptorHeap[decal.normal_];
            float3 decal_normal = normal;
            if (decal.mapping_ == MATERIAL_MAPPING_TRIPLANAR_OBJECT)
            {
                float3 projection_normal = SampleNormalMappingGrad(normal_texture, sampler_linear_wrap, mappings[0], mappings[1], mappings[2]);
                decal_normal = normalize(decal.right_ * projection_normal.x + decal.up_ * projection_normal.y + decal.forward_ * projection_normal.z);
            }
            else if (decal.mapping_ == MATERIAL_MAPPING_TRIPLANAR_WORLD)
            {
                decal_normal = SampleNormalMappingGrad(normal_texture, sampler_linear_wrap, mappings[0], mappings[1], mappings[2]);
            }
            else
            {
                float3 tangent = normalize(decal.right_ - normal * dot(decal.right_, normal));
                float3 bitangent = cross(tangent, normal);
                float3 tangent_normal = SampleMaterialMappingGrad(normal_texture, sampler_linear_wrap, mappings[0], mappings[1], mappings[2]).xyz * 2.0 - 1.0;
                decal_normal = normalize(mul(tangent_normal, float3x3(tangent, bitangent, normal)));
            }
            normal = normalize(lerp(normal, decal_normal, coverage));
        }
        changed = true;
    }

    if(!changed)
    {
        return;
    }

    float3 tangent;
    float handedness;
    UnpackTangentAngle(surface_normal, surface_tangent[pixel] / 65535.0, tangent, handedness);
    tangent = normalize(tangent - normal * dot(tangent, normal));
    uint2 octahedral = uint2(saturate(OctNormalEncode(normal)) * 4095.0 + 0.5);
    surface_base_color[pixel] = base_color;
    surface_normal_roughness[pixel] = octahedral.x | (octahedral.y << 12) | (normal_roughness & 0xFF000000);
    surface_tangent[pixel] = uint(PackTangentAngle(normal, tangent, handedness) * 65535.0 + 0.5);
}