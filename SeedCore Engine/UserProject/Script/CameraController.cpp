#include "UserProject/Script/CameraController.h"
#include"UserProject/Script/PlayerController.h"
#include <SeedCore/ScInput.h>    
#include <FoundationEngine/Time/GameTimer.h>

void CameraController::OnStart()
{
    SeedCore::World& world = GetWorld();
    player = world.GetActor("Player");
    crossHair = world.GetActor("CrossHair");
    position = GetActor().GetComponent<SeedCore::Position>();
    rotation = GetActor().GetComponent<SeedCore::Rotation>();
    playerPosition = player.GetComponent<SeedCore::Position>();
    playerController = player.GetComponent<PlayerController>();

    //注視点をプレイヤーの位置に設定
    smoothFocusPoint = SeedCore::Transform::Vector(*playerPosition);
    //回転初期化
    Rotate();
    isCursorLock = false;

    //位置初期化
    SeedCore::Vector3 targetPosition = SeedCore::Transform::Vector(*playerPosition);
    targetPosition.y += lookPlayerHeight;
    smoothFocusPoint = SeedCore::Vector3::Lerp(smoothFocusPoint, targetPosition, 1.0f);
    LookPlayer();

    SeedCore::Input::HideCursor();
}

void CameraController::OnTick(float elapsedTime)
{
    //注視点追従処理
    SmoothFocus(elapsedTime);
    //カメラ回転処理
    Rotate();
    //フォーカス処理
    LookPlayer();
    //ズームイン、ズームアウト処理
    UpdateZoom();
    //デバッグ関連
    UpdateDebug();
}

void CameraController::SmoothFocus(float elapsedTime)
{
    //注視点をプレイヤーの位置にLerp
    SeedCore::Vector3 targetPosition = SeedCore::Transform::Vector(*playerPosition);
    targetPosition.y += lookPlayerHeight;
    smoothFocusPoint = SeedCore::Vector3::Lerp(smoothFocusPoint, targetPosition, smoothFocusSpeed * elapsedTime);
}

void CameraController::LookPlayer()
{
    //ピッチ、ヨーから回転行列を作成
    float pitchRad = SeedCore::ToRadians(pitch);
    float yawRad = SeedCore::ToRadians(yaw + 180.0f);
    SeedCore::Matrix rotationMatrix = SeedCore::Matrix::CreateFromEuler(SeedCore::Vector3(pitchRad, yawRad, 0.0f));
    //後ろ方向をかけることで注視点からのオフセットを算出
    SeedCore::Vector3 offset = SeedCore::Vector3::TransformDirection(SeedCore::Vector3(0.0f, 0.0f, -distance), rotationMatrix);
    //ポジションを確定
    SeedCore::Vector3 p = smoothFocusPoint + offset;
    SeedCore::Transform::Vector(*position, p);
}

void CameraController::Rotate()
{
    //一人称カメラを使っているもしくはタイムスケールが0なら回転処理しない
    if (playerController->IsFirstPerson() || GetWorld().GetService<SeedCore::GameTimer>()->TimeScale() <= 0.0f)return;

    //右クリックでカーソル固定、解除切り替え
    if ((SeedCore::Input::MouseState(SeedCore::Input::MouseButton::Right, SeedCore::Input::IsPressed) && !isCursorLock) ||
        (!SeedCore::Input::MouseState(SeedCore::Input::MouseButton::Right, SeedCore::Input::IsPressed) && isCursorLock))
        ChangeCursorMode();

    //マウスカーソルが自由に動かせる状態なら回転処理しない
    if (isCursorLock)
    {   
        //マウスの移動量を取得
        SeedCore::Vector2 mouseMove = SeedCore::Input::MouseMotion();

        //マウスの移動量をピッチ、ヨーに適応
        pitch += mouseMove.y * horizontalSensitivity;
        yaw += mouseMove.x * verticalSensitivity;
        //ピッチをクランプ
        pitch = std::clamp(pitch, pitchMin, pitchMax);
        //ヨーを0から360の範囲に
        while (yaw > 360)yaw -= 360;
        while (yaw < 0)yaw += 360;
    }
    else
    {
        FollowCrossHairToCursor();
    }

    //ピッチとヨーからクォータニオンを作成
    float pitchRad = SeedCore::ToRadians(pitch);
    float yawRad = SeedCore::ToRadians(yaw + 180.0f);
    SeedCore::Quaternion quaternion = SeedCore::Quaternion::FromEuler(SeedCore::Vector3(pitchRad, yawRad, 0.0f));
    quaternion.Normalize();
    //現在のローテーションにセット
    SeedCore::Transform::Quat(*rotation, quaternion);
}

void CameraController::UpdateZoom()
{
    //ホイールでズームイン、ズームアウト
    float moveWheel = SeedCore::Input::MouseWheel();
    distance -= moveWheel * zoomSpeed;
    distance = std::clamp(distance, minDistance, maxDistance);
}

void CameraController::UpdateDebug()
{
   
}

void CameraController::FollowCrossHairToCursor()
{
    if (!crossHair)return;
    SeedCore::Position* crossHairPosition = crossHair.GetComponent<SeedCore::Position>();
    SeedCore::Vector2 mousePos = SeedCore::Input::MousePoint();
    crossHairPosition->x_ = mousePos.x;
    crossHairPosition->y_ = mousePos.y;
}

void CameraController::ChangeCursorMode()
{
    SeedCore::Active* crossHairActive = nullptr;
    if (crossHair)crossHairActive = crossHair.GetComponent<SeedCore::Active>();

    if (isCursorLock)
    {
        //カーソル固定解除、見せる
        SeedCore::Input::UnlockCursor();
        if(crossHairActive)crossHairActive->active_ = true;
        isCursorLock = false;
    }
    else
    {
        //カーソル中央固定、隠す
        SeedCore::Input::LockCursor(SeedCore::Input::MousePoint());
        if (crossHairActive)crossHairActive->active_ = false;
        isCursorLock = true;
    }
}
