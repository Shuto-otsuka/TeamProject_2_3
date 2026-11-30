#pragma once

namespace SeedCore
{
	class CsharpHost;
	class PluginHost;
	class PluginModule;
	class World;

	/**
	* [JP]
	* UserProject のソースが書き換わったら、自動でビルドして読み込み直す。
	* C++ と C# の両方を見張る。
	*
	* @brief  UserProject を自動でビルドして読み込み直す
	* @note   再生中は読み込み直しを待ち、再生を止めたときに行う
	*
	* [EN]
	* Builds and reloads UserProject automatically when its source changes.
	* Watches both C++ and C#.
	*
	* @brief  Builds and reloads UserProject automatically
	* @note   While playing, the reload waits until play stops
	*/
	class HotReload :public NonTransferable
	{
	public:
		/**
		* [JP]
		* 何もしない状態で作る。
		*
		* @brief  コンストラクタ
		*
		* [EN]
		* Creates it doing nothing yet.
		*
		* @brief  Constructor
		*/
		HotReload() = default;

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
		~HotReload();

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
		Bool Initialize(PluginHost& pluginHost, CsharpHost& csharpHost);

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
		void Tick(World& world);

	private:
		struct BuildTask;

	private:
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
		NODISCARD static std::filesystem::path SourceDirectory();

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
		NODISCARD static std::filesystem::path VcxprojPath();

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
		NODISCARD static std::filesystem::path CsprojPath();

	private:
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
		NODISCARD static Uint64 WriteTime(const std::filesystem::path& path);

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
		NODISCARD static Uint64 Scan(Bool csharp);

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
		NODISCARD static Bool Settled(BuildTask& task, Uint64 writeTime, Uint64 nowTick);

	private:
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
		NODISCARD static std::filesystem::path FindMSBuild();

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
		void TriggerCplusplusBuild();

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
		void TriggerCsharpBuild();

	private:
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
		static Bool Launch(BuildTask& task, std::wstring commandLine, const Char* label);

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
		static void Drain(BuildTask& task);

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
		static void Poll(BuildTask& task, const Char* label);

	private:
		/**
		* [JP]
		* 1 つのビルド (C++ か C#) の状態をまとめたもの。
		*
		* @brief  ビルドの状態
		*
		* [EN]
		* State of one build (C++ or C#).
		*
		* @brief  Build state
		*/
		struct BuildTask
		{
			/// [JP] 動いているビルドのプロセス。動いていなければ nullptr
			/// [EN] Running build process, or nullptr when none
			HANDLE process_ = nullptr;

			/// [JP] ビルドの出力を読むパイプ
			/// [EN] Pipe to read the build output from
			HANDLE outputPipe_ = nullptr;

			/// [JP] ためたビルドの出力
			/// [EN] Stored build output
			std::string output_;

			/// [JP] ビルドが成功して、読み込み直しを待っているか
			/// [EN] Whether the build succeeded and a reload is waiting
			Bool reloadRequested_ = false;

			/// [JP] 最後にビルドを始めたときの更新時刻
			/// [EN] Write time when the last build started
			Uint64 triggered_ = 0;

			/// [JP] 落ち着くのを待っている更新時刻
			/// [EN] Write time waiting to settle
			Uint64 pending_ = 0;

			/// [JP] pending_ が変わらなくなった時刻 (ミリ秒)
			/// [EN] Time pending_ stopped changing (milliseconds)
			Uint64 stableTick_ = 0;

			/// [JP] 最後にソースを調べた時刻 (ミリ秒)
			/// [EN] Time the source was last scanned (milliseconds)
			Uint64 scanTick_ = 0;
		};

		/// [JP] 変更が落ち着いたとみなすまでの時間 (ミリ秒)
		/// [EN] Time before changes count as settled (milliseconds)
		static constexpr Uint64 stableWindow_ = 150;

		/// [JP] ソースを調べる間隔 (ミリ秒)
		/// [EN] Interval between source scans (milliseconds)
		static constexpr Uint64 scanInterval_ = 150;

		/// [JP] C++ の DLL を読み込むホスト
		/// [EN] Host that loads the C++ DLL
		PluginHost* pluginHost_ = nullptr;

		/// [JP] 読み込んでいる UserProject の DLL
		/// [EN] Loaded UserProject DLL
		PluginModule* userProjectPlugin_ = nullptr;

		/// [JP] C# を読み込むホスト
		/// [EN] Host that loads C#
		CsharpHost* csharpHost_ = nullptr;

		/// [JP] 見つけた MSBuild.exe のパス
		/// [EN] Path of the found MSBuild.exe
		std::filesystem::path msbuildPath_;

		/// [JP] MSBuild をもう探したか
		/// [EN] Whether MSBuild has been searched for yet
		Bool msbuildResolved_ = false;

		/// [JP] C++ のビルド
		/// [EN] C++ build
		BuildTask cplusplusBuild_;

		/// [JP] C# のビルド
		/// [EN] C# build
		BuildTask csharpBuild_;

		/// [JP] C++ の読み込み直しを再生が止まるまで待っているか
		/// [EN] Whether the C++ reload is waiting for play to stop
		Bool cplusplusReloadDeferred_ = false;

		/// [JP] C# の読み込み直しを再生が止まるまで待っているか
		/// [EN] Whether the C# reload is waiting for play to stop
		Bool csharpReloadDeferred_ = false;
	};
}
