#include <Editor/Editor/Build/Exe/ExeBuilder.h>

namespace SeedCore
{
	ExeBuilder::~ExeBuilder()
	{
		if (thread_.joinable())
		{
			thread_.join();
		}
	}

	void ExeBuilder::Build(ResourceCache& resourceCache)
	{
		if (progress_.Stage() != ExeStage::Idle)
		{
			return;
		}

		if (thread_.joinable())
		{
			thread_.join();
		}

		baker_.Collect(resourceCache);
		progress_.Stage(ExeStage::Bake);
	}

	void ExeBuilder::Update(ResourceCache& resourceCache)
	{
		if (progress_.Stage() != ExeStage::Bake)
		{
			return;
		}

		std::string log;
		if (baker_.Bake(resourceCache, progress_, log))
		{
			return;
		}

		baker_.Reload(resourceCache);

		if (!log.empty())
		{
			{
				std::lock_guard<std::mutex> lock(resultMutex_);
				result_ = Result{ false, std::move(log), {} };
			}
			progress_.Stage(ExeStage::Idle);
			return;
		}

		progress_.Stage(ExeStage::Compile);

		thread_ = std::thread([this]()
			{
				Result result;
				result.success_ = compiler_.Compile(progress_, result.log_);
				if (result.success_)
				{
					progress_.Stage(ExeStage::Package);
					result.success_ = packager_.Package(progress_, result.log_, result.warnings_);
				}

				{
					std::lock_guard<std::mutex> lock(resultMutex_);
					result_ = std::move(result);
				}

				progress_.Stage(ExeStage::Idle);
			});
	}

	const ExeProgress& ExeBuilder::Progress()const
	{
		return progress_;
	}

	Bool ExeBuilder::ConsumeResult(Result& result)
	{
		std::lock_guard<std::mutex> lock(resultMutex_);
		if (!result_)
		{
			return false;
		}

		result = std::move(*result_);
		result_.reset();
		return true;
	}
}
