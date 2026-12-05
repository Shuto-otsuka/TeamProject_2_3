#include "UserProject/Script/BulletController.h"
#include"UserProject/Script/PlayerController.h"
#include"UserProject/Script/StopController.h"
#include"UserProject/Script/BallReseterController.h"
#include"UserProject/Script/HintSystem.h"
#include"AnnounceController.h"
#include<SeedCore/ScLog.h>
#include<SeedCore/ScPrefab.h>
#include<SeedCore/ScScreen.h>

void BulletController::OnStart()
{
    player = GetWorld().GetActor("Player");
    hintAudioActor = GetWorld().GetActor("AudioHint");
    thirdPersonCameraActor = GetWorld().GetActor("CameraBrain");
    firstPersonCameraActor = GetWorld().GetActor("FirstPersonCameraBrain");
    announce = GetWorld().GetActor("Announce");
    playerController = player.GetComponent<PlayerController>();
    linearVelocity = GetActor().GetComponent<SeedCore::LinearVelocity>();
    angularVelocity = GetActor().GetComponent<SeedCore::AngularVelocity>();

    SeedCore::Actor stopAudioActor = GetWorld().GetActor("AudioMoveStop");
    if (stopAudioActor)stopAudio = stopAudioActor.GetComponent<SeedCore::AudioSource>();
}

void BulletController::OnTick(float elapsedTime)
{
    //大量に出てくるオブジェクトはアドレスが変わる可能性があるためコンポネントを取得
    linearVelocity = GetActor().GetComponent<SeedCore::LinearVelocity>();
    angularVelocity = GetActor().GetComponent<SeedCore::AngularVelocity>();
    scale = GetActor().GetComponent<SeedCore::Scale>();
    position = GetActor().GetComponent<SeedCore::Position>();
    rotation = GetActor().GetComponent<SeedCore::Rotation>();
    rigidbody = GetActor().GetComponent<SeedCore::Rigidbody>();
    playerController = player.GetComponent<PlayerController>();

    //移動処理
    Move(elapsedTime);
    //生存時間が終了したら削除
    UpdateAliveTime(elapsedTime);
    //ストップタイマー更新処理
    UpdateStopTimer(elapsedTime);
}

void BulletController::OnTriggerEnter(SeedCore::Actor other)
{
    //通常時じゃなければ終了
    if (state != State::NORMAL)return;

    //ヒットしたアクターの取得
    SeedCore::Actor hitActor = other;
    SeedCore::Name* hitActorName = other.GetComponent<SeedCore::Name>();

    if (hitActor.HasTag("BallReseter"))
    {
        //ボール位置をリセットするやつに当たった
        BallReseterController* ballReseterController = hitActor.GetComponent<BallReseterController>();
        if (ballReseterController)
            ballReseterController->Reset();
        Remove();
        return;
    }

    if (hitActor.HasTag("Hint"))
    {
        //ヒントに当たった
        HintSystem* hintSystem = hitActor.GetComponent<HintSystem>();
        if (hintSystem)
        {
            if (hintAudioActor)
            {
                SeedCore::AudioSource* hintAudio = hintAudioActor.GetComponent<SeedCore::AudioSource>();
                if(hintAudio)hintAudio->Play();
            }
            hintSystem->Startup();
        }
        Remove();
        return;
    }

    if (hitActor.HasTag("GravityArea"))
    {
        //重力エリアならフラグONにして終了
        isGravityArea = true;
        return;
    }

    if (hitActor.HasTag("NoScaffoldArea"))
    {
        //足場作れないエリアならフラグONにして終了
        isNoScaffoldArea = true;
        return;
    }

    //プレイヤー、もしくはエリア(トリガー)なら終了
    if (hitActor.LayerName() == "Player" || hitActor.LayerName() == "Area")return;

    if (!hitActor.HasTag("CanStop"))
    {
        //止められるオブジェクトじゃない
        SC_LOG_NOTICE("止められないやつに当たった");

        if (isGravityArea)
        {
            //重力エリアであれば停止
            Stop();
            
            //エフェクト生成
            SeedCore::Actor stopEffect = SeedCore::Prefab::Spawn("StopEffect.prefab");
            if (stopEffect)
            {
                SeedCore::Position* stopEffectPosition = stopEffect.GetComponent<SeedCore::Position>();
                stopEffectPosition->x_ = position->x_;
                stopEffectPosition->y_ = position->y_;
                stopEffectPosition->z_ = position->z_;
            }
        }
        else
        {
            //エフェクト生成
            SeedCore::Actor stopEffect = SeedCore::Prefab::Spawn("DisappearEffect.prefab");
            if (stopEffect)
            {
                SeedCore::Position* stopEffectPosition = stopEffect.GetComponent<SeedCore::Position>();
                stopEffectPosition->x_ = position->x_;
                stopEffectPosition->y_ = position->y_;
                stopEffectPosition->z_ = position->z_;
            }

            if (!GetActor().HasTag("BulletSmall"))
            {
                if (announce)
                {
                    AnnounceController* announceController = announce.GetComponent<AnnounceController>();
                    announceController->StartAnnounce(AnnounceController::Type::BULLET_DESTROY);
                }
            }

            //重力エリアじゃなければ消して終了
            Remove();
        }
        return;
    }

    if (hitActor.HasTag("Bullet"))
    {
        //弾に当たった場合
        SC_LOG_NOTICE("弾に当たった");

        BulletController* hitBulletController = other.GetComponent<BulletController>();
        //相手の弾のステートによって処理を変える
        switch (hitBulletController->GetState())
        {
        case State::NORMAL:
        {
            if (isNoScaffoldArea)
            {
                //足場作れないエリアならどちらも消す
                Remove();
                hitBulletController->Remove();

                //エフェクト生成
                SeedCore::Actor stopEffect = SeedCore::Prefab::Spawn("DisappearEffect.prefab");
                if (stopEffect)
                {
                    SeedCore::Position* stopEffectPosition = stopEffect.GetComponent<SeedCore::Position>();
                    stopEffectPosition->x_ = position->x_;
                    stopEffectPosition->y_ = position->y_;
                    stopEffectPosition->z_ = position->z_;
                }

                if (announce)
                {
                    //アナウンス
                    AnnounceController* announceController = announce.GetComponent<AnnounceController>();
                    announceController->StartAnnounce(AnnounceController::Type::NO_SCAFFOLD);
                }

                return;
            }
            else
            {
                //自分の方が長く生きてたら終了
                //後で撃ったやつが先撃ってたやつに対して効果を発動するため
                if (aliveTimer > hitBulletController->GetAliveTimer())return;

                hitBulletController->Stop();//停止

                //エフェクト生成
                SeedCore::Actor stopEffect = SeedCore::Prefab::Spawn("StopEffect.prefab");
                if (stopEffect)
                {
                    SeedCore::Position* stopEffectPosition = stopEffect.GetComponent<SeedCore::Position>();
                    stopEffectPosition->x_ = position->x_;
                    stopEffectPosition->y_ = position->y_;
                    stopEffectPosition->z_ = position->z_;
                }

                Remove();//自分は削除

                if (stopAudio)stopAudio->Play();
                return;
            }
            break;
        }
        case State::STOP:
        {
            //既に停止中の弾に当たった

            if (isGravityArea)
            {
                //重力エリアであればRigidbodyをDynamicにして停止
                Stop();
                //エフェクト生成
                SeedCore::Actor stopEffect = SeedCore::Prefab::Spawn("StopEffect.prefab");
                if (stopEffect)
                {
                    SeedCore::Position* stopEffectPosition = stopEffect.GetComponent<SeedCore::Position>();
                    stopEffectPosition->x_ = position->x_;
                    stopEffectPosition->y_ = position->y_;
                    stopEffectPosition->z_ = position->z_;
                }
            }
            else
            {
                //重力エリアじゃなければ消して終了
                Remove();
                return;
            }
            break;
        }
        case State::STICK:
        {
            if (isGravityArea)
            {
                //重力エリアであればRigidbodyをDynamicにして停止
                Stop();
            }
            else
            {
                //当たった弾が止めている相手のギミックを止める
                float stopTime = aliveTime - aliveTimer;
                hitBulletController->GetNowStick()->Stop(stopTime);
                //自分は動きを止めてギミックにくっついたという判定にする
                state = State::STICK;
                //止めている相手を保存
                nowStick = hitBulletController->GetNowStick();

                if (stopAudio)stopAudio->Play();
            }
            break; 
        }
        default:
            break;
        }
    }
    else
    {
        //ギミック停止処理
        SC_LOG_NOTICE("ギミックにあたった");

        //停止を制御するコンポネント
        StopController* stopController = other.GetComponent<StopController>();
        //止める時間を残りの生存時間にする
        float stopTime = aliveTime - aliveTimer;
        //止める
        stopController->Stop(stopTime);

        //エフェクト生成
        SeedCore::Actor stopEffect = SeedCore::Prefab::Spawn("StopEffect.prefab");
        if (stopEffect)
        {
            SeedCore::Position* stopEffectPosition = stopEffect.GetComponent<SeedCore::Position>();
            stopEffectPosition->x_ = position->x_;
            stopEffectPosition->y_ = position->y_;
            stopEffectPosition->z_ = position->z_;
        }

        //自分は動きを止めてギミックにくっついたという判定にする
        state = State::STICK;
        //止めている相手を保存
        nowStick = stopController;
        //くっついたところのオフセットを保存
        SeedCore::Vector3 nowStickPosition = nowStick->GetActor().WorldMatrix().Translation();
        stickOffset = SeedCore::Transform::Vector(*position) - nowStickPosition;

        if (stopAudio)stopAudio->Play();
    }
}

void BulletController::OnTriggerExit(SeedCore::Actor other)
{
    //ヒットしたアクターの取得
    SeedCore::Actor hitActor = other;

    if (hitActor.HasTag("GravityArea"))
    {
        //重力エリアならフラグOFF
        isGravityArea = false;
        return;
    }

    if (hitActor.HasTag("NoScaffoldArea"))
    {
        //足場作れないエリアならフラグOFF
        isNoScaffoldArea = false;
        return;
    }
}

void BulletController::SetParam(const SeedCore::Vector3& startPosition,const SeedCore::Vector3& moveDirection, float chargeRate,int cost)
{
    //発射されたタイミングでパラメータをセット
    scale = GetActor().GetComponent<SeedCore::Scale>();
    position = GetActor().GetComponent<SeedCore::Position>();
    rotation = GetActor().GetComponent<SeedCore::Rotation>();
    rigidbody = GetActor().GetComponent<SeedCore::Rigidbody>();

    SeedCore::World& world = GetWorld();

    //初期位置をセット
    this->startPosition = startPosition;
    position->x_ = startPosition.x;
    position->y_ = startPosition.y;
    position->z_ = startPosition.z;

    //進行方向をセット
    this->moveDirection = moveDirection;
    //回転方向をセット
    turnAxis.Normalize();

    //チャージ率からサイズ、スピード、生存時間を計算
    size = SeedCore::Lerp(minSize, maxSize, chargeRate);//チャージされているほど大きい
    speed = SeedCore::Lerp(maxSpeed, minSpeed, chargeRate);//チャージされているほど遅い
    aliveTime = SeedCore::Lerp(minAliveTime, maxAliveTime, chargeRate);//チャージされているほど生存時間が長い

    //chargeRateによってサイズが分かるようにタグを追加
    if (chargeRate <= 0.33f)
    {
        GetActor().AddTag("BulletSmall");
        GetActor().Layer("BulletSmall");//格子と当たらないためのレイヤー設定
    }
    else if (chargeRate <= 0.66f)
    {
        GetActor().AddTag("BulletMedium");
    }
    else
    {
        GetActor().AddTag("BulletBig");
    }

    //スケールをセット
    scale->x_ = size;
    scale->y_ = size;
    scale->z_ = size;

    SC_LOG_NOTICE("{}", std::to_string(size));

    //コストをセット
    this->cost = cost;
}

void BulletController::Stop()
{
    //停止処理
   
    //停止ステートにする
    state = State::STOP;

    //重力エリアであればRigidbodyをDynamicをする
    if (isGravityArea)
    {
        isDynamicWait = true;
        //回転を0にする
        rigidbody->MoveTo({ position->x_,position->y_,position->z_ }, SeedCore::Quaternion::Identity, dynamicWaitTimer / 2.0f);
    }
    else
    {
        //衝突判定ON
        rigidbody->isTrigger_ = false;
        rigidbody->Dispatch();
    }
   
    rigidbody->followFoothold_ = true;
    rigidbody->Dispatch();

    //速度を0にする
    linearVelocity->x_ = 0.0f;
    linearVelocity->y_ = 0.0f;
    linearVelocity->z_ = 0.0f;
    //回転速度を0にする
    angularVelocity->x_ = 0.0f;
    angularVelocity->y_ = 0.0f;
    angularVelocity->z_ = 0.0f;

    //ストップタイマーを出現させる
    stopTimer = SeedCore::Prefab::Spawn(SeedCore::String("StopTimerText.prefab"));
    stopTimerText = stopTimer.GetComponent<SeedCore::Text>();
    //スクリーン座標変換&オフセットを適応
    //ただのテキスト表示なため回転を考慮しない
    stopTimerPosition = stopTimer.GetComponent<SeedCore::Position>();
    SeedCore::Vector3 worldPosition;
    worldPosition.x = position->x_ + stopTimerOffset.x;
    worldPosition.y = position->y_ + stopTimerOffset.y;
    worldPosition.z = position->z_ + stopTimerOffset.z;
    SeedCore::Vector2 screenPosition = SeedCore::ScreenSpace::WorldToScreen(worldPosition);
    stopTimerPosition->x_ = screenPosition.x;
    stopTimerPosition->y_ = screenPosition.y;
}

void BulletController::UpdateAliveTime(float elapsedTime)
{
    aliveTimer += elapsedTime;
    if (aliveTimer >= aliveTime)
    {
        //生存時間が終了したら削除
        Remove();
        return;
    }
}

void BulletController::UpdateStopTimer(float elapsedTime)
{
    //タイマーがなければ以下の処理を行わない
    if (!stopTimer)return;

    stopTimerText = stopTimer.GetComponent<SeedCore::Text>();
    stopTimerPosition = stopTimer.GetComponent<SeedCore::Position>();
    SeedCore::Active* stopTimerActive = stopTimer.GetComponent<SeedCore::Active>();

    //タイマーの更新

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
    SeedCore::Vector3 cameraToBullet = SeedCore::Transform::Vector(*position) - SeedCore::Transform::Vector(*cameraPosition);
    cameraToBullet.Normalize();
    if (cameraFront.Dot(cameraToBullet) < 0.0f)
    {
        //カメラが爆弾と真反対の方向向いてたらテキストを表示しない
        stopTimerActive->active_ = false;
    }
    else
    {
        stopTimerActive->active_ = true;

        //残りの生存時間を停止時間とする
        float stopTime = aliveTime - aliveTimer;
        //小数点第一以下を切り捨て
        float stopTimeSca10 = stopTime * 10.0f;
        int stopTimeInt = static_cast<int>(stopTimeSca10);
        float stopTimeDisplay = static_cast<float>(stopTimeInt) / 10.0f;
        //テキスト反映
        std::string stopTimeStr = std::format("Stop {:.1f}", stopTimeDisplay);
        //実体化している弾であれば軽いか重いかを表示
        if (rigidbody->bodyType_ == SeedCore::Rigidbody::BodyType::Dynamic)
            GetActor().HasTag("BulletSmall") ? stopTimeStr += " 軽" : stopTimeStr += " 重";
        stopTimerText->text_ = SeedCore::String(stopTimeStr);

        //スクリーン座標変換&オフセットを適応
        SeedCore::Vector3 worldPosition;
        worldPosition.x = position->x_ + stopTimerOffset.x;
        worldPosition.y = position->y_ + stopTimerOffset.y;
        worldPosition.z = position->z_ + stopTimerOffset.z;
        SeedCore::Vector2 screenPosition = SeedCore::ScreenSpace::WorldToScreen(worldPosition);
        stopTimerPosition->x_ = screenPosition.x;
        stopTimerPosition->y_ = screenPosition.y;
    }
}

void BulletController::Remove()
{
    playerController->SubCostGauge(cost);//自分が圧迫してた分のコストを戻す
    GetWorld().DestroyActor(GetActor());//削除

    if (state != State::STOP)return;//停止中じゃなければ以下の処理を行わない

    //破棄後に触らないように移動
    stopTimerText = nullptr;
    stopTimerPosition = nullptr;
    //ストップタイマーを削除
    GetWorld().DestroyActor(stopTimer);
    //stopTimerText = nullptr;
    //stopTimerPosition = nullptr;
}

void BulletController::Move(float elapsedTime)
{
    //移動・回転処理

    //停止中なら終了
    if (state != State::NORMAL || !position || !rotation || !rigidbody)
    {
        //常に回転0
        if (rigidbody && rigidbody->bodyType_ == SeedCore::Rigidbody::BodyType::Kinematic)
        {
            if (isDynamicWait)
            {
                dynamicWaitTimer -= elapsedTime;
                if (dynamicWaitTimer <= 0.0f)
                {
                    isDynamicWait = false;
                    rigidbody->bodyType_ = SeedCore::Rigidbody::BodyType::Dynamic;
                    rigidbody->freezeRotationX_ = true;
                    rigidbody->freezeRotationY_ = true;
                    rigidbody->freezeRotationZ_ = true;
                    //衝突判定ON
                    rigidbody->isTrigger_ = false;

                    rigidbody->Dispatch();

                    //速度を0にする
                    linearVelocity->x_ = 0.0f;
                    linearVelocity->y_ = 0.0f;
                    linearVelocity->z_ = 0.0f;
                    //回転速度を0にする
                    angularVelocity->x_ = 0.0f;
                    angularVelocity->y_ = 0.0f;
                    angularVelocity->z_ = 0.0f;
                    
                }
            }
            else
            {
                if (position)
                {
                    if (nowStick)
                    {
                        //何かにくっついてるときそのくっついてるオブジェクトに追従する
                        SeedCore::Vector3 nowStickPosition = nowStick->GetActor().WorldMatrix().Translation();
                        SeedCore::Vector3 stickPosition = nowStickPosition + stickOffset;
                        rigidbody->MoveTo({ stickPosition.x,stickPosition.y,stickPosition.z }, SeedCore::Quaternion::Identity, 0.01f);
                    }
                    else
                    {
                        //回転を0にする
                        if (position)rigidbody->MoveTo({ position->x_,position->y_,position->z_ }, SeedCore::Quaternion::Identity, 0.01f);
                    }
                }
            }
        }

        return;
    }

    

    //moveDirectionの方向に移動
    SeedCore::Vector3 moveTarget = SeedCore::Transform::Vector(*position) + (moveDirection * speed * elapsedTime);

    //turnAxisを軸に回転
    SeedCore::Quaternion quaternion = SeedCore::Quaternion::CreateFromAxisAngle(turnAxis, turnSpeed * elapsedTime);
    quaternion = SeedCore::Transform::Quat(*rotation) * quaternion;

    //キネマティック剛体を動かす
    rigidbody->MoveTo(moveTarget, quaternion, 0.01f);

    if ((SeedCore::Transform::Vector(*position) - startPosition).Length() >= playerController->GetBulletRemoveDistance())
    {
        //一定距離飛んだら消す
        Remove();
        return;
    }
}
