#pragma once

namespace SeedCore
{
	enum class LayerRelation :Uint8;

	struct EditorContext;

	class ImGuiTexture;

	class LayerSettingsPanel
	{
	public:
		LayerSettingsPanel(EditorContext& context, ImGuiTexture& imguiTexture);
		~LayerSettingsPanel() = default;

		void Draw();

		void Open();

	private:
		void DrawMatrixTab(LayerRelation relation);

	private:
		EditorContext& context_;

		ImGuiTexture& imguiTexture_;

		Bool open_ = false;
	};
}
