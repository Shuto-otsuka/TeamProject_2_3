#pragma once
#include <FoundationEngine/World/Layer/LayerRegistry.h>

namespace SeedCore
{
	enum class LayerRelation :Uint8
	{
		Collide,
		Sticker,
		Count,
	};

	class LayerMatrix
	{
	public:
		SEEDCORE_API static void Link(LayerRelation relation, Size source, Size target);

		SEEDCORE_API static void Unlink(LayerRelation relation, Size source, Size target);

		NODISCARD SEEDCORE_API static Bool Linked(LayerRelation relation, Size source, Size target);

		NODISCARD SEEDCORE_API static Bool Mutual(LayerRelation relation);

		NODISCARD SEEDCORE_API static Uint32 Mask(LayerRelation relation, Size source);

	public:
		template<typename Archive>
		static void Save(Archive& archive)
		{
			DynamicArray<Uint32> entries;
			entries.reserve(static_cast<Size>(LayerRelation::Count) * LayerRegistry::LayerCount);
			for (const StaticArray<Uint32, LayerRegistry::LayerCount>& rows : rows_)
			{
				for (Uint32 row : rows)
				{
					entries.push_back(row);
				}
			}
			archive.Field("links", entries);
		}

		template<typename Archive>
		static void Load(Archive& archive)
		{
			for (StaticArray<Uint32, LayerRegistry::LayerCount>& rows : rows_)
			{
				rows.fill(0xFFFFFFFFu);
			}

			DynamicArray<Uint32> entries;
			if (!archive.TryField("links", entries))
			{
				return;
			}

			Size count = Min(entries.size(), static_cast<Size>(LayerRelation::Count) * LayerRegistry::LayerCount);
			for (Size index = 0;index < count;++index)
			{
				rows_[index / LayerRegistry::LayerCount][index % LayerRegistry::LayerCount] = entries[index];
			}
		}

	private:
		static StaticArray<StaticArray<Uint32, LayerRegistry::LayerCount>, static_cast<Size>(LayerRelation::Count)> rows_;
	};
}
