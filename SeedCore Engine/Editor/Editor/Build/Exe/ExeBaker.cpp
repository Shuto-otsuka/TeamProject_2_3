#include <Editor/Editor/Build/Exe/ExeBaker.h>
#include <Editor/Editor/Build/Exe/ExeProgress.h>
#include <FoundationEngine/File/FileLocator.h>
#include <FoundationEngine/Resource/Asset/Asset.h>
#include <FoundationEngine/Resource/ResourceCache.h>

namespace SeedCore
{
	void ExeBaker::Collect(ResourceCache& resourceCache)
	{
		targets_.clear();
		overwritten_.clear();
		index_ = 0;

		for (const auto& [assetID, record] : resourceCache.Records())
		{
			std::string cacheExtension;
			switch (record.type_)
			{
			case AssetType::Texture:
				cacheExtension = ".texture";
				break;
			case AssetType::Model:
				cacheExtension = ".crister";
				break;
			case AssetType::Effekseer:
				cacheExtension = ".effekseer";
				break;
			case AssetType::Audio:
				cacheExtension = ".audio";
				break;
			case AssetType::Movie:
				cacheExtension = ".movie";
				break;
			case AssetType::Skymap:
				cacheExtension = ".skymap";
				break;
			default:
				break;
			}

			std::filesystem::path sourcePath(record.fullpath_.view());
			std::string extension = sourcePath.extension().string();
			std::ranges::transform(extension, extension.begin(), [](Uchar c) { return static_cast<Char>(std::tolower(c)); });
			if (cacheExtension.empty() || extension == cacheExtension || extension == ".awb")
			{
				continue;
			}

			std::filesystem::path cachePath = sourcePath;
			cachePath.replace_extension(cacheExtension);
			std::error_code errorCode;
			if (std::filesystem::exists(cachePath, errorCode) && std::filesystem::last_write_time(cachePath, errorCode) >= std::filesystem::last_write_time(sourcePath, errorCode))
			{
				continue;
			}

			targets_.push_back(assetID);
		}
	}

	Bool ExeBaker::Bake(ResourceCache& resourceCache, ExeProgress& progress, std::string& log)
	{
		if (index_ >= targets_.size())
		{
			return false;
		}

		Uint32 assetID = targets_[index_];
		AssetRecord* record = resourceCache.Record(assetID);
		Asset* resource = record ? resourceCache.Resource(record->type_) : nullptr;
		String path = record ? record->path_ : String();

		DynamicArray<String> writtenPaths;
		if (!resource || !resource->Generate(AssetContext{ resourceCache, LoadThread::Main }, assetID, writtenPaths))
		{
			log = std::format("キャッシュの生成に失敗しました: {}", path.c_str());
			return false;
		}

		for (const String& writtenPath : writtenPaths)
		{
			std::string relativePath = std::filesystem::relative(std::filesystem::path(writtenPath.view()), FileLocator::EngineRoot()).generic_string();
			Uint32 id = resourceCache.Find(String(relativePath));
			AssetRecord* written = id == 0 ? nullptr : resourceCache.Record(id);
			if (written && written->path_ == String(relativePath))
			{
				overwritten_.push_back(id);
			}
		}

		++index_;
		progress.Progress(static_cast<Float>(index_) / static_cast<Float>(targets_.size()));
		progress.Status(std::format("キャッシュ {} / {}", index_, targets_.size()));
		progress.Detail(path.c_str());
		return index_ < targets_.size();
	}

	void ExeBaker::Reload(ResourceCache& resourceCache)
	{
		resourceCache.Reload();
		for (Uint32 id : overwritten_)
		{
			resourceCache.Reload(id);
		}
		overwritten_.clear();
	}
}