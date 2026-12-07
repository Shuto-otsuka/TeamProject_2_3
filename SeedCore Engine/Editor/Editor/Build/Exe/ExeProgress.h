#pragma once

namespace SeedCore
{
	enum class ExeStage :Uint8
	{
		Idle,
		Bake,
		Compile,
		Package,
	};

	class ExeProgress
	{
	public:
		void Stage(ExeStage stage);

		NODISCARD ExeStage Stage()const;

		void Progress(Float progress);

		NODISCARD Float Progress()const;

		void Status(std::string status);

		NODISCARD std::string Status()const;

		void Detail(std::string detail);

		NODISCARD std::string Detail()const;

	private:
		std::atomic<ExeStage> stage_ = ExeStage::Idle;

		std::atomic<Float> progress_ = 0.0f;

		mutable std::mutex mutex_;

		std::string status_;

		std::string detail_;
	};
}
