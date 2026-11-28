#pragma once
#include <FoundationEngine/Utility/FlatMap.h>
#include <FoundationEngine/World/ECS/Component/Component.h>
#include <FoundationEngine/World/ECS/Component/ComponentRegistry.h>
#include <FoundationEngine/World/ECS/Entity/Entity.h>

namespace SeedCore
{
	class ResourceCache;
	class World;

	/**
	* [JP]
	* ワールドへの変更をすぐには行わず、ためておいて後でまとめて行う係。
	* システムが Query で回している最中でも、安全に Actor を作ったり消したりできる。
	* 作る予定の Actor には、本物ができるまで仮の ID を渡す。
	*
	* @brief ワールドへの変更をためておく入れ物
	* @note  ためた変更は Flush を呼ぶまで行われない
	*
	* [EN]
	* Holds changes to the world and applies them all later instead of right away.
	* Systems can create and destroy actors safely even while running a Query.
	* An actor that is going to be created gets a temporary ID until the real one exists.
	*
	* @brief A buffer of pending world changes
	* @note  Nothing is applied until Flush is called
	*/
	class CommandBuffer
	{
	public:
		CommandBuffer() = default;

		~CommandBuffer() = default;

		/**
		* [JP]
		* プレハブから Actor を作る予定をためる。
		*
		* @brief プレハブから作る予定をためる
		* @param assetID  作るプレハブのアセット ID
		* @param position 作る場所
		* @param parent   親にする Actor。仮の ID でもよい
		* @return 作られる Actor の仮の ID
		* @note  本物の ID は Flush の後に Resolved で受け取る
		*
		* [EN]
		* Queues the creation of an actor from a prefab.
		*
		* @brief Queues a prefab spawn
		* @param assetID  Asset ID of the prefab to create
		* @param position Where to create it
		* @param parent   The actor to use as parent; may be a temporary ID
		* @return The temporary ID of the actor to be created
		* @note  Get the real ID with Resolved after Flush
		*/
		SEEDCORE_API EntityID SpawnPrefab(Uint32 assetID, const Vector3& position, EntityID parent = EntityID{});

		/**
		* [JP]
		* Actor を消す予定をためる。子も一緒に消える。
		*
		* @brief 消す予定をためる
		* @param id 消す Actor。仮の ID でもよい
		*
		* [EN]
		* Queues the destruction of an actor. Its children are destroyed with it.
		*
		* @brief Queues a destroy
		* @param id The actor to destroy; may be a temporary ID
		*/
		SEEDCORE_API void DestroyEntity(EntityID id);

		/**
		* [JP]
		* コンポーネントを付ける予定を、型を指定してためる。
		*
		* @brief コンポーネントを付ける予定をためる
		* @param id    付ける Actor。仮の ID でもよい
		* @param value 付けるコンポーネントの値
		*
		* [EN]
		* Queues adding a component, given by its type.
		*
		* @brief Queues a component add
		* @param id    The actor to add it to; may be a temporary ID
		* @param value The value of the component to add
		*/
		template<typename T>
		void AddComponent(EntityID id, const T& value);

		/**
		* [JP]
		* コンポーネントを付ける予定をためる。値はここで写し取っておく。
		*
		* @brief コンポーネントを付ける予定をためる
		* @param id          付ける Actor。仮の ID でもよい
		* @param componentID 付けるコンポーネントの種類
		* @param source      付けるコンポーネントの値
		*
		* [EN]
		* Queues adding a component. The value is copied here.
		*
		* @brief Queues a component add
		* @param id          The actor to add it to; may be a temporary ID
		* @param componentID The kind of component to add
		* @param source      The value of the component to add
		*/
		SEEDCORE_API void AddComponent(EntityID id, ComponentID componentID, const void* source);

		/**
		* [JP]
		* コンポーネントを外す予定をためる。
		*
		* @brief コンポーネントを外す予定をためる
		* @param id          外す Actor。仮の ID でもよい
		* @param componentID 外すコンポーネントの種類
		*
		* [EN]
		* Queues removing a component.
		*
		* @brief Queues a component remove
		* @param id          The actor to remove it from; may be a temporary ID
		* @param componentID The kind of component to remove
		*/
		SEEDCORE_API void RemoveComponent(EntityID id, ComponentID componentID);

		/**
		* [JP]
		* ためている予定がないかを調べる。
		*
		* @brief 空かどうか
		* @return 予定が1つもなければ true
		*
		* [EN]
		* Checks whether there are no pending changes.
		*
		* @brief Whether it is empty
		* @return True if nothing is queued
		*/
		SEEDCORE_API Bool Empty()const;

		/**
		* [JP]
		* ためた予定を、入れた順にワールドへ行う。
		* 作った Actor の本物の ID は、ここで仮の ID と結び付けられる。
		*
		* @brief ためた予定を行う
		* @param world 変更するワールド
		* @param cache プレハブを読み込むリソース
		* @note  Query で回している最中には呼ばない
		*
		* [EN]
		* Applies the queued changes to the world in the order they were added.
		* The real IDs of the created actors are linked to their temporary IDs here.
		*
		* @brief Applies the queued changes
		* @param world The world to change
		* @param cache The resources prefabs are loaded from
		* @note  Do not call this while a Query is running
		*/
		SEEDCORE_API void Flush(World& world, ResourceCache& cache);

		/**
		* [JP]
		* 仮の ID から、Flush で作られた本物の ID を受け取る。
		*
		* @brief 本物の ID を受け取る
		* @param provisional 仮の ID
		* @return 本物の ID。まだ作られていなければ空の ID
		*
		* [EN]
		* Gets the real ID that Flush created for a temporary ID.
		*
		* @brief Gets the real ID
		* @param provisional The temporary ID
		* @return The real ID, or an empty ID if it has not been created yet
		*/
		SEEDCORE_API EntityID Resolved(EntityID provisional)const;

		/**
		* [JP]
		* ためた予定と、仮の ID の結び付きを全部消す。
		*
		* @brief 全部消す
		*
		* [EN]
		* Clears every queued change and every temporary-ID link.
		*
		* @brief Clears everything
		*/
		SEEDCORE_API void Clear();

		/**
		* [JP]
		* ID が仮の ID かどうかを調べる。
		*
		* @brief 仮の ID かどうか
		* @param id 調べる ID
		* @return 仮の ID なら true
		*
		* [EN]
		* Checks whether an ID is a temporary ID.
		*
		* @brief Whether it is a temporary ID
		* @param id The ID to check
		* @return True if it is a temporary ID
		*/
		SEEDCORE_API static Bool Provisional(EntityID id);

	private:
		/**
		* [JP]
		* ためた予定の種類。
		*
		* @brief 予定の種類
		*
		* [EN]
		* The kind of a queued change.
		*
		* @brief The kind of change
		*/
		enum class Kind :Uint8
		{
			/// [JP] プレハブから作る
			/// [EN] Create from a prefab
			SpawnPrefab,

			/// [JP] Actor を消す
			/// [EN] Destroy an actor
			DestroyEntity,

			/// [JP] コンポーネントを付ける
			/// [EN] Add a component
			AddComponent,

			/// [JP] コンポーネントを外す
			/// [EN] Remove a component
			RemoveComponent,
		};

		/**
		* [JP]
		* ためた予定1つ分。種類によって使うメンバが違う。
		*
		* @brief 予定1つ分
		*
		* [EN]
		* One queued change. Which members are used depends on the kind.
		*
		* @brief One queued change
		*/
		struct Command
		{
			/// [JP] 予定の種類
			/// [EN] The kind of change
			Kind kind_ = Kind::SpawnPrefab;

			/// [JP] 対象の Actor。作る予定なら、その仮の ID
			/// [EN] The target actor; for a spawn, its temporary ID
			EntityID target_;

			/// [JP] 作るときの親
			/// [EN] The parent used when spawning
			EntityID parent_;

			/// [JP] 付ける・外すコンポーネントの種類
			/// [EN] The kind of component to add or remove
			ComponentID componentID_ = nullptr;

			/// [JP] 作るプレハブのアセット ID
			/// [EN] Asset ID of the prefab to spawn
			Uint32 assetID_ = 0;

			/// [JP] 作る場所
			/// [EN] Where to spawn
			Vector3 position_ = Vector3::Zero;

			/// [JP] 付けるコンポーネントの値が、写し先のどこから始まるか
			/// [EN] Where the value of the component to add starts in the copy storage
			Size dataOffset_ = 0;
		};

		/**
		* [JP]
		* コンポーネントの値を写しておく、16 バイトずつの区切り。
		* どの型の値でも、並びを崩さずに置けるように 16 バイトでそろえる。
		*
		* @brief 値を写しておく区切り
		*
		* [EN]
		* A 16-byte block used to store copied component values.
		* It is aligned to 16 bytes so a value of any type can be placed without breaking its alignment.
		*
		* @brief A block for copied values
		*/
		struct alignas(16) BlobCell
		{
			/// [JP] 写した値のバイト列
			/// [EN] The bytes of the copied value
			Byte bytes_[16];
		};

		/// [JP] 仮の ID に使う世代の値。本物の ID がこの世代になることはない
		/// [EN] The generation used for temporary IDs; a real ID never has it
		SC_CONSTEX Uint32 provisionalGeneration_ = 0xFFFFFFFFu;

		/// [JP] ためた予定。入れた順に並ぶ
		/// [EN] The queued changes, in the order they were added
		DynamicArray<Command> commands_;

		/// [JP] 付けるコンポーネントの値を写しておく場所
		/// [EN] Where the values of components to add are copied
		DynamicArray<BlobCell> blob_;

		/// [JP] 今までに渡した仮の ID の数
		/// [EN] How many temporary IDs have been handed out
		Uint32 provisionalCount_ = 0;

		/// [JP] 仮の ID の番号から、本物の ID への対応
		/// [EN] Maps a temporary ID's index to the real ID
		FlatMap<Uint32, EntityID> resolved_;
	};

	/**
	* [JP]
	* コンポーネントを付ける予定を、型を指定してためる。
	*
	* @brief コンポーネントを付ける予定をためる
	* @param id    付ける Actor。仮の ID でもよい
	* @param value 付けるコンポーネントの値
	*
	* [EN]
	* Queues adding a component, given by its type.
	*
	* @brief Queues a component add
	* @param id    The actor to add it to; may be a temporary ID
	* @param value The value of the component to add
	*/
	template<typename T>
	void CommandBuffer::AddComponent(EntityID id, const T& value)
	{
		AddComponent(id, ComponentRegistry::GetComponentID<T>(), &value);
	}
}
