#include "UserProject/Script/TitleControlSystem.h"
#include "UserProject/Script/Button.h"

#include <SeedCore/ScComponent.h>
#include <SeedCore/ScPhysics.h>
#include <SeedCore/ScInput.h>
#include <FoundationEngine/Application/Application.h>

using namespace SeedCore;

void TitleControlSystem::OnStart()
{
	World& world = GetWorld();

	titleStartAudioActor1_ = GetWorld().GetActor("AudioPeek");

	titleStartAudioActor2_ = GetWorld().GetActor("AudioWaveHand");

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
	// BGMは着地に合わせて鳴らしたいので自動再生は止めておく
	if (Actor bgmActor = world.GetActor("BGM"))
	{
		if (AudioSource* audioSource = bgmActor.GetComponent<AudioSource>())
		{
			audioSource->autoPlay_ = false;
		}
	}

	// キャラコンは向きの初期値が+Z固定なので、置いた向きを入れておかないと勝手に回る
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
		}
	}

	// ゲームから戻ってきたときはイントロを飛ばして、カメラが進んだ後の状態から始める
	if (introPlayed_)
	{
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

		// 読み込み直後だと音がまだ届いてなくてPlayが空振りするので、自動再生に任せる
		if (Actor bgmActor = world.GetActor("BGM"))
		{
			if (AudioSource* audioSource = bgmActor.GetComponent<AudioSource>())
			{
				audioSource->loop_ = true;
				audioSource->autoPlay_ = true;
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
			if (Animator* animator = player.GetComponent<Animator>())
			{
				animator->SetTrigger("Land");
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

	CharacterController* controller = player.GetComponent<CharacterController>();
	Animator* animator = player.GetComponent<Animator>();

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

	if (fade_ != fadeTarget_)
	{
		// 0.3秒で切り替える
		float step = elapsedTime / 0.3f;
		if (fadeTarget_ > fade_)
		{
			fade_ = fade_ + step > fadeTarget_ ? fadeTarget_ : fade_ + step;
		}
		else
		{
			fade_ = fade_ - step < fadeTarget_ ? fadeTarget_ : fade_ - step;
		}

		for (const char* name : { "Buttons", "Left", "Right", "BackUI" })
		{
			if (Actor actor = GetWorld().GetActor(name))
			{
				Fade(actor, fade_);
				if (fade_ <= 0.0f)
				{
					actor.Active(false);
				}
			}
		}
	}

	switch (playerPhase_)
	{
	case PlayerPhase::Intro:
	{
		//if (!animator || !controller)
		//{
		//	break;
		//}
		//
		//// titleのアニメーションに合わせて動かす、エンジン側は秒なので30fpsでフレームに直してる
		//float frame = animator->CurrentTime() * 30.0f;
		//
		//// ひょっこり(0~17)で横から滑り込んで、はける(67~102)でちょっと戻る
		//Vector3 front = -controller->ForwardDirection();
		//Vector3 right = Vector3(front.z, 0.0f, -front.x);
		//if (frame < 17.0f)
		//{
		//	controller->MoveDirection(-right * 0.5f);
		//}
		//else if (frame >= 67.0f && frame < 102.0f)
		//{
		//	controller->MoveDirection(right * 0.15f);
		//}
		//else
		//{
		//	controller->MoveDirection(Vector3::Zero);
		//}
		//
		//// 102フレームからジャンプで戻る
		//if (frame >= 102.0f)
		//{
		//	playerPhase_ = PlayerPhase::Jump;
		//}

		float frame = animator->CurrentTime() * 30.0f;
		switch (titleStartAudioState_)
		{
		case 0:
		{
			if (frame >= 17.0f)
			{
				SeedCore::AudioSource* audio = titleStartAudioActor1_.GetComponent<SeedCore::AudioSource>();
				audio->Play();
				titleStartAudioState_++;
			}
			break;
		}
		case 1:
		{
			if (frame >= 27.0f)
			{
				SeedCore::AudioSource* audio = titleStartAudioActor2_.GetComponent<SeedCore::AudioSource>();
				audio->Play();
				titleStartAudioState_++;
			}
			break;
		}
		default:
			break;
		}

		break;
	}
	case PlayerPhase::Jump:
	{
		if (controller)
		{
			// 後ろ右に飛ばしたいので、斜めの向きから少し角度をずらして調整してる
			Vector3 front = -controller->ForwardDirection();
			Vector3 right = Vector3(front.z, 0.0f, -front.x);
			Vector3 direction = front - right;
			direction = Vector3::Transform(direction, Quaternion::CreateFromAxisAngle(Vector3::Up, ToRadians(-10.0f)));
			controller->MoveDirection(direction);

			// アニメーションは121フレームが一番高いので、そこで頂点になるジャンプ力にする
			// 頂点までの時間は 上向きの速さ÷重力 なので、逆に 重力×時間 で速さが出る
			// 設定のジャンプ力は変えたくないので、跳んだらすぐ戻す
			float gravity = -player.GetService<Physics>()->Gravity().y * controller->gravityScale_;
			float jumpPower = controller->jumpPower_;
			controller->jumpPower_ = gravity * (121.0f - 102.0f) / 30.0f;
			controller->Jump();
			controller->jumpPower_ = jumpPower;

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

			// StartExitの間はカメラの方を向かせる、モデルの顔は+Z側なのでPlayerからカメラへの向き
			if (Actor brainActor = world.GetActor("CameraBrain"))
			{
				Vector3 toCamera = brainActor.WorldMatrix().Translation() - player.WorldMatrix().Translation();
				toCamera.y = 0.0f;
				toCamera.Normalize();
				controller->ForwardDirection(toCamera);
			}

			// 戻ってきたときにここに置きたいので覚えておく
			if (Position* playerPos = player.GetComponent<Position>())
			{
				landPosition_ = Vector3(playerPos->x_, playerPos->y_, playerPos->z_);
			}
			// titleからIdleに戻して、着地に合わせてカメラを揺らしてBGMを鳴らす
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
			if (Actor bgmActor = world.GetActor("BGM"))
			{
				if (AudioSource* audioSource = bgmActor.GetComponent<AudioSource>())
				{
					audioSource->loop_ = true;
					audioSource->Play();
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

		hover(startActor, startButton);
		hover(exitActor, exitButton);

		if (startButton && startButton->IsClick())
		{
			if (clickAudio)
			{
				clickAudio->Play();
			}
			// Startはロゴとボタンを消してカメラを前に進める
			if (Actor startExitActor = world.GetActor("StartExit"))
			{
				startExitActor.Active(false);
			}
			if (Actor logoActor = world.GetActor("Logo"))
			{
				logoActor.Active(false);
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
		Actor backActor = world.GetActor("BackUI");
		Button* backButton = backActor ? backActor.GetComponent<Button>() : nullptr;
		hover(backActor, backButton);

		// Buttonは非表示の間OnTickが止まってIsClickが残りっぱなしになるので、表示中＋今押したかで見る
		if (backButton && backActor.Active() && fade_ >= 1.0f && backButton->IsOnCursor() && Input::MouseState(Input::MouseButton::Left, Input::OnPressed))
		{
			if (Actor clickAudioActor = world.GetActor("AudioTitleButton"))
			{
				if (AudioSource* clickAudio = clickAudioActor.GetComponent<AudioSource>())
				{
					clickAudio->Play();
				}
			}
			Retreat();
		}
		break;
	}
	}
}

void TitleControlSystem::OnFixedTick(float elapsedTime)
{
	World& world = GetWorld();
	Actor player = world.GetActor("Player");
	CharacterController* controller = player ? player.GetComponent<CharacterController>() : nullptr;
	if (!controller)
	{
		return;
	}

	switch (playerPhase_)
	{
	case PlayerPhase::Intro:
	{
		introTimer_ += elapsedTime;
		float frame = introTimer_ * 30.0f;

		// ひょっこり(0~17)で横から滑り込んで、はける(67~102)でちょっと戻る
		Vector3 front = -controller->ForwardDirection();
		Vector3 right = Vector3(front.z, 0.0f, -front.x);
		if (frame < 17.0f)
		{
			controller->MoveDirection(-right * 0.5f);
		}
		else if (frame >= 67.0f && frame < 102.0f)
		{
			controller->MoveDirection(right * 0.15f);
		}
		else
		{
			controller->MoveDirection(Vector3::Zero);
		}

		if (frame < 102.0f)
		{
			break;
		}

		// 102フレームになったステップでそのまま跳ぶ
		Vector3 direction = front - right;
		direction = Vector3::Transform(direction, Quaternion::CreateFromAxisAngle(Vector3::Up, ToRadians(-10.0f)));
		controller->MoveDirection(direction);

		float gravity = -player.GetService<Physics>()->Gravity().y * controller->gravityScale_;
		float jumpPower = controller->jumpPower_;
		controller->jumpPower_ = gravity * (121.0f - 102.0f) / 30.0f;
		controller->Jump();
		controller->jumpPower_ = jumpPower;

		controller->ForwardDirection(Vector3::Backward);
		playerPhase_ = PlayerPhase::Takeoff;
		break;
	}
	case PlayerPhase::Takeoff:
	{
		// Jumpしたステップはまだ地面判定が残ってるので、一回離れるのを待つ
		if (!controller->OnGround())
		{
			playerPhase_ = PlayerPhase::Land;
		}
		break;
	}
	case PlayerPhase::Land:
	{
		// 着地したステップで止める、演出はOnTickのLandでやる
		if (controller->OnGround())
		{
			controller->MoveDirection(Vector3::Zero);
		}
		break;
	}
	default:
		break;
	}
}

void TitleControlSystem::Fade(Actor actor, float alpha)
{
	if (Image* image = actor.GetComponent<Image>())
	{
		image->color_.a = alpha;
	}

	for (Actor child : actor.Children())
	{
		Fade(child, alpha);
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

	for (const char* name : { "Buttons", "Left", "Right", "BackUI" })
	{
		if (Actor actor = world.GetActor(name))
		{
			Fade(actor, 0.0f);
			actor.Active(true);
		}
	}
	fade_ = 0.0f;
	fadeTarget_ = 1.0f;
}

Coroutine TitleControlSystem::Reveal()
{
	// コルーチンはフレームの頭で再開するので、出したフレームでもOnStartからちゃんと呼ばれる
	SC_COROUTINE(Coroutine::WaitForFrames(1));

	World& world = GetWorld();
	for (const char* name : { "Buttons", "Left", "Right", "BackUI" })
	{
		if (Actor actor = world.GetActor(name))
		{
			Fade(actor, 0.0f);
			actor.Active(true);
		}
	}
	fade_ = 0.0f;
	fadeTarget_ = 1.0f;
}

Coroutine TitleControlSystem::Retreat()
{
	World& world = GetWorld();

	// 戻るを押したらステージ選択のUIは全部消す
	fadeTarget_ = 0.0f;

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

	// Brain1をBrainより下げれば、Brainのブレンド時間かけて元の位置にカメラが戻る
	brain1->weight_ = brain->weight_ - 1;

	// StartExitに戻るのでまたカメラの方を向かせる
	if (Actor player = world.GetActor("Player"))
	{
		if (CharacterController* controller = player.GetComponent<CharacterController>())
		{
			Vector3 toCamera = brainActor.WorldMatrix().Translation() - player.WorldMatrix().Translation();
			toCamera.y = 0.0f;
			toCamera.Normalize();
			controller->ForwardDirection(toCamera);
		}
	}

	// カメラが戻り切ったらロゴとボタンを上からまた降らす
	// コルーチンはTransformの計算より前に動くので、ここで上に置いてから出せば元の位置は見えない
	SC_COROUTINE(Coroutine::WaitForSeconds(brain->blendTime_));

	if (Actor logoActor = world.GetActor("Logo"))
	{
		if (Position* logoPos = logoActor.GetComponent<Position>())
		{
			logoPos->y_ = logoY_ - 600.0f;
		}
		logoActor.Active(true);
	}
	if (Actor startExitActor = world.GetActor("StartExit"))
	{
		if (Position* startExitPos = startExitActor.GetComponent<Position>())
		{
			startExitPos->y_ = startExitY_ - 600.0f;
		}
		startExitActor.Active(true);
	}
	phaseTimer_ = 0.0f;
	playerPhase_ = PlayerPhase::Drop;
}