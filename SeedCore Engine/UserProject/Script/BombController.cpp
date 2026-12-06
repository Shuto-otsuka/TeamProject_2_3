#include "UserProject/Script/BombController.h"
#include"UserProject/Script/StopController.h"
#include"UserProject/Script/PlayerController.h"
#include"AnnounceController.h"
#include"BombExplosionController.h"
#include<SeedCore/ScDebug.h>
#include<SeedCore/ScPrefab.h>
#include<SeedCore/ScScreen.h>
#include<SeedCore/ScLog.h>
#include<SeedCore/ScScene.h>
#include <PhysicsEngine/Physics/Physics.h>
#include <format>

void BombController::OnStart()
{
    myRigid = GetActor().GetComponent<SeedCore::Rigidbody>();
    rotation = GetActor().GetComponent<SeedCore::Rotation>();
    linearVelocity = GetActor().GetComponent<SeedCore::LinearVelocity>();
    angularVelocity = GetActor().GetComponent<SeedCore::AngularVelocity>();
    stopController = GetActor().GetComponent<StopController>();

    thirdPersonCameraActor = GetWorld().GetActor("CameraBrain");
    firstPersonCameraActor = GetWorld().GetActor("FirstPersonCameraBrain");
    player = GetWorld().GetActor("Player");
    announce = GetWorld().GetActor("Announce");

    UpdateMoveTarget();

    bombTimer = SeedCore::Prefab::Spawn("BombTimerText.prefab");

    explosionAudio = GetActor().GetComponent<SeedCore::AudioSource>();
    SeedCore::DynamicArray<SeedCore::Actor> children = GetActor().Children();
    SeedCore::Actor bombCountAudioActor = children[0];
    if (bombCountAudioActor)bombCountAudio = bombCountAudioActor.GetComponent<SeedCore::AudioSource>();

    while (true)
    {
        //ターゲットへのベクトルの長さがゼロベクトルじゃなくなるまで方向を変え続ける
        SeedCore::Vector3 direction = targetPoints[endNum] - targetPoints[startNum];

        if (direction.Length() > 0.001f)break;

        startNum++;
        if (startNum > 3)startNum = 0;
        endNum++;
        if (endNum > 3)endNum = 0;
    }

    SeedCore::Material* material = GetActor().GetComponent<SeedCore::Material>();
    defaultMaterial_ = material->materialIDs_.at(0);
    stopMaterial_ = SeedCore::Scene::AssetID("bomb_Stop_M.material");
}

void BombController::OnTick(float elapsedTime)
{
    myRigid = GetActor().GetComponent<SeedCore::Rigidbody>();
    rotation = GetActor().GetComponent<SeedCore::Rotation>();
    linearVelocity = GetActor().GetComponent<SeedCore::LinearVelocity>();
    angularVelocity = GetActor().GetComponent<SeedCore::AngularVelocity>();
    stopController = GetActor().GetComponent<StopController>();

    bombTimerText = bombTimer.GetComponent<SeedCore::Text>();
    bombTimerPosition = bombTimer.GetComponent<SeedCore::Position>();

    SeedCore::Material* material = GetActor().GetComponent<SeedCore::Material>();

    if (stopController->IsStop())
    {
        material->Set(stopMaterial_, "bomb_M");

        //カウントダウンの音が再生されていた場合一時停止
        if (bombCountAudio && isBombCountAudioPlayed)bombCountAudio->Pause();

        //停止中
        linearVelocity->x_ = 0.0f;
        linearVelocity->y_ = 0.0f;
        linearVelocity->z_ = 0.0f;
        angularVelocity->x_ = 0.0f;
        angularVelocity->y_ = 0.0f;
        angularVelocity->z_ = 0.0f;

        //停止中は爆弾のタイマーを非表示にする
        bombTimerText->text_ = "";
    }
    else
    {
        material->Set(defaultMaterial_, "bomb_M");

        //カウントダウンの音が再生されていた場合再開
        if (bombCountAudio && isBombCountAudioPlayed)bombCountAudio->Resume();

        bool change = false;

        if (!isBlocked)
        {
            //前に障害物がある状態でなければ進行度を進める
            moveRate += moveSpeed * elapsedTime;
            if (moveRate >= 1.0f)
            {
                //1を超えたら方向転換フラグをON
                change = true;
                nextStartMoveRate = moveRate - 1.0f;
                moveRate = 1.0f;
            }
        }

        SeedCore::Vector3 position = GetActor().WorldMatrix().Translation();

        //ターゲットポジションを算出
        SeedCore::Vector3 targetPosition = SeedCore::Vector3::Lerp(targetPoints[startNum], targetPoints[endNum], moveRate);

        //進行方向へのレイキャストで障害物がないかどうか確認
        SeedCore::Vector3 direction = targetPosition - position;
        SeedCore::Scale* scale = GetActor().GetComponent<SeedCore::Scale>();
        float length = direction.Length();

        direction.Normalize();
        float radius = scale->x_ / 2.0f + 0.1f;//自分自身に当たらないように調整
        SeedCore::Vector3 start = position + direction * radius;
        SeedCore::RaycastHit hit;
        SeedCore::Uint32 layerMask = ~(1 << 1) & ~(1 << 4);//プレイヤーとエリアを除くレイヤーマスク
        if (GetActor().GetService<SeedCore::Physics>()->Raycast(start, direction, length, hit, layerMask))
        {
            SeedCore::Actor hitActor = GetWorld().GetActor(hit.entityID_);
            blockActorName = hitActor.GetComponent<SeedCore::Name>()->name_;
            if (hitActor == GetActor())
            {
                isBlocked = false;
            }
            else
            {
                isBlocked = true;
            }
        }
        else
        {
            isBlocked = false;
        }


        //障害物が前になければ回転
        if (!isBlocked)
        {
            //進行ベクトルから回転の軸を算出し、ターゲットクォータニオンを作成
            SeedCore::Vector3 v1 = targetPosition - position;
            if (!change)
            {
                v1.Normalize();
                SeedCore::Vector3 v2 = SeedCore::Vector3::Up;
                SeedCore::Vector3 axis = v2.Cross(v1);
                float angle = turnSpeed * elapsedTime;
                SeedCore::Quaternion quaternion = SeedCore::Quaternion::CreateFromAxisAngle(axis, angle);
                quaternion = SeedCore::Transform::Quat(*rotation) * quaternion;

                //キネマティック剛体を動かす
                myRigid->MoveTo(targetPosition, quaternion, 0.01f);
            }
        }

        if (change)
        {
            //方向転換
            moveRate = nextStartMoveRate;
            nextStartMoveRate = 0.0f;

            while (true)
            {
                startNum++;
                if (startNum > 3)startNum = 0;
                endNum++;
                if (endNum > 3)endNum = 0;

                //ターゲットへのベクトルの長さがゼロベクトルじゃなくなるまで方向を変え続ける
                direction = targetPoints[endNum] - targetPoints[startNum];

                if (direction.Length() > 0.001f)break;
            }
        }

        explosionTimer += elapsedTime;

        if (explosionTimer >= explosionInterval - bombCountAudioPlayTime && !isBombCountAudioPlayed)
        {
            if (bombCountAudio)bombCountAudio->Play();
            isBombCountAudioPlayed = true;
        }

        if (explosionTimer >= explosionInterval)
        {
            explosionTimer = explosionTimer - explosionInterval;

            //爆発
            SeedCore::Physics* physics = GetActor().GetService<SeedCore::Physics>();
            SeedCore::DynamicArray<SeedCore::EntityID> entityIDs;

            //爆発範囲内のアクターを取得
            SeedCore::Vector3 position = GetActor().WorldMatrix().Translation();
            entityIDs = physics->Overlap(SeedCore::OverlapShapeKind::Sphere, SeedCore::Vector3(explosionRadius, 0.0f, 0.0f), position, SeedCore::Quaternion::Identity);

            for (auto& entityID : entityIDs)
            {
                SeedCore::Actor hitActor = GetWorld().GetActor(entityID);
                if (hitActor.HasTag("Player"))
                {
                    //Playerタグを持っていたら
                    PlayerController* playerController = hitActor.GetComponent<PlayerController>();
                    if (!playerController)continue;

                    //プレイヤーが爆発に巻き込まれたためリセット
                    playerController->Reset();
                }
                else if (hitActor.HasTag("Breakable"))
                {
                    //壊れるものだったら削除
                    SeedCore::Active* active = hitActor.GetComponent<SeedCore::Active>();
                    if (active)
                        active->active_ = false;

                    if (announce)
                    {
                        AnnounceController* announceController = announce.GetComponent<AnnounceController>();
                        if (announceController)
                        {
                            //アナウンス
                            announceController->StartAnnounce(AnnounceController::Type::BREAKE_WALL);
                        }
                    }
                }
            }

            //爆発エフェクト表示
            SeedCore::Actor bombExplosion = SeedCore::Prefab::Spawn("BombExplosion.prefab");
            BombExplosionController* bombExplosionController = bombExplosion.GetComponent<BombExplosionController>();
            bombExplosionController->SetParam(position, explosionRadius * 2.0f);

            //爆発
            if (explosionAudio)explosionAudio->Play();

            isBombCountAudioPlayed = false;
        }

        //カメラが爆弾と真反対の方向向いてるもしくは距離が遠すぎたらテキストを表示しない
        SeedCore::Active* bombCountTimerActive = bombTimer.GetComponent<SeedCore::Active>();
        PlayerController* playerController = player.GetComponent<PlayerController>();
        SeedCore::Position* cameraPosition = nullptr;
        SeedCore::Vector3 cameraFront;
        if (playerController->IsFirstPerson())
        {
            cameraPosition = firstPersonCameraActor.GetComponent<SeedCore::Position>();
            cameraFront = firstPersonCameraActor.WorldMatrix().Forward();
        }
        else
        {
            cameraPosition = thirdPersonCameraActor.GetComponent<SeedCore::Position>();
            cameraFront = thirdPersonCameraActor.WorldMatrix().Forward();
        }
        SeedCore::Vector3 cameraToBomb = position - SeedCore::Transform::Vector(*cameraPosition);
        const float maxDistance = 50.0f;
        if (cameraToBomb.Length() > maxDistance)
        {
            bombCountTimerActive->active_ = false;
        }
        else
        {
            cameraToBomb.Normalize();
            if (cameraFront.Dot(cameraToBomb) < 0.0f)
            {
                bombCountTimerActive->active_ = false;
            }
            else
            {
                bombCountTimerActive->active_ = true;

                //爆発までの残り時間
                float timer = explosionInterval - explosionTimer;
                //テキスト反映
                std::string timerStr = std::format("{:.1f}", timer); //小数点第一以下を切り捨て
                bombTimerText->text_ = SeedCore::String(timerStr);

                //タイマーのスクリーン座標を算出し、セット
                SeedCore::Vector3 timerWorldPosition = GetActor().WorldMatrix().Translation() + timerOffset;
                SeedCore::Vector2 timerScreenPosition = SeedCore::ScreenSpace::WorldToScreen(timerWorldPosition);
                bombTimerPosition->x_ = timerScreenPosition.x;
                bombTimerPosition->y_ = timerScreenPosition.y;
            }
        }
        //爆発範囲のデバッグ描画
        GetActor().GetService<SeedCore::DebugDraw>()->Sphere(GetActor().WorldMatrix().Translation(), explosionRadius, SeedCore::Color(1.0f, 0.0f, 0.0f, 0.5f));
    }
}

void BombController::OnFixedTick(float elapsedTime)
{
    
}

void BombController::OnEditorTick(float elapsedTime)
{
    UpdateMoveTarget();

    //動く方向の矢印デバッグ描画
    for (int i = 0; i < 4; i++)
    {
        int target = i < 3 ? i + 1 : 0;
        GetActor().GetService<SeedCore::DebugDraw>()->Arrow(targetPoints[i], targetPoints[target], SeedCore::Color::Red, 0.2f);
    }

    //爆発範囲のデバッグ描画
    GetActor().GetService<SeedCore::DebugDraw>()->Sphere(GetActor().WorldMatrix().Translation(), explosionRadius, SeedCore::Color(1.0f, 0.0f, 0.0f, 0.5f));
}

void BombController::OnInspectorGUI()
{
    
}

void BombController::UpdateMoveTarget()
{
    //移動する4頂点を保存
    SeedCore::Vector3 position = GetActor().WorldMatrix().Translation();

    targetPoints[0] = position;
    if (startX)
    {
        targetPoints[1] = SeedCore::Vector3(position.x + moveX, position.y, position.z);
        targetPoints[2] = SeedCore::Vector3(position.x + moveX, position.y, position.z + moveZ);
        targetPoints[3] = SeedCore::Vector3(position.x, position.y, position.z + moveZ);
    }                                               
    else                                            
    {                                               
        targetPoints[1] = SeedCore::Vector3(position.x, position.y, position.z + moveZ);
        targetPoints[2] = SeedCore::Vector3(position.x + moveX, position.y, position.z + moveZ);
        targetPoints[3] = SeedCore::Vector3(position.x + moveX, position.y, position.z);
    }
}
