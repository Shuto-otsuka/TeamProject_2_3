#include "UserProject/Script/TitleControlSystem.h"
#include "UserProject/Script/Button.h"

#include <SeedCore/ScComponent.h>
#include <FoundationEngine/Application/Application.h>

using namespace SeedCore;

void TitleControlSystem::OnStart()
{
	World& world = GetWorld();

	// 降らせる用に元のYを覚えて、先に上へ逃がしておく
	// 出した瞬間に1フレームだけ元の位置が見えるので、隠してる間に動かす
	if (Actor logoActor = world.GetActor("Logo"))
	{
		if (Position* logoPos = logoActor.GetComponent<Position>())
		{
			logoY_ = logoPos->y_;
			logoPos->y_ = logoY_ - 600.0f;
		}
		logoActor.Active(false);
	}
	if (Actor buttonsActor = world.GetActor("Buttons"))
	{
		buttonsActor.Active(false);
	}
	if (Actor leftActor = world.GetActor("Left"))
	{
		leftActor.Active(false);
	}
	if (Actor rightActor = world.GetActor("Right"))
	{
		rightActor.Active(false);
	}
	if (Actor startExitActor = world.GetActor("StartExit"))
	{
		if (Position* startExitPos = startExitActor.GetComponent<Position>())
		{
			startExitY_ = startExitPos->y_;
			startExitPos->y_ = startExitY_ - 600.0f;
		}
		startExitActor.Active(false);
	}

	// キャラコンは向きの初期値が+Z固定なので、置いた向きを入れておかないと勝手に回る
	// あと空の関数を登録しておくとキャラコンが止まるので、ジャンプまでは自分で回せる
	if (Actor player = world.GetActor("Player"))
	{
		Rotation* playerRot = player.GetComponent<Rotation>();
		CharacterController* controller = player.GetComponent<CharacterController>();
		if (playerRot && controller)
		{
			Vector3 forward = Vector3::Transform(Vector3::Forward, Transform::Quat(*playerRot));
			forward.y = 0.0f;
			forward.Normalize();
			controller->ForwardDirection(forward);
			controller->onCustomMove_.Bind([](float) {});
		}
	}

	// ゲームから戻ってきたときはイントロを飛ばして、カメラが進んだ後の状態から始める
	if (introPlayed_)
	{
		if (Actor logoActor = world.GetActor("Logo"))
		{
			if (Position* logoPos = logoActor.GetComponent<Position>())
			{
				logoPos->y_ = logoY_;
			}
			logoActor.Active(true);
		}
		// ここで直接出すとStageSelectButtonControllerのOnStartより先にOnTickが走って落ちるので1フレーム遅らせる
		Reveal();

		// Teleportを呼ぶとブレンドなしで切り替わる、位置と向きはBrain1のまま
		Actor brainActor = world.GetActor("CameraBrain");
		Actor brain1Actor = world.GetActor("CameraBrain1");
		if (brainActor && brain1Actor)
		{
			CameraBrain* brain = brainActor.GetComponent<CameraBrain>();
			CameraBrain* brain1 = brain1Actor.GetComponent<CameraBrain>();
			Position* brain1Pos = brain1Actor.GetComponent<Position>();
			if (brain && brain1 && brain1Pos)
			{
				brain1->weight_ = brain->weight_ + 1;
				brain1->Teleport(Vector3(brain1Pos->x_, brain1Pos->y_, brain1Pos->z_), brain1->direction_);
			}
		}

		// 位置はキャラコンが持ってるのでPositionじゃなくてTeleportで動かす
		if (Actor player = world.GetActor("Player"))
		{
			if (CharacterController* controller = player.GetComponent<CharacterController>())
			{
				controller->onCustomMove_.Unbind();
				controller->Teleport(landPosition_);
				controller->ForwardDirection(Vector3::Backward);
			}
		}
		playerPhase_ = PlayerPhase::Finish;
	}
}

void TitleControlSystem::OnTick(float elapsedTime)
{
	World& world = GetWorld();
	Actor player = world.GetActor("Player");
	if (!player)
	{
		return;
	}

	// LogoとStartExitのYを書き換えるだけ、Dropで2回使う
	auto placeY = [&world](const char* name, float y)
		{
			if (Actor actor = world.GetActor(name))
			{
				if (Position* pos = actor.GetComponent<Position>())
				{
					pos->y_ = y;
				}
			}
		};

	Rotation* playerRot = player.GetComponent<Rotation>();
	CharacterController* controller = player.GetComponent<CharacterController>();
	Animator* animator = player.GetComponent<Animator>();

	switch (playerPhase_)
	{
	case PlayerPhase::Tilt:
	case PlayerPhase::Return:
	{
		// 傾けるのも戻すのも同じ処理なので、違うのは止める角度と符号だけ
		float step = 50.0f * elapsedTime;
		if (playerPhase_ == PlayerPhase::Tilt)
		{
			// 最後のフレームで30度を超えないように残りの分だけ回す
			if (playerDegree_ + step >= 30.0f)
			{
				step = 30.0f - playerDegree_;
				playerPhase_ = PlayerPhase::Hold;
			}
		}
		else
		{
			if (playerDegree_ - step <= 0.0f)
			{
				step = playerDegree_;
				playerPhase_ = PlayerPhase::Wait;
			}
			step = -step;
		}
		playerDegree_ += step;

		// deltaを先に掛けると自分の前方向が軸になる、逆にするとワールド軸になってxがずれる
		Quaternion delta = Quaternion::CreateFromAxisAngle(Vector3::Forward, -ToRadians(step));
		Quaternion rotation = delta * Transform::Quat(*playerRot);
		playerRot->x_ = rotation.x;
		playerRot->y_ = rotation.y;
		playerRot->z_ = rotation.z;
		playerRot->w_ = rotation.w;
		break;
	}
	case PlayerPhase::Hold:
	{
		// 30度で少し止める
		phaseTimer_ += elapsedTime;
		if (phaseTimer_ >= 0.75f)
		{
			phaseTimer_ = 0.0f;
			playerPhase_ = PlayerPhase::Return;
		}
		break;
	}
	case PlayerPhase::Wait:
	{
		// 戻したあともちょっと止めてからジャンプ
		phaseTimer_ += elapsedTime;
		if (phaseTimer_ >= 0.3f)
		{
			phaseTimer_ = 0.0f;
			playerPhase_ = PlayerPhase::Jump;
		}
		break;
	}
	case PlayerPhase::Jump:
	{
		if (animator)
		{
			animator->SetTrigger("Jump");
		}
		if (controller)
		{
			// ここからはキャラコンに動かしてもらう
			controller->onCustomMove_.Unbind();

			// モデルの顔が-Zを向いてるので、見た目の前はForwardDirectionの逆
			// 後ろ右に飛ばしたいので、そこから少し角度をずらして調整してる
			Vector3 front = -controller->ForwardDirection();
			Vector3 right = Vector3(front.z, 0.0f, -front.x);
			Vector3 direction = front - right;
			direction = Vector3::Transform(direction, Quaternion::CreateFromAxisAngle(Vector3::Up, ToRadians(-15.0f)));
			controller->MoveDirection(direction);
			controller->Jump();

			// 空中で-180度まで振り向かせる、frontを出したあとに変えないと飛ぶ向きもずれる
			controller->ForwardDirection(Vector3::Backward);
		}
		playerPhase_ = PlayerPhase::Takeoff;
		break;
	}
	case PlayerPhase::Takeoff:
	{
		// Jumpしたフレームはまだ地面判定が残ってるので、一回離れるのを待つ
		if (controller && !controller->OnGround())
		{
			playerPhase_ = PlayerPhase::Land;
		}
		break;
	}
	case PlayerPhase::Land:
	{
		if (controller && controller->OnGround())
		{
			controller->MoveDirection(Vector3::Zero);

			// 戻ってきたときにここに置きたいので覚えておく
			if (Position* playerPos = player.GetComponent<Position>())
			{
				landPosition_ = Vector3(playerPos->x_, playerPos->y_, playerPos->z_);
			}
			if (animator)
			{
				animator->SetTrigger("Land");
			}
			if (Actor cameraBrainActor = world.GetActor("CameraBrain"))
			{
				if (CameraBrain* cameraBrain = cameraBrainActor.GetComponent<CameraBrain>())
				{
					cameraBrain->Shake(1.5f, 0.3f, 20.0f);
				}
			}
			// 着地に合わせてロゴとボタンを出す、位置はOnStartで上に逃がしてある
			if (Actor logoActor = world.GetActor("Logo"))
			{
				logoActor.Active(true);
			}
			if (Actor startExitActor = world.GetActor("StartExit"))
			{
				startExitActor.Active(true);
			}
			phaseTimer_ = 0.0f;
			playerPhase_ = PlayerPhase::Drop;
		}
		break;
	}
	case PlayerPhase::Drop:
	{
		// 0.6秒で元の位置まで降らす、3乗してるので最後ゆっくり止まる
		// キャンバスはYが下向きプラスなので、上にいるときはマイナス
		phaseTimer_ += elapsedTime;
		float rate = Min(phaseTimer_ / 0.6f, 1.0f);
		float remain = 1.0f - rate;
		float offset = 600.0f * remain * remain * remain;

		placeY("Logo", logoY_ - offset);
		placeY("StartExit", startExitY_ - offset);

		if (rate >= 1.0f)
		{
			introPlayed_ = true;
			phaseTimer_ = 0.0f;
			playerPhase_ = PlayerPhase::Select;
		}
		break;
	}
	case PlayerPhase::Select:
	{
		Actor startActor = world.GetActor("StartUI");
		Actor exitActor = world.GetActor("ExitUI");
		Button* startButton = startActor ? startActor.GetComponent<Button>() : nullptr;
		Button* exitButton = exitActor ? exitActor.GetComponent<Button>() : nullptr;

		// 音はTitleChapterChangeSystemと同じやつを使う
		AudioSource* hoverAudio = nullptr;
		if (Actor hoverAudioActor = world.GetActor("AudioTitleHover"))
		{
			hoverAudio = hoverAudioActor.GetComponent<AudioSource>();
		}
		AudioSource* clickAudio = nullptr;
		if (Actor clickAudioActor = world.GetActor("AudioTitleButton"))
		{
			clickAudio = clickAudioActor.GetComponent<AudioSource>();
		}

		// カーソルが乗ったら音を鳴らして少し大きくする、StartとExitで同じなのでまとめてる
		auto hover = [&](Actor actor, Button* button)
			{
				if (!button)
				{
					return;
				}
				if (button->IsBecomeOnCursor() && hoverAudio)
				{
					hoverAudio->Play();
				}
				if (Scale* scale = actor.GetComponent<Scale>())
				{
					float targetSize = button->IsOnCursor() ? 1.1f : 1.0f;
					scale->x_ = Lerp(scale->x_, targetSize, 10.0f * elapsedTime);
					scale->y_ = Lerp(scale->y_, targetSize, 10.0f * elapsedTime);
				}
			};
		hover(startActor, startButton);
		hover(exitActor, exitButton);

		if (startButton && startButton->IsClick())
		{
			if (clickAudio)
			{
				clickAudio->Play();
			}
			// Startはボタンを消してカメラを前に進める
			if (Actor startExitActor = world.GetActor("StartExit"))
			{
				startExitActor.Active(false);
			}
			Advance();
			playerPhase_ = PlayerPhase::Finish;
		}
		else if (exitButton && exitButton->IsClick())
		{
			if (clickAudio)
			{
				clickAudio->Play();
			}
			// Exitはそのままゲーム終了
			GetWorld().GetService<Application>()->RequestQuit();
			playerPhase_ = PlayerPhase::Finish;
		}
		break;
	}
	case PlayerPhase::Finish:
	{
		break;
	}
	}
}

Coroutine TitleControlSystem::Advance()
{
	World& world = GetWorld();
	Actor brainActor = world.GetActor("CameraBrain");
	Actor brain1Actor = world.GetActor("CameraBrain1");
	if (!brainActor || !brain1Actor)
	{
		co_return;
	}

	CameraBrain* brain = brainActor.GetComponent<CameraBrain>();
	CameraBrain* brain1 = brain1Actor.GetComponent<CameraBrain>();
	if (!brain || !brain1)
	{
		co_return;
	}

	// 重みが一番大きいBrainに切り替わるので、Brain1を上げればブレンド時間かけて前に進む
	brain1->weight_ = brain->weight_ + 1;

	// ここまで来たら次からはこの後の状態から始める
	introPlayed_ = true;

	// カメラが進み切ってからステージ選択を出す
	SC_COROUTINE(Coroutine::WaitForSeconds(brain1->blendTime_));

	if (Actor buttonsActor = world.GetActor("Buttons"))
	{
		buttonsActor.Active(true);
	}
	if (Actor leftActor = world.GetActor("Left"))
	{
		leftActor.Active(true);
	}
	if (Actor rightActor = world.GetActor("Right"))
	{
		rightActor.Active(true);
	}
}

Coroutine TitleControlSystem::Reveal()
{
	// コルーチンはフレームの頭で再開するので、出したフレームでもOnStartからちゃんと呼ばれる
	SC_COROUTINE(Coroutine::WaitForFrames(1));

	World& world = GetWorld();
	if (Actor buttonsActor = world.GetActor("Buttons"))
	{
		buttonsActor.Active(true);
	}
	if (Actor leftActor = world.GetActor("Left"))
	{
		leftActor.Active(true);
	}
	if (Actor rightActor = world.GetActor("Right"))
	{
		rightActor.Active(true);
	}
}