#include <GraphicsEngine/PostProcess/Wiper/WiperFeature.h>
#include <GraphicsEngine/PostProcess/Wiper/WiperStage.h>
#include <GraphicsEngine/PostProcess/Wiper/Wiper.h>
#include <GraphicsEngine/RenderGraph/RenderFeatureRegistry.h>
#include <GraphicsEngine/RenderGraph/RenderScene.h>
#include <GraphicsEngine/RenderGraph/RenderUpload.h>
#include <GraphicsEngine/Resource/GraphicsResourceSystem.h>
#include <GraphicsEngine/Texture/TextureStreaming.h>
#include <FoundationEngine/World/ECS/Query/Query.h>
#include <FoundationEngine/World/ECS/Component/Active.h>

namespace SeedCore
{
	REGISTER_RENDER_FEATURE(WiperFeature, ResolveStage);

	void WiperFeature::Create(RenderDevice& renderDevice)
	{
		resolvePipeline_.Create(renderDevice);
	}

	void WiperFeature::Gather(const RenderScene& renderScene, RenderFrame& renderFrame)
	{
		++frame_;
		enabled_ = false;
		if (!renderScene.world_)
		{
			return;
		}

		TextureStreaming* textureStreaming = renderScene.resource_ ? renderScene.resource_->textureStreaming_.get() : nullptr;
		auto textureIndex = [&](Uint32 textureID) -> Uint
			{
				if (textureID == 0 || !textureStreaming)
				{
					return SC_INVALID;
				}
				return textureStreaming->GetID(textureID, frame_);
			};

		Bool found = false;
		Query<Read<Active>, Read<Wiper>> query(*renderScene.world_);
		query.ForEach([&](const Active& active, const Wiper& wiper)
			{
				if (found || !active.active_)
				{
					return;
				}
				found = true;
				enabled_ = wiper.invert_ ? wiper.progress_ < 1.0f : wiper.progress_>0.0f;
				if (!enabled_)
				{
					return;
				}
				constants_.progress_ = wiper.progress_;
				constants_.softness_ = wiper.softness_;
				constants_.angle_ = ToRadians(wiper.angle_);
				constants_.cell_ = wiper.cell_;
				constants_.center_ = wiper.center_;
				constants_.rule_ = static_cast<Uint>(wiper.rule_);
				constants_.pattern_ = static_cast<Uint>(wiper.pattern_);
				constants_.invert_ = wiper.invert_ ? 1u : 0u;
				constants_.ruleTexture_ = wiper.rule_ == WiperRule::Texture ? textureIndex(wiper.ruleTextureID_) : SC_INVALID;
				constants_.patternTexture_ = wiper.cell_ > 0.0f && wiper.pattern_ == WiperPattern::Texture ? textureIndex(wiper.patternTextureID_) : SC_INVALID;
				constants_.coverTexture_ = textureIndex(wiper.coverTextureID_);
				constants_.color_ = { wiper.color_.r, wiper.color_.g, wiper.color_.b, wiper.color_.a };
			});
	}

	void WiperFeature::Prepare(const RenderFrame& renderFrame, RenderUpload& renderUpload)
	{
		if (enabled_)
		{
			renderUpload.Write(Constants, RenderViewKind::Game, std::span<const WiperConstantBuffer>(&constants_, 1));
		}
	}
}