#pragma once

namespace SeedCore
{
	/**
	* [JP]
	* MulticastDelegate への登録を見分けるための番号札。
	* 登録を外すときに使う。
	*
	* @brief 登録の番号札
	* @note  作っただけの札は無効。Generate で有効な札を作る
	*
	* [EN]
	* A ticket that tells registrations to a MulticastDelegate apart.
	* Used to remove a registration.
	*
	* @brief Registration ticket
	* @note  A plainly constructed ticket is invalid; Generate makes a valid one
	*/
	struct DelegateHandle
	{
	public:
		/**
		* [JP]
		* 無効な札を作る。
		*
		* @brief 無効な札を作る
		*
		* [EN]
		* Creates an invalid ticket.
		*
		* @brief Creates an invalid ticket
		*/
		DelegateHandle() = default;

	public:
		/**
		* [JP]
		* まだ使われていない番号で、有効な札を作る。
		* どのスレッドから呼んでもよい。
		*
		* @brief 新しい札を作る
		* @return 有効な札
		*
		* [EN]
		* Creates a valid ticket with a number not used yet.
		* Safe to call from any thread.
		*
		* @brief Creates a new ticket
		* @return A valid ticket
		*/
		NODISCARD SEEDCORE_API static DelegateHandle Generate();

		/**
		* [JP]
		* Generate で作った札かどうか。
		*
		* @brief 有効か
		* @return 有効なら true
		*
		* [EN]
		* Whether the ticket was made by Generate.
		*
		* @brief Whether it is valid
		* @return True if valid
		*/
		NODISCARD constexpr Bool Valid()const
		{
			return id_ != 0;
		}

	public:
		/**
		* [JP]
		* 同じ番号の札かどうか。
		*
		* @brief 同じ札か
		* @return 番号が同じなら true
		*
		* [EN]
		* Whether two tickets have the same number.
		*
		* @brief Whether they are the same ticket
		* @return True if the numbers match
		*/
		friend constexpr Bool operator==(const DelegateHandle&, const DelegateHandle&) = default;

	private:
		/// [JP] 次に配る番号。0 は無効の印なので 1 から始める
		/// [EN] The next number to hand out; starts at 1 because 0 marks invalid
		static std::atomic<Uint64> next_;

		/// [JP] 札の番号。0 なら無効
		/// [EN] The ticket number; 0 means invalid
		Uint64 id_ = 0;
	};

	template <typename Signature>
	class SinglecastDelegate;

	/**
	* [JP]
	* 関数をひとつだけ登録しておき、あとで呼び出す。
	* 呼んでいる最中に Bind や Unbind をしても、呼び終わってから入れ替えるので安全。
	*
	* @brief 関数ひとつの呼び出し口
	* @note  呼び出し中は Bound が入れ替え後の状態を返す
	*
	* [EN]
	* Holds one registered function and calls it later.
	* Bind or Unbind during a call is safe: the swap happens after the call finishes.
	*
	* @brief Single-function call slot
	* @note  During a call, Bound reports the state after the swap
	*/
	template <typename Ret, typename... Args>
	class SinglecastDelegate<Ret(Args...)>
	{
	public:
		/**
		* [JP]
		* 何も登録されていない状態で作る。
		*
		* @brief 作る
		*
		* [EN]
		* Creates it with nothing registered.
		*
		* @brief Creates it
		*/
		SinglecastDelegate() = default;

	public:
		/**
		* [JP]
		* 呼び出す関数を登録する。前の登録は置き換わる。
		*
		* @brief 登録する
		* @param callable 呼び出す関数
		* @note  呼び出し中なら、呼び終わってから置き換わる
		*
		* [EN]
		* Registers the function to call. Replaces the previous one.
		*
		* @brief Registers
		* @param callable The function to call
		* @note  During a call, the swap happens after the call finishes
		*/
		template <typename Callable>
		void Bind(Callable&& callable)
		{
			if (depth_ > 0)
			{
				pending_ = std::function<Ret(Args...)>(std::forward<Callable>(callable));
				return;
			}
			function_ = std::forward<Callable>(callable);
		}

		/**
		* [JP]
		* 登録を外す。
		*
		* @brief 外す
		* @note  呼び出し中なら、呼び終わってから外れる
		*
		* [EN]
		* Removes the registration.
		*
		* @brief Removes it
		* @note  During a call, it is removed after the call finishes
		*/
		void Unbind()
		{
			if (depth_ > 0)
			{
				pending_ = std::function<Ret(Args...)>();
				return;
			}
			function_ = nullptr;
		}

		/**
		* [JP]
		* 関数が登録されているかどうか。
		*
		* @brief 登録されているか
		* @return 登録されていれば true
		*
		* [EN]
		* Whether a function is registered.
		*
		* @brief Whether bound
		* @return True if a function is registered
		*/
		NODISCARD Bool Bound()const
		{
			if (pending_)
			{
				return static_cast<Bool>(*pending_);
			}
			return static_cast<Bool>(function_);
		}

		/**
		* [JP]
		* 登録された関数を呼ぶ。
		*
		* @brief 呼ぶ
		* @param args 関数に渡す引数
		* @return 関数の戻り値
		* @note  登録が無いと落ちるので、Bound を確かめてから呼ぶ。確かめないなら ExecuteIfBound を使う
		*
		* [EN]
		* Calls the registered function.
		*
		* @brief Calls it
		* @param args Arguments passed to the function
		* @return What the function returns
		* @note  Crashes with nothing registered, so check Bound first, or use ExecuteIfBound
		*/
		Ret Execute(Args... args)
		{
			/// [JP] 呼び終わったら、呼び出し中にたまった Bind や Unbind を反映する
			/// [EN] After the call, apply any Bind or Unbind held during it
			auto finish = [this]()
				{
					--depth_;
					if (depth_ == 0 && pending_)
					{
						function_ = std::move(*pending_);
						pending_.reset();
					}
				};

			++depth_;
			if constexpr (std::is_void_v<Ret>)
			{
				function_(std::forward<Args>(args)...);
				finish();
			}
			else
			{
				Ret result = function_(std::forward<Args>(args)...);
				finish();
				return result;
			}
		}

		/**
		* [JP]
		* 関数が登録されていれば呼ぶ。
		*
		* @brief 登録があれば呼ぶ
		* @param args 関数に渡す引数
		* @return 関数の戻り値。登録が無ければ Ret の既定値
		*
		* [EN]
		* Calls the function if one is registered.
		*
		* @brief Calls it if bound
		* @param args Arguments passed to the function
		* @return What the function returns, or a default Ret when nothing is registered
		*/
		Ret ExecuteIfBound(Args... args)
		{
			if (!function_)
			{
				return Ret();
			}
			return Execute(std::forward<Args>(args)...);
		}

	private:
		/// [JP] 登録された関数
		/// [EN] The registered function
		std::function<Ret(Args...)> function_;

		/// [JP] 呼び出し中にたまった入れ替え。中身が空なら Unbind、値が無ければ入れ替え無し
		/// [EN] A swap held during a call; an empty function means Unbind, no value means no swap
		std::optional<std::function<Ret(Args...)>> pending_;

		/// [JP] いま何重に呼び出し中か
		/// [EN] How many calls are running right now, nested
		Uint32 depth_ = 0;
	};

	/**
	* [JP]
	* 関数をいくつでも登録しておき、まとめて呼び出す。
	* 呼んでいる最中に Bind や Unbind をしても壊れない。
	*
	* @brief 複数の関数の呼び出し口
	* @note  呼び出し中に Bind した関数は、次の Broadcast から呼ばれる
	*
	* [EN]
	* Holds any number of registered functions and calls them all together.
	* Bind or Unbind during a call does not break it.
	*
	* @brief Multi-function call slot
	* @note  A function bound during a call is called from the next Broadcast on
	*/
	template <typename... Args>
	class MulticastDelegate
	{
	public:
		/**
		* [JP]
		* 何も登録されていない状態で作る。
		*
		* @brief 作る
		*
		* [EN]
		* Creates it with nothing registered.
		*
		* @brief Creates it
		*/
		MulticastDelegate() = default;

	public:
		/**
		* [JP]
		* 呼び出す関数を加える。登録した順に呼ばれる。
		*
		* @brief 登録する
		* @param callable 呼び出す関数
		* @return 登録を外すときに使う札
		* @note  呼び出し中に加えた関数は、次の Broadcast から呼ばれる
		*
		* [EN]
		* Adds a function to call. Functions are called in the order they were added.
		*
		* @brief Registers
		* @param callable The function to call
		* @return Ticket used to remove the registration
		* @note  A function added during a call is called from the next Broadcast on
		*/
		template <typename Callable>
		NODISCARD DelegateHandle Bind(Callable&& callable)
		{
			DelegateHandle handle = DelegateHandle::Generate();
			DynamicArray<Listener>& target = depth_ > 0 ? pending_ : listeners_;
			target.push_back(Listener{ handle, std::function<void(Args...)>(std::forward<Callable>(callable)) });
			return handle;
		}

		/**
		* [JP]
		* 札に合う登録を外す。
		*
		* @brief 外す
		* @param handle Bind が返した札
		* @note  呼び出し中なら、その回の残りでも呼ばれなくなる
		*
		* [EN]
		* Removes the registration matching the ticket.
		*
		* @brief Removes it
		* @param handle Ticket returned by Bind
		* @note  During a call, it is no longer called even for the rest of that call
		*/
		void Unbind(const DelegateHandle& handle)
		{
			if (!handle.Valid())
			{
				return;
			}

			/// [JP] 呼び出し中は配列を動かさず、無効の印を付けるだけにする
			/// [EN] During a call, leave the array alone and only mark it invalid
			for (Size index = 0;index < listeners_.size();++index)
			{
				if (listeners_[index].handle_ == handle)
				{
					if (depth_ > 0)
					{
						listeners_[index].handle_ = DelegateHandle();
					}
					else
					{
						listeners_.erase(listeners_.begin() + index);
					}
					return;
				}
			}

			for (Size index = 0;index < pending_.size();++index)
			{
				if (pending_[index].handle_ == handle)
				{
					pending_.erase(pending_.begin() + index);
					return;
				}
			}
		}

		/**
		* [JP]
		* 登録をすべて外す。
		*
		* @brief すべて外す
		* @note  呼び出し中なら、その回の残りでも呼ばれなくなる
		*
		* [EN]
		* Removes every registration.
		*
		* @brief Removes all
		* @note  During a call, none are called even for the rest of that call
		*/
		void Clear()
		{
			pending_.clear();

			if (depth_ > 0)
			{
				for (Listener& listener : listeners_)
				{
					listener.handle_ = DelegateHandle();
				}
				return;
			}
			listeners_.clear();
		}

		/**
		* [JP]
		* 関数がひとつでも登録されているかどうか。
		*
		* @brief 登録があるか
		* @return ひとつでもあれば true
		*
		* [EN]
		* Whether at least one function is registered.
		*
		* @brief Whether bound
		* @return True if there is at least one
		*/
		NODISCARD Bool Bound()const
		{
			if (!pending_.empty())
			{
				return true;
			}

			for (const Listener& listener : listeners_)
			{
				if (listener.handle_.Valid())
				{
					return true;
				}
			}
			return false;
		}

		/**
		* [JP]
		* 登録された関数を、登録した順にすべて呼ぶ。
		*
		* @brief まとめて呼ぶ
		* @param args 関数に渡す引数
		*
		* [EN]
		* Calls every registered function, in the order they were added.
		*
		* @brief Calls them all
		* @param args Arguments passed to the functions
		*/
		void Broadcast(Args... args)
		{
			/// [JP] 呼び出し中は配列が動かないので、添字のまま回せる
			/// [EN] The array does not move during a call, so indices stay valid
			++depth_;
			Size count = listeners_.size();
			for (Size index = 0;index < count;++index)
			{
				if (listeners_[index].handle_.Valid())
				{
					listeners_[index].function_(args...);
				}
			}
			--depth_;

			if (depth_ > 0)
			{
				return;
			}

			/// [JP] 一番外側の呼び出しが終わったら、外した登録を消し、途中で加えた登録を移す
			/// [EN] Once the outermost call ends, drop removed registrations and move in the ones added meanwhile
			SeedCore::erase_if(listeners_, [](const Listener& listener) { return !listener.handle_.Valid(); });
			for (Listener& listener : pending_)
			{
				listeners_.push_back(std::move(listener));
			}
			pending_.clear();
		}

	private:
		/**
		* [JP]
		* 登録ひとつぶん。札と関数の組。
		*
		* @brief 登録
		*
		* [EN]
		* One registration: a ticket paired with a function.
		*
		* @brief Registration
		*/
		struct Listener
		{
			/// [JP] 登録の札。無効なら外された印
			/// [EN] The registration ticket; invalid means it was removed
			DelegateHandle handle_;

			/// [JP] 呼び出す関数
			/// [EN] The function to call
			std::function<void(Args...)> function_;
		};

	private:
		/// [JP] 呼び出す登録。登録した順に並ぶ
		/// [EN] The registrations to call, in the order they were added
		DynamicArray<Listener> listeners_;

		/// [JP] 呼び出し中に加えられ、呼び終わるのを待っている登録
		/// [EN] Registrations added during a call, waiting for it to finish
		DynamicArray<Listener> pending_;

		/// [JP] いま何重に呼び出し中か
		/// [EN] How many calls are running right now, nested
		Uint32 depth_ = 0;
	};
}
