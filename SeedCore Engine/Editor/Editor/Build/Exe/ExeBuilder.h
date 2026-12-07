#pragma once
#include <Editor/Editor/Build/Exe/ExeBaker.h>
#include <Editor/Editor/Build/Exe/ExeCompiler.h>
#include <Editor/Editor/Build/Exe/ExePackager.h>
#include <Editor/Editor/Build/Exe/ExeProgress.h>

namespace SeedCore
{
	class ResourceCache;

	class ExeBuilder
	{
	public:
		struct Result
		{
			Bool success_ = false;

			std::string log_;

			DynamicArray<std::string> warnings_;
		};

	public:
		~ExeBuilder();

		void Build(ResourceCache& resourceCache);

		void Update(ResourceCache& resourceCache);

		NODISCARD const ExeProgress& Progress()const;

		NODISCARD Bool ConsumeResult(Result& result);

	private:
		ExeProgress progress_;

		ExeBaker baker_;

		ExeCompiler compiler_;

		ExePackager packager_;

		std::thread thread_;

		std::mutex resultMutex_;

		std::optional<Result> result_;
	};
}
