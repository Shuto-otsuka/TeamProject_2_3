#pragma once
#include <GraphicsEngine/RenderGraph/RenderName.h>
#include <GraphicsEngine/RenderGraph/RenderFormat.h>

namespace SeedCore
{
	enum class RenderResourceShape :Uint8
	{
		Texture2D,
		Texture2DArray,
		TextureCube,
		TextureCubeArray,
		Texture3D,
		StaticBuffer,
		DynamicBuffer,
		Constant,
		AccelerationStructure,
	};

	enum class RenderResourceScale :Uint8
	{
		Render,
		Display,
		Fixed,
	};

	struct RenderResourceDesc
	{
		RenderResourceShape shape_ = RenderResourceShape::Texture2D;

		RenderResourceScale scale_ = RenderResourceScale::Render;

		RenderFormat format_ = RenderFormat::Unknown;

		Uint32 divisor_ = 1;

		Uint32 width_ = 0;

		Uint32 height_ = 0;

		Uint32 depth_ = 1;

		Uint32 mipLevels_ = 1;

		Uint32 stride_ = 0;

		Uint32 count_ = 0;

		Uint32 heightDivisor_ = 0;

		NODISCARD static consteval RenderResourceDesc ScaledTexture(RenderFormat format, RenderResourceScale scale = RenderResourceScale::Render, Uint32 divisor = 1, Uint32 mipLevels = 1)
		{
			return RenderResourceDesc{ RenderResourceShape::Texture2D, scale, format, divisor, 0, 0, 1, mipLevels };
		}

		NODISCARD static consteval RenderResourceDesc ScaledTexture(RenderFormat format, RenderResourceScale scale, Uint32 widthDivisor, Uint32 heightDivisor, Uint32 mipLevels)
		{
			return RenderResourceDesc{ RenderResourceShape::Texture2D, scale, format, widthDivisor, 0, 0, 1, mipLevels, 0, 0, heightDivisor };
		}

		NODISCARD static consteval RenderResourceDesc FixedTexture(RenderFormat format, Uint32 width, Uint32 height, Uint32 mipLevels = 1)
		{
			return RenderResourceDesc{ RenderResourceShape::Texture2D, RenderResourceScale::Fixed, format, 1, width, height, 1, mipLevels };
		}

		NODISCARD static consteval RenderResourceDesc ScaledTextureArray(RenderFormat format, Uint32 arraySize, RenderResourceScale scale = RenderResourceScale::Render, Uint32 divisor = 1, Uint32 mipLevels = 1)
		{
			return RenderResourceDesc{ RenderResourceShape::Texture2DArray, scale, format, divisor, 0, 0, arraySize, mipLevels };
		}

		NODISCARD static consteval RenderResourceDesc FixedTextureArray(RenderFormat format, Uint32 arraySize, Uint32 width, Uint32 height, Uint32 mipLevels = 1)
		{
			return RenderResourceDesc{ RenderResourceShape::Texture2DArray, RenderResourceScale::Fixed, format, 1, width, height, arraySize, mipLevels };
		}

		NODISCARD static consteval RenderResourceDesc Cube(RenderFormat format, Uint32 size, Uint32 mipLevels = 1)
		{
			return RenderResourceDesc{ RenderResourceShape::TextureCube, RenderResourceScale::Fixed, format, 1, size, size, 6, mipLevels };
		}

		NODISCARD static consteval RenderResourceDesc CubeArray(RenderFormat format, Uint32 size, Uint32 cubeCount, Uint32 mipLevels = 1)
		{
			return RenderResourceDesc{ RenderResourceShape::TextureCubeArray, RenderResourceScale::Fixed, format, 1, size, size, 6 * cubeCount, mipLevels };
		}

		NODISCARD static consteval RenderResourceDesc Volume(RenderFormat format, RenderResourceScale scale, Uint32 divisor, Uint32 depth)
		{
			return RenderResourceDesc{ RenderResourceShape::Texture3D, scale, format, divisor, 0, 0, depth, 1 };
		}

		NODISCARD static consteval RenderResourceDesc FixedVolume(RenderFormat format, Uint32 width, Uint32 height, Uint32 depth)
		{
			return RenderResourceDesc{ RenderResourceShape::Texture3D, RenderResourceScale::Fixed, format, 1, width, height, depth, 1 };
		}

		NODISCARD static consteval RenderResourceDesc ScaledBuffer(Uint32 stride, Uint32 count, RenderResourceScale scale, Uint32 divisor, Uint32 depth = 1)
		{
			return RenderResourceDesc{ RenderResourceShape::StaticBuffer, scale, RenderFormat::Unknown, divisor, 0, 0, depth, 1, stride, count };
		}

		NODISCARD static consteval RenderResourceDesc FixedBuffer(Uint32 stride, Uint32 count)
		{
			return RenderResourceDesc{ RenderResourceShape::StaticBuffer, RenderResourceScale::Fixed, RenderFormat::Unknown, 1, 0, 0, 1, 1, stride, count };
		}

		NODISCARD static consteval RenderResourceDesc DynamicBuffer(Uint32 stride)
		{
			return RenderResourceDesc{ RenderResourceShape::DynamicBuffer, RenderResourceScale::Fixed, RenderFormat::Unknown, 1, 0, 0, 1, 1, stride, 0 };
		}

		NODISCARD static consteval RenderResourceDesc Constant(Uint32 size)
		{
			return RenderResourceDesc{ RenderResourceShape::Constant, RenderResourceScale::Fixed, RenderFormat::Unknown, 1, 0, 0, 1, 1, size, 1 };
		}

		NODISCARD static consteval RenderResourceDesc AccelerationStructure(Uint32 count)
		{
			return RenderResourceDesc{ RenderResourceShape::AccelerationStructure, RenderResourceScale::Fixed, RenderFormat::Unknown, 1, 0, 0, 1, 1, 0, count };
		}
	};

	enum class RenderResourceScope :Uint8
	{
		View,
		Frame,
	};

	enum class RenderResourceKind :Uint8
	{
		Contract,
		Internal,
		Accumulation,
		Fallback,
		Debug,
	};

	enum class RenderResourceLifetime :Uint8
	{
		Transient,
		Persistent,
		Imported,
		Upload,
	};

	class RenderResource
	{
	public:
		consteval RenderResource(std::string_view featureName, std::string_view resourceName, RenderResourceKind kind, const RenderResourceDesc& desc, RenderResourceScope scope, RenderResourceLifetime lifetime, const RenderResource* fallback = nullptr) :featureName_(featureName), resourceName_(resourceName), desc_(desc), scope_(scope), kind_(kind), lifetime_(lifetime), fallback_(fallback)
		{
			/// No Code
		}

		NODISCARD constexpr std::string_view FeatureName()const
		{
			return featureName_;
		}

		NODISCARD constexpr std::string_view ResourceName()const
		{
			return resourceName_;
		}

		NODISCARD constexpr const RenderResourceDesc& Desc()const
		{
			return desc_;
		}

		NODISCARD constexpr RenderResourceScope Scope()const
		{
			return scope_;
		}

		NODISCARD constexpr RenderResourceKind Kind()const
		{
			return kind_;
		}

		NODISCARD constexpr RenderResourceLifetime Lifetime()const
		{
			return lifetime_;
		}

		NODISCARD constexpr const RenderResource* Fallback()const
		{
			return fallback_;
		}

	public:
		constexpr Bool operator==(const RenderResource& other)const
		{
			return resourceName_ == other.resourceName_;
		}

		constexpr Bool operator!=(const RenderResource& other)const
		{
			return !(*this == other);
		}

	private:
		std::string_view featureName_;

		std::string_view resourceName_;

		RenderResourceDesc desc_;

		RenderResourceScope scope_ = RenderResourceScope::View;

		RenderResourceKind kind_ = RenderResourceKind::Internal;

		RenderResourceLifetime lifetime_ = RenderResourceLifetime::Transient;

		const RenderResource* fallback_ = nullptr;
	};
}
