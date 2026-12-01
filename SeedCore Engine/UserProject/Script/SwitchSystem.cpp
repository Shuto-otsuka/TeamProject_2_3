#include "SwitchSystem.h"

#include <SeedCore/ScPhysics.h>
#include <SeedCore/ScScene.h>
#include <SeedCore/ScDebug.h>
#include <SeedCore/ScPrefab.h>
#include <SeedCore/ScScreen.h>

using namespace SeedCore;

void SwitchSystem::OnStart()
{
	// 初期化しとく
	isOn_ = false;
	wasInside_ = false;
	cooltimer_ = 0.0f;

	offMaterialID_ = Scene::AssetID("button1_M.material");
	onMaterialID_ = Scene::AssetID("button1_M_E.material");

	player_ = GetWorld().GetActor("Player");

	SeedCore::Actor pushAudioActor = GetWorld().GetActor("AudioButtonPress");
	if (pushAudioActor)pushAudio_ = pushAudioActor.GetComponent<SeedCore::AudioSource>();
	SeedCore::Actor releaseAudioActor = GetWorld().GetActor("AudioButtonRelease");
	if (releaseAudioActor)releaseAudio_ = releaseAudioActor.GetComponent<SeedCore::AudioSource>();

	//起動待機ゲージ生成
	waitGauge_ = Prefab::Spawn("SwitchWaitGauge.prefab");
	if (waitGauge_)
	{
		SeedCore::Active* waitGaugeActive = waitGauge_.GetComponent<SeedCore::Active>();
		waitGaugeActive->active_ = false;//最初非表示
	}
}

void SwitchSystem::OnTick(float elapsedTime)
{
	// Latchは一度OnになったらOffにならないので早期リターンしても問題ない
	if (mode_ == Mode::Latch && isOn_)
	{
		return;
	}

	World& world = GetWorld();
	Actor actor = GetActor();

	// 行列を分解してTransformを取得する
	// 親子付けの影響を反映するため
	Vector3 position, scale;
	Quaternion rotation;
	Matrix worldMatrix = actor.WorldMatrix();
	worldMatrix.Decompose(position, rotation, scale);

	// 中心算出
	Vector3 center = position + Vector3::Transform(detectOffset_, rotation);

	Physics& physics = *actor.GetService<Physics>();
	DynamicArray<EntityID> entityIDs;
	// 種類で処理を切り替える
	// インスペクタで出す値を全体サイズとするので、ここはハーフサイズにする
	switch (shape_)
	{
	case Shape::Sphere:
	{
		// 判定サイズの最大の成分を直径とみなして半径にする
		float radius = Max(detectSize_.x * 0.5f, Max(detectSize_.y * 0.5f, detectSize_.z * 0.5f));
		entityIDs = physics.Overlap(OverlapShapeKind::Sphere, Vector3(radius, 0.0f, 0.0f), center, Quaternion::Identity);
		break;
	}
	case Shape::Box:
	{
		Vector3 halfSize = Vector3(detectSize_.x * 0.5f, detectSize_.y * 0.5f, detectSize_.z * 0.5f);
		entityIDs = physics.Overlap(OverlapShapeKind::Box, halfSize, center, rotation);
		break;
	}
	}

	bool inside = false;

	// ループで取り出す、基本はFloorMoveと同じ
	for (EntityID entityID : entityIDs)
	{
		Actor other = world.GetActor(entityID);
		if (!other)
		{
			continue;
		}

		// 取り出したActorがこのタグを持っているかのループ
		for (const String& tag : targetTags_)
		{
			// タグをもってるか
			// ここで判定するのはインスペクタで設定するタグ、ちゃんとActorにタグはつけとくこと
			if (other.HasTag(tag))
			{
				// 見つかったのでinsideをtrueにしてループを抜ける
				inside = true;
				break;
			}
		}

		// 見つかったので抜ける
		if (inside)
		{
			break;
		}
	}

	// タイマーを進める
	if (cooltimer_ > 0.0f)
	{
		cooltimer_ -= elapsedTime;
	}

	// wasInsideは前フレームに範囲内に対象がいたかの判定
	bool isPressedMoment = inside && !wasInside_;

	// 動作の種類で処理を変える
	switch (mode_)
	{
	case Mode::Momentary:
		// 乗っている間のみOnなので常に代入
		if (inside)
		{
			pushTimer_ += elapsedTime;
			isOn_ = pushTimer_ >= minPushTime_;
			if (waitGauge_)
			{
				if (pushTimer_ <= minPushTime_)
				{
					//ゲージを表示

					SeedCore::Vector3 playerPosition = player_.WorldMatrix().Translation();
					SeedCore::Vector3 toPlayer = playerPosition - position;
					float maxDistance = 50.0f;
					bool display = toPlayer.Length() <= maxDistance;
					WaitGaugeSetActive(display);
					SeedCore::Vector2 gaugeScreenPos = SeedCore::ScreenSpace::WorldToScreen(position);
					SeedCore::Position* waitGaugePosition = waitGauge_.GetComponent<SeedCore::Position>();
					waitGaugePosition->x_ = gaugeScreenPos.x;
					waitGaugePosition->y_ = gaugeScreenPos.y;

					SeedCore::Actor waitGaugeInside = waitGauge_.Children().at(1);
					if (waitGaugeInside)
					{
						//押された時間によってゲージのチャージ量を変化させる
						SeedCore::Image* waitGaugeInsideImage = waitGaugeInside.GetComponent<SeedCore::Image>();
						float gaugeRate = pushTimer_ / minPushTime_;
						float gaugeSizeX = waitGaugeSizeXMax_ * gaugeRate;
						waitGaugeInsideImage->textureSize_.x = gaugeSizeX;
					}

				}
				else
				{
					//ゲージを非表示
					WaitGaugeSetActive(false);
				}
			}
		}
		else
		{
			pushTimer_ = 0.0f;
			isOn_ = false;

			//ゲージを非表示
			if (waitGauge_)
				WaitGaugeSetActive(false);
		}
		break;
	case Mode::Toggle:
		// 押された瞬間に反転し、その瞬間からクールタイム開始
		// クールタイム中に入り直しても無視
		if (isPressedMoment && cooltimer_ <= 0.0f)
		{
			// 反転
			isOn_ = !isOn_;
			cooltimer_ = cooltime_;
		}
		break;
	case Mode::Latch:
		// 押された瞬間に On
		// 以降は先頭の早期 return でここまで来ない
		if (isPressedMoment)
		{
			isOn_ = true;
		}
		break;
	}

	if (!wasInside_ && inside)
	{
		//押された瞬間
		if (pushAudio_)pushAudio_->Play();
	}
	else if(wasInside_ && !inside)
	{
		//離れた瞬間
		if (releaseAudio_)releaseAudio_->Play();
	}

	wasInside_ = inside;

	Animator* animator = actor.GetComponent<Animator>();
	if (animator)
	{
		animator->SetBool("IsOn", isOn_);

		Material* material = actor.GetComponent<Material>();
		if (material && onMaterialID_ != 0 && offMaterialID_ != 0)
		{
			material->Set(isOn_ ? onMaterialID_ : offMaterialID_, "button1_M");
		}
	}
}

void SwitchSystem::OnEditorTick(float elapsedTime)
{
	// フラグがtrueならデバッグ表示
	if (isDebugAreaDraw_)
	{
		World& world = GetWorld();
		Actor actor = GetActor();

		// Tick側と計算を合わせる
		Vector3 position, scale;
		Quaternion rotation;
		Matrix worldMatrix = actor.WorldMatrix();
		worldMatrix.Decompose(position, rotation, scale);

		Vector3 center = position + Vector3::Transform(detectOffset_, rotation);

		switch (shape_)
		{
		case Shape::Sphere:
		{
			float radius = Max(detectSize_.x * 0.5f, Max(detectSize_.y * 0.5f, detectSize_.z * 0.5f));
			actor.GetService<DebugDraw>()->Sphere(center, radius, Color(0.5f, 0.5f, 0.0f, 1.0f));
			break;
		}
		case Shape::Box:
			actor.GetService<DebugDraw>()->Box(center, rotation, detectSize_, Color(0.5f, 0.5f, 0.0f, 1.0f));
			break;
		}
	}
}

bool SwitchSystem::IsOn()const
{
	return isOn_;
}

void SwitchSystem::WaitGaugeSetActive(bool active)
{
	if (!waitGauge_)return;

	for (auto& waitGaugeChild : waitGauge_.Children())
	{
		SeedCore::Active* waitGaugeChildActive = waitGaugeChild.GetComponent<SeedCore::Active>();
		waitGaugeChildActive->active_ = active;
	}

	SeedCore::Active* waitGaugeActive = waitGauge_.GetComponent<SeedCore::Active>();
	waitGaugeActive->active_ = active;
}
