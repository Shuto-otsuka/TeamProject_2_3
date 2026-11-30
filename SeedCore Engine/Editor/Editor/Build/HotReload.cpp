#include <Editor/Editor/Build/HotReload.h>
#include <FoundationEngine/File/FileDirectory.h>
#include <FoundationEngine/File/FileLocator.h>
#include <FoundationEngine/Log/Warning.h>
#include <FoundationEngine/Log/Notice.h>
#include <FoundationEngine/Plugin/PluginHost.h>
#include <FoundationEngine/Plugin/PluginModule.h>
#include <FoundationEngine/Bridge/CsharpHost.h>
#include <FoundationEngine/Time/GameTimer.h>
#include <FoundationEngine/World/World.h>

namespace SeedCore
{
	/**
	* [JP]
	* 動いているビルドのハンドルを閉じる。
	*
	* @brief  デストラクタ
	*
	* [EN]
	* Closes the handles of any running build.
	*
	* @brief  Destructor
	*/
	HotReload::~HotReload()
	{
		for (BuildTask* task : { &cplusplusBuild_, &csharpBuild_ })
		{
			if (task->process_)
			{
				CloseHandle(task->process_);
			}
			if (task->outputPipe_)
			{
				CloseHandle(task->outputPipe_);
			}
		}
	}

	/**
	* [JP]
	* 使うホストを受け取り、C# が最新かどうかを調べておく。
	*
	* @brief  使えるようにする
	* @param  pluginHost C++ の DLL を読み込むホスト
	* @param  csharpHost C# を読み込むホスト
	* @return 常に true
	*
	* [EN]
	* Takes the hosts to use and checks whether C# is up to date.
	*
	* @brief  Makes it ready to use
	* @param  pluginHost Host that loads the C++ DLL
	* @param  csharpHost Host that loads C#
	* @return Always true
	*/
	Bool HotReload::Initialize(PluginHost& pluginHost, CsharpHost& csharpHost)
	{
		pluginHost_ = &pluginHost;
		userProjectPlugin_ = pluginHost.Find("UserProject.Cplusplus");
		csharpHost_ = &csharpHost;

		/// [JP] C# の DLL がソースより新しければ、起動直後にビルドしないようにする
		/// [EN] If the C# DLL is newer than the source, skip the build right after startup
		std::filesystem::path csharpAssembly = FileDirectory::ExecutableDirectory().parent_path() / "Csharp" / "UserProject.Csharp.dll";
		Uint64 csharpSourceWriteTime = Scan(true);
		if (WriteTime(csharpAssembly) >= csharpSourceWriteTime)
		{
			csharpBuild_.triggered_ = csharpSourceWriteTime;
		}
		return true;
	}

	/**
	* [JP]
	* 毎フレーム呼ぶ。ビルドの様子を見て、変更があればビルドし、終わったら読み込み直す。
	*
	* @brief  毎フレームの更新
	* @param  world 読み込み直す先のワールド
	*
	* [EN]
	* Called every frame. Checks the builds, starts one on changes and reloads when it finishes.
	*
	* @brief  Per-frame update
	* @param  world World to reload into
	*/
	void HotReload::Tick(World& world)
	{
		/// [JP] 動いているビルドが終わったかを見る
		/// [EN] Check whether the running builds have finished
		Poll(cplusplusBuild_, "UserProject");
		Poll(csharpBuild_, "UserProject (C#)");

		Uint64 nowTick = GetTickCount64();

		/// [JP] C++ のソースが変わって落ち着いたらビルドする
		/// [EN] Build C++ once its source has changed and settled
		if (!cplusplusBuild_.process_ && nowTick - cplusplusBuild_.scanTick_ >= scanInterval_)
		{
			cplusplusBuild_.scanTick_ = nowTick;
			if (Settled(cplusplusBuild_, Scan(false), nowTick))
			{
				TriggerCplusplusBuild();
			}
		}

		/// [JP] C# も同じように見る
		/// [EN] Check C# the same way
		if (csharpHost_ && !csharpBuild_.process_ && nowTick - csharpBuild_.scanTick_ >= scanInterval_)
		{
			csharpBuild_.scanTick_ = nowTick;
			if (Settled(csharpBuild_, Scan(true), nowTick))
			{
				TriggerCsharpBuild();
			}
		}

		/// [JP] C++ の読み込み直し。再生中は止めるまで待つ
		/// [EN] Reload C++. While playing, wait until play stops
		if (cplusplusBuild_.reloadRequested_ && world.GetService<GameTimer>()->Playing())
		{
			if (!cplusplusReloadDeferred_)
			{
				SC_LOG_NOTICE("ホットリロード: 再生中のため、UserProject のリロードは再生を止めたときに行います。");
				cplusplusReloadDeferred_ = true;
			}
		}
		else if (cplusplusBuild_.reloadRequested_)
		{
			cplusplusBuild_.reloadRequested_ = false;
			cplusplusReloadDeferred_ = false;

			if (!userProjectPlugin_ && pluginHost_)
			{
				userProjectPlugin_ = pluginHost_->Find("UserProject.Cplusplus");
			}

			if (pluginHost_ && userProjectPlugin_)
			{
				pluginHost_->ReloadModule(world, *userProjectPlugin_);
			}
		}

		/// [JP] C# の読み込み直し。こちらも再生中は待つ
		/// [EN] Reload C#. This also waits while playing
		if (csharpBuild_.reloadRequested_)
		{
			if (world.GetService<GameTimer>()->Playing())
			{
				if (!csharpReloadDeferred_)
				{
					SC_LOG_NOTICE("ホットリロード: 再生中のため、C# スクリプトのリロードは再生を止めたときに行います。");
					csharpReloadDeferred_ = true;
				}
			}
			else
			{
				csharpBuild_.reloadRequested_ = false;
				csharpReloadDeferred_ = false;
				csharpHost_->Reload(world);
			}
		}
	}

	/**
	* [JP]
	* UserProject のフォルダを返す。
	*
	* @brief  UserProject のフォルダ
	* @return UserProject のフォルダのパス
	*
	* [EN]
	* Returns the UserProject folder.
	*
	* @brief  UserProject folder
	* @return Path of the UserProject folder
	*/
	std::filesystem::path HotReload::SourceDirectory()
	{
		return FileLocator::ProjectRoot();
	}

	/**
	* [JP]
	* UserProject の C++ プロジェクトファイルを返す。
	*
	* @brief  C++ プロジェクトファイル
	* @return .vcxproj のパス
	*
	* [EN]
	* Returns the UserProject C++ project file.
	*
	* @brief  C++ project file
	* @return Path of the .vcxproj
	*/
	std::filesystem::path HotReload::VcxprojPath()
	{
		return SourceDirectory() / "UserProject.Cplusplus.vcxproj";
	}

	/**
	* [JP]
	* UserProject の C# プロジェクトファイルを返す。
	*
	* @brief  C# プロジェクトファイル
	* @return .csproj のパス
	*
	* [EN]
	* Returns the UserProject C# project file.
	*
	* @brief  C# project file
	* @return Path of the .csproj
	*/
	std::filesystem::path HotReload::CsprojPath()
	{
		return SourceDirectory() / "UserProject.Csharp.csproj";
	}

	/**
	* [JP]
	* ファイルを最後に書き換えた時刻を返す。
	*
	* @brief  最終更新時刻
	* @param  path 調べるファイル
	* @return 更新時刻。読めなければ 0
	*
	* [EN]
	* Returns when the file was last written.
	*
	* @brief  Last write time
	* @param  path File to check
	* @return Write time, or 0 if it can't be read
	*/
	Uint64 HotReload::WriteTime(const std::filesystem::path& path)
	{
		WIN32_FILE_ATTRIBUTE_DATA attributeData{};
		if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &attributeData))
		{
			return 0;
		}

		/// [JP] 上下 32 ビットに分かれた時刻を 1 つの数にまとめる
		/// [EN] Join the time split into upper and lower 32 bits into one number
		ULARGE_INTEGER writeTime{};
		writeTime.LowPart = attributeData.ftLastWriteTime.dwLowDateTime;
		writeTime.HighPart = attributeData.ftLastWriteTime.dwHighDateTime;
		return writeTime.QuadPart;
	}

	/**
	* [JP]
	* UserProject のソースを全部見て、一番新しい更新時刻を返す。
	* 自動で作られるファイルは見ない。
	*
	* @brief  ソースの一番新しい更新時刻
	* @param  csharp true なら .cs、false なら C++ のファイルを見る
	* @return 一番新しい更新時刻。見られなければ 0
	*
	* [EN]
	* Looks at every UserProject source file and returns the newest write time.
	* Skips generated files.
	*
	* @brief  Newest write time of the source
	* @param  csharp True to look at .cs files, false for C++ files
	* @return Newest write time, or 0 if the folder can't be read
	*/
	Uint64 HotReload::Scan(Bool csharp)
	{
		std::error_code errorCode;
		std::filesystem::path sourceDirectory = SourceDirectory();

		Uint64 newest = 0;

		auto iterator = std::filesystem::recursive_directory_iterator(sourceDirectory, std::filesystem::directory_options::skip_permission_denied, errorCode);
		if (errorCode)
		{
			return 0;
		}

		for (const std::filesystem::directory_entry& entry : iterator)
		{
			if (!entry.is_regular_file(errorCode))
			{
				continue;
			}

			/// [JP] 見る言語の拡張子だけを残す
			/// [EN] Keep only the extensions of the language being watched
			std::filesystem::path extension = entry.path().extension();
			if (csharp)
			{
				if (extension != L".cs")
				{
					continue;
				}
			}
			else if (extension != L".cpp" && extension != L".h" && extension != L".hpp")
			{
				continue;
			}

			/// [JP] 自動で作られるファイルはビルドのたびに変わるので見ない
			/// [EN] Generated files change on every build, so skip them
			std::wstring fileName = entry.path().filename().wstring();
			if (fileName.ends_with(L".generated.cpp") || fileName.ends_with(L".generated.cs"))
			{
				continue;
			}

			Uint64 writeTime = WriteTime(entry.path());
			if (writeTime > newest)
			{
				newest = writeTime;
			}
		}

		return newest;
	}

	/**
	* [JP]
	* 更新時刻がしばらく変わらなかったかを調べる。
	* 保存の途中でビルドしないように、少し待ってから true を返す。
	*
	* @brief  変更が落ち着いたか
	* @param  task       調べるビルド
	* @param  writeTime  今の一番新しい更新時刻
	* @param  nowTick    今の時刻 (ミリ秒)
	* @return ビルドを始めてよければ true
	*
	* [EN]
	* Checks whether the write time has stayed the same for a while.
	* Waits a little before returning true so a build doesn't start mid-save.
	*
	* @brief  Whether the changes have settled
	* @param  task       Build to check
	* @param  writeTime  Current newest write time
	* @param  nowTick    Current time (milliseconds)
	* @return True if the build may start
	*/
	Bool HotReload::Settled(BuildTask& task, Uint64 writeTime, Uint64 nowTick)
	{
		/// [JP] 変更がない、またはもうビルドした時刻なら何もしない
		/// [EN] Nothing to do if there is no change or it was already built
		if (writeTime == 0 || writeTime == task.triggered_)
		{
			return false;
		}

		/// [JP] 時刻が変わったら、そこから待ち直す
		/// [EN] If the time changed, start waiting again from now
		if (writeTime != task.pending_)
		{
			task.pending_ = writeTime;
			task.stableTick_ = nowTick;
			return false;
		}

		if (nowTick - task.stableTick_ < stableWindow_)
		{
			return false;
		}

		task.triggered_ = writeTime;
		return true;
	}

	/**
	* [JP]
	* vswhere を使って MSBuild.exe の場所を探す。
	*
	* @brief  MSBuild を探す
	* @return MSBuild.exe のパス。見つからなければ空
	*
	* [EN]
	* Finds MSBuild.exe using vswhere.
	*
	* @brief  Finds MSBuild
	* @return Path of MSBuild.exe, or empty if not found
	*/
	std::filesystem::path HotReload::FindMSBuild()
	{
		std::filesystem::path vswhere = FileLocator::EngineRoot() / "Tools" / "Build" / "vswhere.exe";
		if (!std::filesystem::exists(vswhere))
		{
			return {};
		}

		std::wstring commandLine = std::format(L"\"{}\" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\\**\\Bin\\MSBuild.exe", vswhere.wstring());

		/// [JP] vswhere の出力を受け取るパイプを作る
		/// [EN] Create a pipe to receive the vswhere output
		SECURITY_ATTRIBUTES securityAttributes{};
		securityAttributes.nLength = static_cast<DWORD>(sizeof(securityAttributes));
		securityAttributes.bInheritHandle = TRUE;

		HANDLE readPipe = nullptr;
		HANDLE writePipe = nullptr;
		if (!CreatePipe(&readPipe, &writePipe, &securityAttributes, 0))
		{
			return {};
		}
		SetHandleInformation(readPipe, HANDLE_FLAG_INHERIT, 0);

		/// [JP] 出力をパイプに流すようにして、窓を出さずに vswhere を動かす
		/// [EN] Run vswhere without a window, sending its output into the pipe
		STARTUPINFOW startupInfo{};
		startupInfo.cb = static_cast<DWORD>(sizeof(startupInfo));
		startupInfo.dwFlags |= STARTF_USESTDHANDLES;
		startupInfo.hStdOutput = writePipe;
		startupInfo.hStdError = writePipe;

		PROCESS_INFORMATION processInfo{};

		DynamicArray<Wchar> mutableCommandLine(commandLine.begin(), commandLine.end());
		mutableCommandLine.push_back(L'\0');

		Bool created = static_cast<Bool>(CreateProcessW(nullptr, mutableCommandLine.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &startupInfo, &processInfo));
		CloseHandle(writePipe);

		std::filesystem::path result;

		if (created)
		{
			/// [JP] 終わるまで出力を全部読む
			/// [EN] Read all of the output until it finishes
			std::string output;
			Char readBuffer[512]{};
			DWORD bytesRead = 0;
			while (ReadFile(readPipe, readBuffer, static_cast<DWORD>(sizeof(readBuffer) - 1), &bytesRead, nullptr) && bytesRead > 0)
			{
				output.append(readBuffer, bytesRead);
			}

			WaitForSingleObject(processInfo.hProcess, INFINITE);
			CloseHandle(processInfo.hProcess);
			CloseHandle(processInfo.hThread);

			/// [JP] 最後の改行を取ると、それが MSBuild.exe のパスになる
			/// [EN] With the trailing newline removed, the output is the MSBuild.exe path
			while (!output.empty() && (output.back() == '\n' || output.back() == '\r'))
			{
				output.pop_back();
			}

			if (!output.empty())
			{
				result = std::filesystem::path(output);
			}
		}

		CloseHandle(readPipe);

		return result;
	}

	/**
	* [JP]
	* MSBuild で UserProject の C++ をビルドし始める。
	*
	* @brief  C++ のビルドを始める
	* @note   MSBuild が見つからなければ何もしない
	*
	* [EN]
	* Starts building the UserProject C++ with MSBuild.
	*
	* @brief  Starts the C++ build
	* @note   Does nothing if MSBuild isn't found
	*/
	void HotReload::TriggerCplusplusBuild()
	{
		/// [JP] MSBuild は最初の 1 回だけ探す
		/// [EN] Search for MSBuild only the first time
		if (!msbuildResolved_)
		{
			msbuildPath_ = FindMSBuild();
			msbuildResolved_ = true;

			if (msbuildPath_.empty())
			{
				SC_LOG_WARNING("ホットリロード: MSBuild.exe が見つかりません。UserProject の自動ビルドは無効になります。");
			}
		}

		if (msbuildPath_.empty())
		{
			return;
		}

		/// [JP] 今のエディタと同じ構成でビルドする
		/// [EN] Build with the same configuration as this editor
#if SC_DEVELOP
		const Wchar* configuration = L"Develop";
#elif SC_DEBUG
		const Wchar* configuration = L"Debug";
#else
		const Wchar* configuration = L"Release";
#endif

		/// [JP] 最後の \ がその後の " を打ち消さないように、\ を重ねる
		/// [EN] Double the last \ so it doesn't escape the " after it
		std::filesystem::path solutionDir = SourceDirectory().parent_path() / L"Runtime\\";

		std::wstring solutionDirArgument = solutionDir.wstring();
		if (!solutionDirArgument.empty() && solutionDirArgument.back() == L'\\')
		{
			solutionDirArgument.push_back(L'\\');
		}

		/// [JP] 読み込み中の PDB とぶつからないよう、毎回ちがう PDB 名にする
		/// [EN] Use a new PDB name each time so it doesn't clash with the loaded one
		std::wstring hotReloadPdbName = std::format(L"UserProject.Cplusplus_HotReload_{}", GetTickCount64());

		std::wstring commandLine = std::format(L"\"{}\" \"{}\" /nologo /verbosity:minimal /p:Configuration={} /p:Platform=x64 /p:BuildProjectReferences=false /p:HotReloadPdbName={} /p:SolutionDir=\"{}\"", msbuildPath_.wstring(), VcxprojPath().wstring(), configuration, hotReloadPdbName, solutionDirArgument);

		Launch(cplusplusBuild_, commandLine, "UserProject");
	}

	/**
	* [JP]
	* dotnet で UserProject の C# をビルドし始める。
	*
	* @brief  C# のビルドを始める
	*
	* [EN]
	* Starts building the UserProject C# with dotnet.
	*
	* @brief  Starts the C# build
	*/
	void HotReload::TriggerCsharpBuild()
	{
		/// [JP] 今のエディタと同じ構成でビルドする
		/// [EN] Build with the same configuration as this editor
#if SC_DEVELOP
		const Wchar* configuration = L"Develop";
#elif SC_DEBUG
		const Wchar* configuration = L"Debug";
#else
		const Wchar* configuration = L"Release";
#endif
		std::filesystem::path dotnet = FileLocator::EngineRoot() / "Platform" / "DotNET" / "SDK" / "dotnet.exe";
		if (!std::filesystem::exists(dotnet))
		{
			SC_LOG_WARNING("ホットリロード: dotnet.exe が見つかりません。C# の自動ビルドは無効になります。");
			return;
		}

		std::wstring commandLine = std::format(L"\"{}\" build \"{}\" --no-dependencies -c {} -nologo -v:q", dotnet.wstring(), CsprojPath().wstring(), configuration);
		Launch(csharpBuild_, commandLine, "UserProject (C#)");
	}

	/**
	* [JP]
	* コマンドを裏で動かし、その出力を受け取れるようにする。
	*
	* @brief  ビルドのプロセスを起動する
	* @param  task        起動したプロセスを持たせるビルド
	* @param  commandLine 動かすコマンド
	* @param  label       ログに出す名前
	* @return 起動できたら true
	*
	* [EN]
	* Runs the command in the background and gets ready to read its output.
	*
	* @brief  Starts the build process
	* @param  task        Build that holds the started process
	* @param  commandLine Command to run
	* @param  label       Name shown in the log
	* @return True if it started
	*/
	Bool HotReload::Launch(BuildTask& task, std::wstring commandLine, const Char* label)
	{
		/// [JP] ビルドの出力を受け取るパイプを作る
		/// [EN] Create a pipe to receive the build output
		SECURITY_ATTRIBUTES securityAttributes{};
		securityAttributes.nLength = static_cast<DWORD>(sizeof(securityAttributes));
		securityAttributes.bInheritHandle = TRUE;

		HANDLE readPipe = nullptr;
		HANDLE writePipe = nullptr;
		if (!CreatePipe(&readPipe, &writePipe, &securityAttributes, 0))
		{
			SC_LOG_WARNING("ホットリロード: {} の自動ビルド起動に失敗しました(パイプ作成失敗)。", label);
			return false;
		}
		SetHandleInformation(readPipe, HANDLE_FLAG_INHERIT, 0);

		/// [JP] 出力をパイプに流すようにして、窓を出さずに起動する
		/// [EN] Start it without a window, sending its output into the pipe
		STARTUPINFOW startupInfo{};
		startupInfo.cb = static_cast<DWORD>(sizeof(startupInfo));
		startupInfo.dwFlags |= STARTF_USESTDHANDLES;
		startupInfo.hStdOutput = writePipe;
		startupInfo.hStdError = writePipe;
		PROCESS_INFORMATION processInfo{};

		DynamicArray<Wchar> mutableCommandLine(commandLine.begin(), commandLine.end());
		mutableCommandLine.push_back(L'\0');

		Bool created = static_cast<Bool>(CreateProcessW(nullptr, mutableCommandLine.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &startupInfo, &processInfo));
		CloseHandle(writePipe);

		if (!created)
		{
			SC_LOG_WARNING("ホットリロード: {} の自動ビルド起動に失敗しました。", label);
			CloseHandle(readPipe);
			return false;
		}

		/// [JP] 終わりを待たずに戻り、毎フレーム Poll で様子を見る
		/// [EN] Return without waiting; Poll checks on it every frame
		CloseHandle(processInfo.hThread);
		task.process_ = processInfo.hProcess;
		task.outputPipe_ = readPipe;
		task.output_.clear();

		SC_LOG_NOTICE("ホットリロード: {} の自動ビルドを開始しました。", label);
		return true;
	}

	/**
	* [JP]
	* ビルドの出力のうち、今届いている分を読んでためる。
	*
	* @brief  出力を読む
	* @param  task 読むビルド
	* @note   届いていなければ待たずに戻る
	*
	* [EN]
	* Reads and stores the build output that has arrived so far.
	*
	* @brief  Reads the output
	* @param  task Build to read
	* @note   Returns without waiting if nothing has arrived
	*/
	void HotReload::Drain(BuildTask& task)
	{
		if (!task.outputPipe_)
		{
			return;
		}

		/// [JP] 届いている分があるあいだだけ読む。パイプがいっぱいになるとビルドが止まるため
		/// [EN] Read only while data is waiting; a full pipe would stall the build
		DWORD bytesAvailable = 0;
		while (PeekNamedPipe(task.outputPipe_, nullptr, 0, nullptr, &bytesAvailable, nullptr) && bytesAvailable > 0)
		{
			Char buffer[512]{};
			DWORD bytesRead = 0;
			if (!ReadFile(task.outputPipe_, buffer, static_cast<DWORD>(sizeof(buffer) - 1), &bytesRead, nullptr) || bytesRead == 0)
			{
				break;
			}
			task.output_.append(buffer, bytesRead);
		}
	}

	/**
	* [JP]
	* ビルドが終わったかを調べ、終わっていれば結果をログに出す。
	* 成功したら読み込み直しを頼む。
	*
	* @brief  ビルドの終わりを調べる
	* @param  task  調べるビルド
	* @param  label ログに出す名前
	*
	* [EN]
	* Checks whether the build has finished and logs the result if so.
	* Asks for a reload on success.
	*
	* @brief  Checks whether the build has finished
	* @param  task  Build to check
	* @param  label Name shown in the log
	*/
	void HotReload::Poll(BuildTask& task, const Char* label)
	{
		if (!task.process_)
		{
			return;
		}

		Drain(task);

		if (WaitForSingleObject(task.process_, 0) != WAIT_OBJECT_0)
		{
			return;
		}

		/// [JP] 終わったら残りの出力を読み、ハンドルを閉じる
		/// [EN] Once finished, read the rest of the output and close the handles
		Drain(task);

		DWORD exitCode = 0;
		GetExitCodeProcess(task.process_, &exitCode);
		CloseHandle(task.process_);
		task.process_ = nullptr;

		CloseHandle(task.outputPipe_);
		task.outputPipe_ = nullptr;

		/// [JP] 成功なら読み込み直しを頼み、失敗なら出力をログに出す
		/// [EN] On success ask for a reload; on failure log the output
		if (exitCode == 0)
		{
			SC_LOG_NOTICE("ホットリロード: {} の自動ビルドが完了しました。", label);

			task.reloadRequested_ = true;
		}
		else
		{
			SC_LOG_WARNING("ホットリロード: {} の自動ビルドが失敗しました(終了コード {})。\n{}", label, exitCode, task.output_);
		}

		task.output_.clear();
	}
}
