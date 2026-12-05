#pragma once
#include <GraphicsEngine/RenderGraph/RenderResource.h>

namespace SeedCore
{
	enum class RenderAccessType :Uint8
	{
		ShaderResource,
		UnorderedAccess,
		ConstantBuffer,
		RenderTarget,
		DepthWrite,
		DepthTest,
	};

	enum class RenderAccessVersion :Uint8
	{
		Current,
		Previous,
		Define,
		Modify,
		Accumulate,
	};

	class RenderAccess
	{
	public:
		NODISCARD static consteval RenderAccess Read(const RenderResource& resource)
		{
			return RenderAccess(resource, RenderAccessType::ShaderResource, RenderAccessVersion::Current);
		}

		NODISCARD static consteval RenderAccess History(const RenderResource& resource)
		{
			return RenderAccess(resource, RenderAccessType::ShaderResource, RenderAccessVersion::Previous);
		}

		NODISCARD static consteval RenderAccess Write(const RenderResource& resource)
		{
			return RenderAccess(resource, RenderAccessType::UnorderedAccess, RenderAccessVersion::Define);
		}

		NODISCARD static consteval RenderAccess Modify(const RenderResource& resource)
		{
			return RenderAccess(resource, RenderAccessType::UnorderedAccess, RenderAccessVersion::Modify);
		}

		NODISCARD static consteval RenderAccess Append(const RenderResource& resource)
		{
			return RenderAccess(resource, RenderAccessType::UnorderedAccess, RenderAccessVersion::Accumulate);
		}

		NODISCARD static consteval RenderAccess Constant(const RenderResource& resource)
		{
			return RenderAccess(resource, RenderAccessType::ConstantBuffer, RenderAccessVersion::Current);
		}

		NODISCARD static consteval RenderAccess Target(const RenderResource& resource)
		{
			return RenderAccess(resource, RenderAccessType::RenderTarget, RenderAccessVersion::Define);
		}

		NODISCARD static consteval RenderAccess DepthWrite(const RenderResource& resource)
		{
			return RenderAccess(resource, RenderAccessType::DepthWrite, RenderAccessVersion::Define);
		}

		NODISCARD static consteval RenderAccess DepthTest(const RenderResource& resource)
		{
			return RenderAccess(resource, RenderAccessType::DepthTest, RenderAccessVersion::Current);
		}

		NODISCARD consteval RenderAccess As(std::string_view alias)const
		{
			RenderAccess access = *this;
			access.alias_ = alias;
			return access;
		}

		NODISCARD constexpr const RenderResource& Resource()const
		{
			return *resource_;
		}

		NODISCARD constexpr RenderAccessType Type()const
		{
			return type_;
		}

		NODISCARD constexpr RenderAccessVersion Version()const
		{
			return version_;
		}

		NODISCARD constexpr std::string_view Alias()const
		{
			return alias_;
		}

	private:
		consteval RenderAccess(const RenderResource& resource, RenderAccessType type, RenderAccessVersion version) :resource_(&resource), type_(type), version_(version)
		{
			/// No Code
		}

	private:
		const RenderResource* resource_ = nullptr;

		RenderAccessType type_ = RenderAccessType::ShaderResource;

		RenderAccessVersion version_ = RenderAccessVersion::Current;

		std::string_view alias_;
	};
}