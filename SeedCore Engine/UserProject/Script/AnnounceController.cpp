#include "UserProject/Script/AnnounceController.h"

void AnnounceController::OnStart()
{
}

void AnnounceController::OnTick(float elapsedTime)
{
	SeedCore::Image* image = GetActor().GetComponent<SeedCore::Image>();
	if (isAnnounce)
	{
		//タイマー経過、フェード
		announceTimer += elapsedTime;
		if (announceTimer > announceTime)
		{
			float fadeRate = (announceTimer - announceTime) / fadeTime;
			image->color_.a = 1.0f - fadeRate;
			if (fadeRate >= 1.0f)
			{
				image->color_.a = 0.0f;
				isAnnounce = false;
			}
		}
		else
		{
			image->color_.a += elapsedTime / fadeInTime;
			if (image->color_.a > 1.0f)image->color_.a = 1.0f;
		}
	}
}

void AnnounceController::StartAnnounce(Type type)
{
	//アナウンス開始
	isAnnounce = true;
	announceTimer = 0.0f;
	SeedCore::Image* image = GetActor().GetComponent<SeedCore::Image>();
	
	//指定された画像をセット
	switch (type)
	{
	case AnnounceController::Type::FIRST_PERSON:
		image->textureID_ = firstPersonImage;
		break;
	case AnnounceController::Type::THIRD_PERSON:
		image->textureID_ = thirdPersonImage;
		break;
	case AnnounceController::Type::COST_RESET:
		image->textureID_ = costResetImage;
		break;
	case AnnounceController::Type::COST_OVER:
		image->textureID_ = costOverImage;
		break;
	case AnnounceController::Type::BALL_RESET:
		image->textureID_ = ballResetImage;
		break;
	case AnnounceController::Type::CHECK_POINT:
		image->textureID_ = checkPointImage;
		break;
	case AnnounceController::Type::DEATH:
		image->textureID_ = deathImage;
		break;
	case AnnounceController::Type::OPEN_GATE:
		image->textureID_ = openGateImage;
		break;
	case AnnounceController::Type::BREAKE_WALL:
		image->textureID_ = breakeWallImage;
		break;
	case AnnounceController::Type::SWITCH_ON:
		image->textureID_ = switchOnImage;
		break;
	case AnnounceController::Type::NO_SCAFFOLD:
		image->textureID_ = noScaffoldImage;
		break;
	case AnnounceController::Type::BULLET_DESTROY:
		image->textureID_ = bulletDestroyImage;
		break;
	case AnnounceController::Type::SAVE:
		image->textureID_ = saveImage;
		break;
	default:
		break;
	}
}
