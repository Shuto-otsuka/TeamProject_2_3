#include <Editor/Editor/Build/Exe/ExeProgress.h>

namespace SeedCore
{
	void ExeProgress::Stage(ExeStage stage)
	{
		stage_ = stage;
		progress_ = 0.0f;

		std::lock_guard<std::mutex> lock(mutex_);
		status_.clear();
		detail_.clear();
	}

	ExeStage ExeProgress::Stage()const
	{
		return stage_;
	}

	void ExeProgress::Progress(Float progress)
	{
		progress_ = progress;
	}

	Float ExeProgress::Progress()const
	{
		return progress_;
	}

	void ExeProgress::Status(std::string status)
	{
		std::lock_guard<std::mutex> lock(mutex_);
		status_ = std::move(status);
	}

	std::string ExeProgress::Status()const
	{
		std::lock_guard<std::mutex> lock(mutex_);
		return status_;
	}

	void ExeProgress::Detail(std::string detail)
	{
		std::lock_guard<std::mutex> lock(mutex_);
		detail_ = std::move(detail);
	}

	std::string ExeProgress::Detail()const
	{
		std::lock_guard<std::mutex> lock(mutex_);
		return detail_;
	}
}
