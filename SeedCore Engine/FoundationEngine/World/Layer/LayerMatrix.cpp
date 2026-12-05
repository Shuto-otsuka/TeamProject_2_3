#include <FoundationEngine/World/Layer/LayerMatrix.h>

namespace SeedCore
{
	StaticArray<StaticArray<Uint32, LayerRegistry::LayerCount>, static_cast<Size>(LayerRelation::Count)> LayerMatrix::rows_ = []()
		{
			StaticArray<StaticArray<Uint32, LayerRegistry::LayerCount>, static_cast<Size>(LayerRelation::Count)> rows;
			for (StaticArray<Uint32, LayerRegistry::LayerCount>& row : rows)
			{
				row.fill(0xFFFFFFFFu);
			}
			return rows;
		}();

	void LayerMatrix::Link(LayerRelation relation, Size source, Size target)
	{
		if (relation >= LayerRelation::Count || source >= LayerRegistry::LayerCount || target >= LayerRegistry::LayerCount)
		{
			return;
		}

		StaticArray<Uint32, LayerRegistry::LayerCount>& rows = rows_[static_cast<Size>(relation)];
		rows[source] |= 1u << static_cast<Uint32>(target);
		if (LayerMatrix::Mutual(relation))
		{
			rows[target] |= 1u << static_cast<Uint32>(source);
		}
	}

	void LayerMatrix::Unlink(LayerRelation relation, Size source, Size target)
	{
		if (relation >= LayerRelation::Count || source >= LayerRegistry::LayerCount || target >= LayerRegistry::LayerCount)
		{
			return;
		}

		StaticArray<Uint32, LayerRegistry::LayerCount>& rows = rows_[static_cast<Size>(relation)];
		rows[source] &= ~(1u << static_cast<Uint32>(target));
		if (LayerMatrix::Mutual(relation))
		{
			rows[target] &= ~(1u << static_cast<Uint32>(source));
		}
	}

	Bool LayerMatrix::Linked(LayerRelation relation, Size source, Size target)
	{
		if (relation >= LayerRelation::Count || source >= LayerRegistry::LayerCount || target >= LayerRegistry::LayerCount)
		{
			return true;
		}

		return (rows_[static_cast<Size>(relation)][source] & (1u << static_cast<Uint32>(target))) != 0;
	}

	Bool LayerMatrix::Mutual(LayerRelation relation)
	{
		switch (relation)
		{
		case LayerRelation::Collide:
			return true;
		case LayerRelation::Sticker:
			return false;
		case LayerRelation::Count:
			return false;
		}
		return false;
	}

	Uint32 LayerMatrix::Mask(LayerRelation relation, Size source)
	{
		if (relation >= LayerRelation::Count || source >= LayerRegistry::LayerCount)
		{
			return 0xFFFFFFFFu;
		}

		return rows_[static_cast<Size>(relation)][source];
	}

}
