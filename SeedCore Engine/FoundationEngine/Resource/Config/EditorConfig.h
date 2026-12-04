#pragma once

namespace SeedCore
{
	struct SEEDCORE_API EditorConfig
	{
		Vector3 cameraEye_ = Vector3(0.0f, 0.0f, -10.0f);

		Vector3 cameraFocus_ = Vector3::Zero;

		Vector3 cameraUp_ = Vector3::Up;

		Float cameraFov_ = 60.0f;

		Float cameraMoveSpeed_ = 10.0f;

		Float cameraRotateSpeed_ = 0.15f;

		Float cameraScrollSpeed_ = 5.0f;

		Float cameraPanSpeed_ = 0.02f;

		Float cameraShiftSpeedMultiplier_ = 3.0f;

		Float fontScale_ = 1.0f;

		String lastScenePath_;

		String atomCraftPath_;

		String acfPath_;

		Bool Initialize();

		void Load(const std::filesystem::path& path = "../Editor/Config/EditorConfig.sc");

		void Save(const std::filesystem::path& path = "../Editor/Config/EditorConfig.sc")const;
	};
}
