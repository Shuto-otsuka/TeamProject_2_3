#include <GraphicsEngine/Decal/DecalFeature.h>
#include <GraphicsEngine/Decal/DecalStage.h>
#include <GraphicsEngine/Decal/Sticker.h>
#include <GraphicsEngine/RenderGraph/RenderFeatureRegistry.h>
#include <GraphicsEngine/RenderGraph/RenderScene.h>
#include <GraphicsEngine/RenderGraph/RenderUpload.h>
#include <GraphicsEngine/Resource/GraphicsResourceSystem.h>
#include <GraphicsEngine/Texture/TextureStreaming.h>
#include <FoundationEngine/World/ECS/Query/Query.h>
#include <FoundationEngine/World/ECS/Component/Active.h>
#include <FoundationEngine/World/Layer/LayerMatrix.h>
#include <FoundationEngine/World/WorldAccessor.h>

namespace SeedCore
{
	REGISTER_RENDER_FEATURE(DecalFeature, ResolveStage);

	void DecalFeature::Create(RenderDevice& device)
	{
		resolvePipeline_.Create(device);
	}

	void DecalFeature::Gather(const RenderScene& scene, RenderFrame& frame)
	{
		++frame_;
		decals_.clear();
		constants_ = DecalConstantBuffer{};
		if (!scene.world_)
		{
			return;
		}
		World& world = *scene.world_;

		TextureStreaming* textureStreaming = scene.resource_ ? scene.resource_->textureStreaming_.get() : nullptr;
		auto textureIndex = [&](Uint32 textureID) -> Uint32
			{
				if (textureID == 0 || !textureStreaming)
				{
					return SC_INVALID;
				}
				return textureStreaming->GetID(textureID, frame_);
			};

		Query<Read<Active>, Read<Sticker>> query(world);
		query.ForEach([&](EntityID entityID, const Active& active, const Sticker& sticker)
			{
				if (!active.active_ || (sticker.textureID_ == 0 && sticker.normalTextureID_ == 0))
				{
					return;
				}
				Actor actor = WorldAccessor::Make(world, entityID);
				if (!actor)
				{
					return;
				}

				Matrix boxMatrix = Matrix::CreateScale(1.0f, 1.0f, sticker.depth_) * Matrix::CreateTranslation(0.0f, 0.0f, sticker.depth_ * 0.5f) * actor.WorldMatrix();
				Vector3 right = Vector3::TransformDirection(Vector3::Right, boxMatrix);
				Vector3 up = Vector3::TransformDirection(Vector3::Up, boxMatrix);
				Vector3 forward = Vector3::TransformDirection(Vector3::Forward, boxMatrix);

				DecalStructuredBuffer decal{};
				decal.inverse_ = boxMatrix.Invert();
				decal.scale_ = Vector3(right.Length(), up.Length(), forward.Length());
				right.Normalize();
				up.Normalize();
				forward.Normalize();
				decal.right_ = right;
				decal.up_ = up;
				decal.forward_ = forward;
				decal.tiling_ = sticker.tiling_;
				decal.sharpness_ = sticker.sharpness_;
				decal.cutoff_ = Cos(ToRadians(180.0f - sticker.fade_));
				decal.opacity_ = sticker.opacity_;
				decal.color_ = sticker.color_;
				decal.mapping_ = static_cast<Uint32>(sticker.mapping_);
				decal.texture_ = textureIndex(sticker.textureID_);
				decal.normal_ = textureIndex(sticker.normalTextureID_);
				decal.order_ = sticker.order_;
				decal.layers_ = LayerMatrix::Mask(LayerRelation::Sticker, actor.Layer());
				decals_.push_back(decal);
			});

		std::ranges::stable_sort(decals_, [](const DecalStructuredBuffer& a, const DecalStructuredBuffer& b) { return a.order_ < b.order_; });
		constants_.count_ = static_cast<Uint32>(decals_.size());
	}

	void DecalFeature::Prepare(const RenderFrame& frame, RenderUpload& upload)
	{
		if (!decals_.empty())
		{
			upload.Write(List, RenderViewKind::Game, std::span<const DecalStructuredBuffer>(decals_));
		}
		upload.Write(Constants, RenderViewKind::Game, std::span<const DecalConstantBuffer>(&constants_, 1));
	}
}