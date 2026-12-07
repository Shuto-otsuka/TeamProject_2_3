#include "UserProject/Script/PlayerController.h"
#include "UserProject/Script/BulletController.h"
#include "UserProject/Script/StopController.h"
#include "UserProject/Script/BulletStartController.h"
#include "UserProject/Script/CheckPointAreaController.h"
#include "UserProject/Script/BulletNaviController.h"
#include "UserProject/Script/CameraController.h"
#include "UserProject/Script/AnnounceController.h"
#include "Button.h"

#include <SeedCore/ScInput.h>
#include <SeedCore/ScPrefab.h>
#include <SeedCore/ScScreen.h>
#include <SeedCore/ScPhysics.h>
#include <SeedCore/ScLog.h>
#include <SeedCore/ScScene.h>
#include <SeedCore/ScMath.h>
#include <PhysicsEngine/Physics/Physics.h>
#include <FoundationEngine/Time/GameTimer.h>

void PlayerController::OnStart()
{
    SeedCore::World& world = GetWorld();

    cameraActor = world.GetActor("MainCamera");
    cameraBrain = world.GetActor("CameraBrain");
    firstPersonCameraBrain = world.GetActor("FirstPersonCameraBrain");
    bulletNaviStart = world.GetActor("BulletStart");
    announceActor = world.GetActor("Announce");
    crossHair = world.GetActor("CrossHair");
    chargeEffectActor = world.GetActor("ChargeEffect");
    shotEffectActor = world.GetActor("ShotEffect");
    bgmActor = world.GetActor("BGM");
    pauseUIActor = world.GetActor("PauseUI");
    continueButtonActor = world.GetActor("ContinueButton");
    retryButtonActor = world.GetActor("RetryButton");
    backTitleButtonActor = world.GetActor("BackTitleButton");
    pauseSelectActor = world.GetActor("PauseSelect");
    pauseBackActor = world.GetActor("PauseBack");
    clickAudioActor = world.GetActor("AudioTitleButton");
    openAudioActor = world.GetActor("AudioLoadOpen");
    closeAudioActor = world.GetActor("AudioLoadClose");
    hoverAudioActor = world.GetActor("AudioTitleHover");

    position = GetActor().GetComponent<SeedCore::Position>();
    rotation = GetActor().GetComponent<SeedCore::Rotation>();
    scale = GetActor().GetComponent<SeedCore::Scale>();
    velocity = GetActor().GetComponent<SeedCore::LinearVelocity>();
    myCharacterController = GetActor().GetComponent<SeedCore::CharacterController>();
    myAnimator = GetActor().GetComponent<SeedCore::Animator>();
    firstPersonCameraBrainComp = firstPersonCameraBrain.GetComponent<SeedCore::CameraBrain>();
    firstPersonCameraBrainRotate = firstPersonCameraBrain.GetComponent<SeedCore::Rotation>();
    cameraController = cameraBrain.GetComponent<CameraController>();
    if (announceActor)announceController = announceActor.GetComponent<AnnounceController>();

    normalMaterial = SeedCore::Scene::AssetID("player_M.material");
    transparentMaterial = SeedCore::Scene::AssetID("player_M_T.material");

    //音取得しまくる
    SeedCore::Actor jumpAudioActor = GetWorld().GetActor("AudioJump");
    if (jumpAudioActor)jumpAudio = jumpAudioActor.GetComponent<SeedCore::AudioSource>();
    SeedCore::Actor landAudioActor = GetWorld().GetActor("AudioLand");
    if (landAudioActor)landAudio = landAudioActor.GetComponent<SeedCore::AudioSource>();
    SeedCore::Actor chargeAudioActor = GetWorld().GetActor("AudioCharge");
    if (chargeAudioActor)chargeAudio = chargeAudioActor.GetComponent<SeedCore::AudioSource>();
    SeedCore::Actor shotAudioActor = GetWorld().GetActor("AudioShot");
    if (shotAudioActor)shotAudio = shotAudioActor.GetComponent<SeedCore::AudioSource>();
    SeedCore::Actor checkPointAudioActor = GetWorld().GetActor("AudioCheckpoint");
    if (checkPointAudioActor)checkPointAudio = checkPointAudioActor.GetComponent<SeedCore::AudioSource>();

    if (bulletNaviStart)
    {
        bulletStartController = bulletNaviStart.GetComponent<BulletStartController>();
    }

    defaultGravity = myCharacterController->gravityScale_;
    //最初はチェックポイントの位置をスタート地点にする
    checkPointPosition = SeedCore::Transform::Vector(*position);
}
    

void PlayerController::OnTick(float elapsedTime)
{
    switch (state)
    {
        //ステートごとに更新処理を分岐
    case PlayerController::State::USUALLY:
        //いったん通常ステートのみ
        UpdateUsually(elapsedTime);
        break;
    default:
        break;
    }
}

void PlayerController::OnInspectorGUI()
{
    ImGui::Checkbox("isCoyote", &isCoyote);
    ImGui::InputInt("costGauge", &costGauge);
    if (firstPersonCameraBrainRotate)
    {
        float pitch = SeedCore::Transform::Euler(*firstPersonCameraBrainRotate).x;
        ImGui::InputFloat("pitch", &pitch);
    }
}

void PlayerController::OnTriggerEnter(SeedCore::Actor other)
{
    SeedCore::Actor hitActor = other;
    if(hitActor.HasTag("CheckPoint"))
    {
        //当たったのがチェックポイントだったら

        CheckPointAreaController* checkPointAreaController = other.GetComponent<CheckPointAreaController>();

        if (!checkPointAreaController->IsOn())
        {
            if (checkPointAudio)checkPointAudio->Play();

            //エフェクト生成
            SeedCore::Actor checkPointEffect = SeedCore::Prefab::Spawn("CheckPointEffect.prefab");
            if (checkPointEffect)
            {
                SeedCore::Position* checkPointEffectPosition = checkPointEffect.GetComponent<SeedCore::Position>();
                SeedCore::Vector3 checkPointPosition = hitActor.WorldMatrix().Translation();
                checkPointEffectPosition->x_ = checkPointPosition.x;
                checkPointEffectPosition->y_ = checkPointPosition.y;
                checkPointEffectPosition->z_ = checkPointPosition.z;
            }

            announceController->StartAnnounce(AnnounceController::Type::SAVE);
        }

        //if (checkPointAreaController->GetStep() > beforeCheckPointStep)
        //{
            //前回踏んだチェックポイントより先のチェックポイントだったら更新にしようと思ってたけど
            //踏んだ時点でそのチェックポイントに更新
            SeedCore::Position* hitActorPosition = other.GetComponent<SeedCore::Position>();
            checkPointPosition = SeedCore::Vector3(hitActorPosition->x_, hitActorPosition->y_, hitActorPosition->z_);
            checkPointAreaController->SetOn();

            if (checkPointAreaController->GetFirstPerson() && !isFirstPerson)
            {
                //一人称切り替えフラグがONだったらカメラ切り替え
                isFirstPerson = true;
                firstPersonCameraBrainComp->weight_ = 11;
                if(!cameraController->IsCursorLock())cameraController->ChangeCursorMode();
                if (crossHair)
                {
                    SeedCore::Active* crossHairActive = crossHair.GetComponent<SeedCore::Active>();
                    crossHairActive->active_ = true;
                }
                if (cameraActor)
                {
                    SeedCore::Camera* camera = cameraActor.GetComponent<SeedCore::Camera>();
                    if(camera)camera->fieldOfView_ = firstPersonFov;
                }
                //マテリアル切り替えで透明にする
                SeedCore::Material* material = GetActor().GetComponent<SeedCore::Material>();
                material->Set(transparentMaterial, "player_M");
                //アナウンス
                if(announceController)announceController->StartAnnounce(AnnounceController::Type::FIRST_PERSON);
                
            }
            else if(!checkPointAreaController->GetFirstPerson() && isFirstPerson)
            {
                isFirstPerson = false;
                firstPersonCameraBrainComp->weight_ = 9;
                //カーソル固定解除
                if (cameraController->IsCursorLock())cameraController->ChangeCursorMode();
                if (cameraActor)
                {
                    SeedCore::Camera* camera = cameraActor.GetComponent<SeedCore::Camera>();
                    if (camera)camera->fieldOfView_ = thirdPersonFov;
                }
                //マテリアル切り替えで不透明にする
                SeedCore::Material* material = GetActor().GetComponent<SeedCore::Material>();
                material->Set(normalMaterial, "player_M");
                //アナウンス
                if(announceController)announceController->StartAnnounce(AnnounceController::Type::THIRD_PERSON);
            }
            else
            {
                //アナウンス
                if (!checkPointAreaController->IsOn())
                {
                    if (announceController)announceController->StartAnnounce(AnnounceController::Type::CHECK_POINT);
                }
            }
        //}
            beforeCheckPointStep = checkPointAreaController->GetStep();
    }

    if (hitActor.HasTag("GravityArea"))
    {
        //当たったのが重力エリアならフラグをON
        isGravityArea = true;
    }

    if (hitActor.HasTag("NoScaffoldArea"))
    {
        //当たったのが足場にできないエリアならフラグをON
        isNoScaffoldArea = true;
    }
}

void PlayerController::OnTriggerExit(SeedCore::Actor other)
{
    SeedCore::Actor hitActor = other;

    if (hitActor.HasTag("GravityArea"))
    {
        //離れたのが重力エリアならフラグをOFF
        isGravityArea = false;
    }

    if (hitActor.HasTag("NoScaffoldArea"))
    {
        //当たったのが足場にできないエリアならフラグをOFF
        isNoScaffoldArea = false;
    }
}

void PlayerController::SubCostGauge(int costGauge)
{
    //盤面から弾が消えたときに呼ばれる
    //コストゲージが減少する
    this->costGauge -= costGauge;
    if (this->costGauge < 0)this->costGauge = 0;
}

void PlayerController::Reset()
{
    //チェックポイントから再開
    myCharacterController->Teleport(checkPointPosition);
    //死亡回数カウント
    deathCount++;
    //アナウンス
    if(announceController)announceController->StartAnnounce(AnnounceController::Type::DEATH);
}

void PlayerController::Goal()
{
    isGoal = true;
    SeedCore::Input::UnlockCursor();
    SeedCore::Input::RevealCursor();
    if (crossHair)
    {
        SeedCore::Active* crossHairActive = crossHair.GetComponent<SeedCore::Active>();
        crossHairActive->active_ = false;
    }
}

void PlayerController::UpdateUsually(float elapsedTime)
{
    //水平加速処理
    UpdateHorizontalAcceleration(elapsedTime);
    //旋回処理
    UpdateTurn(elapsedTime);
    //着地更新
    UpdateLand();
    //コヨーテタイム更新
    UpdateCoyoteTime(elapsedTime);
    //ジャンプ入力更新
    UpdateInputJump(elapsedTime);
    //発射更新処理
    UpdateInputShot(elapsedTime);
    //弾全削除処理
    UpdateAllBulletRemove(elapsedTime);
    //落下判定処理
    UpdateFallJudge(elapsedTime);
    //やり直し処理
    //UpdateInputReset(elapsedTime);
    //クリアタイム更新
    UpdateClearTimer(elapsedTime);

    UpdateInputPause();
}

void PlayerController::UpdateHorizontalAcceleration(float elapsedTime)
{
    //空中かどうかで加速力を変える
    bool isGround = myCharacterController->OnGround();
    if (isGround)
        myCharacterController->acceleration_ = acceleration;
    else
        myCharacterController->acceleration_ = airAcceleration;

    //移動入力情報を取得
    SeedCore::Vector2 inputDirection = SeedCore::Input::ActionAxis("Move");
    inputDirection.Normalize();
    //カメラの前方向、右方向ベクトルを取得
    SeedCore::Vector3 cameraFront;
    SeedCore::Vector3 cameraRight;
    if (isFirstPerson)
    {
        //1人称カメラ
        //cameraFront = firstPersonCameraBrain.WorldMatrix().Backward();//右手系;
        cameraFront = firstPersonCameraBrain.WorldMatrix().Forward();//左手系;
        cameraFront.y = 0.0f;//Y軸は必要ない
        cameraFront.Normalize();
        //cameraRight = firstPersonCameraBrain.WorldMatrix().Left();//右手系;
        cameraRight = firstPersonCameraBrain.WorldMatrix().Right();//左手系;
        cameraRight.y = 0.0f;
        cameraRight.Normalize();
    }
    else
    {
        //3人称カメラ
        //cameraFront = cameraBrain.WorldMatrix().Backward();//右手系;
        cameraFront = cameraBrain.WorldMatrix().Forward();//左手系;
        cameraFront.y = 0.0f;//Y軸は必要ない
        cameraFront.Normalize();
        //cameraRight = cameraBrain.WorldMatrix().Left();//右手系;
        cameraRight = cameraBrain.WorldMatrix().Right();//左手系;
        cameraRight.y = 0.0f;
        cameraRight.Normalize();
    }
   
    //入力情報から移動方向を算出
    SeedCore::Vector3 moveDirection;
    moveDirection.x = cameraRight.x * inputDirection.x + cameraFront.x * inputDirection.y;
    moveDirection.y = 0.0f;
    moveDirection.z = cameraRight.z * inputDirection.x + cameraFront.z * inputDirection.y;
    //移動方向をキャラクターコントローラーにセット
    myCharacterController->MoveDirection(moveDirection);
    //旋回方向をセット
    if (moveDirection.Length() > 0.001f)
    {
        moveDirection.Normalize();
        lookDirection = moveDirection;

        //走りモーション再生
        myAnimator->SetBool("IsRun", true);
    }
    else
    {
        //走りモーション停止
        myAnimator->SetBool("IsRun", false);
    }
}

void PlayerController::UpdateInputJump(float elapsedTime)
{
    if (isJumpKeyReleaseWait)
    {
        //上昇中

        jumpInputTimer += elapsedTime;
        if (jumpInputTimer <= maxJumpInputTime)
        {
            //この時間中にジャンプキーを離すと重力が大きくなる
            //これによってジャンプキーを押している時間が長いほどジャンプ力が高くなる
            if (!SeedCore::Input::ActionState("Jump", SeedCore::Input::IsPressed))
            {
                myCharacterController->gravityScale_ = defaultGravity * jumpGravityScaler;
                isJumpKeyReleaseWait = false;//離し待ち終了
            }
        }
        else
        {
            //時間経過で離し待ち終了
            isJumpKeyReleaseWait = false;
        }
    }

    //着地時に大きくした重力を元に戻す
    if (myCharacterController->OnGround())
        myCharacterController->gravityScale_ = defaultGravity;

    //ジャンプ先行入力処理
    if (jumpInputBuffer)
    {
        if (OnGroundOrCoyote())
        {
            //先行入力期間中に地面に着いたらその瞬間にジャンプ
            Jump();
            jumpInputBuffer = false;
            isJumpKeyReleaseWait = true;//ジャンプキー離し入力待ち
            jumpInputTimer = 0.0f;
            jumpInputEnable = false;//ジャンプ不可時間開始
            jumpInputEnableTimer = 0.0f;
            //同時にジャンプを呼ぶのを防ぐため終了
            return;
        }

        jumpInputBufferTimer += elapsedTime;
        if (jumpInputBufferTimer >= jumpInputBufferTime)
            jumpInputBuffer = false;//一定時間経つと先行入力取り消し
    }

    if (!jumpInputEnable)
    {
        //ジャンプ入力不可時間
        //ジャンプ直後にもコヨーテタイムが発動して2段ジャンプできるのを防ぐ
        jumpInputEnableTimer += elapsedTime;
        if (jumpInputEnableTimer >= jumpEnableTime)
            jumpInputEnable = true;
        else
            return;//ジャンプ不可時間は以下の処理を行わない
    }

    if (SeedCore::Input::ActionState("Jump", SeedCore::Input::OnPressed))
    {
        if (OnGroundOrCoyote())
        {
            //地面に着いてる、もしくはコヨーテタイムならジャンプ
            Jump();
            isJumpKeyReleaseWait = true;//ジャンプキー離し入力待ち
            jumpInputTimer = 0.0f;
            jumpInputEnable = false;//ジャンプ不可時間開始
            jumpInputEnableTimer = 0.0f;
        }
        else
        {
            //地面に着いていなければ先行入力として保存
            jumpInputBuffer = true;
            jumpInputBufferTimer = 0.0f;
        }
    }
}

void PlayerController::Jump()
{
    //ジャンプ
    myCharacterController->Jump();
    //ジャンプアニメーション再生
    myAnimator->SetTrigger("Jump");
    if(jumpAudio)jumpAudio->Play();
}

void PlayerController::UpdateCoyoteTime(float elapsedTime)
{
    if(isCoyote)
    {
        //コヨーテタイム
        coyoteTimer += elapsedTime;
        if (coyoteTimer >= coyoteTime)
        {
            //コヨーテタイム終了
            isCoyote = false;
        }
    }
    else
    {
        bool isGround = myCharacterController->OnGround();
        if (!isGround && beforeIsGround)
        {
            //足が地面から離れた瞬間にコヨーテタイムに入る
            isCoyote = true;
            coyoteTimer = 0.0f;
        }
    }

    //前回の接地判定を保存
    beforeIsGround = myCharacterController->OnGround();
}

void PlayerController::UpdateTurn(float elapsedTime)
{
    //旋回処理
     
    if (isFirstPerson)
    {
        //一人称カメラのとき

        //カーソルの横の動きからプレイヤーのyawをクォータニオンで回転させる
        SeedCore::Vector3 front = GetActor().WorldMatrix().Forward();
        cursorMove = SeedCore::Input::MouseMotion();
        SeedCore::Vector3 axis = SeedCore::Vector3::UnitY;
        float angle = cursorMove.x * firstPersonSensitivity;
        SeedCore::Quaternion quaternion = SeedCore::Quaternion::CreateFromAxisAngle(axis, angle);
        front = SeedCore::Vector3::Transform(front, quaternion);
        myCharacterController->ForwardDirection(front);

        if (shotReady)
        {
            //ショットチャージ時 
            //向いてる方向にレイキャストを飛ばして撃つ方向を決める

            SeedCore::RaycastHit hit;
            SeedCore::Uint32 layerMask;
            if(shotChargeRate < 0.33f)
            {
                //弾が小さい時は格子をマスク
                layerMask = ~(1 << GetActor().Layer()) & ~(1 << 4) & ~(1 << 5);
            }
            else
            {
                layerMask = ~(1 << GetActor().Layer()) & ~(1 << 4);
            }

            //銃口の高さを求める
            SeedCore::Vector3 gunOffset = SeedCore::Vector3(0.0f, bulletOffsetY, 0.0f);
            SeedCore::Vector3 gunPosition = SeedCore::Vector3::TransformPosition(gunOffset, GetActor().WorldMatrix());
            SeedCore::Vector3 front = firstPersonCameraBrain.WorldMatrix().Forward();

            float bulletHalfSize = SeedCore::Lerp(bulletMinSize, bulletMaxSize, shotChargeRate) / 2.0f;

            if(GetActor().GetService<SeedCore::Physics>()->Boxcast(gunPosition,SeedCore::Vector3(bulletHalfSize,bulletHalfSize,bulletHalfSize),SeedCore::Quaternion::Identity,front,bulletRemoveDistance,hit,layerMask))
            {
                //当たったところをターゲットにする
                bulletTargetPosition = gunPosition + front * hit.distance_;
                //bulletTargetPosition = hit.position_;
            }
            else
            {
                //ターゲット位置を最大飛距離まで飛んだ時の位置にする
                bulletTargetPosition = gunPosition + (front * bulletRemoveDistance);
            }

            //ターゲットに対してのベクトルをshotDirectionとする
            shotDirection = bulletTargetPosition - gunPosition;
            shotDirection.Normalize();
        }

        //真ん中にクロスヘア表示
        if (crossHair)
        {
            SeedCore::Position* crossHairPosition = crossHair.GetComponent<SeedCore::Position>();
            crossHairPosition->x_ = 960;
            crossHairPosition->y_ = 540;
        }
    }
    else if (shotReady)
    {
        //ショットチャージ時 照準方向(shotDirection)を向く

        SeedCore::Vector2 cursorScreenPosition = SeedCore::Input::MousePoint();//カーソルのスクリーン座標
        SeedCore::Ray ray = SeedCore::ScreenSpace::ScreenToWorld(cursorScreenPosition);//レイキャスト情報
        SeedCore::RaycastHit hit;
        SeedCore::Uint32 layerMask;
        if (shotChargeRate < 0.33f)
        {
            //弾が小さい時は格子をマスク
            layerMask = ~(1 << GetActor().Layer()) & ~(1 << 4) & ~(1 << 5);
        }
        else
        {
            layerMask = ~(1 << GetActor().Layer()) & ~(1 << 4);
        }

        //銃口の高さを求める
        SeedCore::Vector3 gunOffset = SeedCore::Vector3(0.0f,bulletOffsetY,0.0f);
        SeedCore::Vector3 gunPosition = SeedCore::Vector3::TransformPosition(gunOffset, GetActor().WorldMatrix());

        float bulletHalfSize = SeedCore::Lerp(bulletMinSize, bulletMaxSize, shotChargeRate) / 2.0f;

        if (GetActor().GetService<SeedCore::Physics>()->Boxcast(ray.origin_, SeedCore::Vector3(bulletHalfSize, bulletHalfSize, bulletHalfSize), SeedCore::Quaternion::Identity, ray.direction_, bulletRemoveDistance, hit, layerMask))
        {
            SeedCore::Actor hitActor = GetWorld().GetActor(hit.entityID_);//ヒットしたアクターの取得
            if (!hitActor.HasTag("CanStop") && hit.normal_.y > 0.99f)
            {
                //重力エリアかどうかで撃ち方を変える
                bool gravityShot = isGravityArea;
                //自分が重力エリアにいなくても、撃つ先が重力エリアであれば重力ショットフラグをtrueにする
                if (!gravityShot)
                {
                    SeedCore::Vector3 targetPosition = ray.origin_ + ray.direction_ * hit.distance_;
                    SeedCore::DynamicArray<SeedCore::EntityID> hitEntities = GetActor().GetService<SeedCore::Physics>()->Overlap(SeedCore::OverlapShapeKind::Sphere, SeedCore::Vector3(0.1f, 0.1f, 0.1f), targetPosition, SeedCore::Quaternion::Identity);
                    for (auto entity : hitEntities)
                    {
                        SeedCore::Actor hitActor = GetWorld().GetActor(entity);
                        if (hitActor.HasTag("GravityArea"))
                        {
                            gravityShot = true;
                            break;
                        }
                    }
                }

                if (gravityShot)
                {
                    //重力ショットなら床にも撃てる
                    bulletTargetPosition = ray.origin_ + ray.direction_ * hit.distance_;
                }
                else
                {
                    //止められないオブジェクトの上面だった場合
                    //レイと銃口の高さの平面が交わるところをターゲットにする
                    bulletTargetPosition = RayToPlaneHitPosition(ray.origin_, ray.direction_, SeedCore::Vector3{ 0.0f,1.0f,0.0f }, gunPosition.y);

                    //ターゲット位置を最大飛距離まで飛んだ時の位置にする
                    SeedCore::Vector3 direction = bulletTargetPosition - gunPosition;
                    direction.Normalize();
                    direction *= bulletRemoveDistance;
                    bulletTargetPosition += direction; 
                }
            }
            else
            {
                //止められるオブジェクトもしくは壁などに当たった場合当たった場所をターゲットにする
                bulletTargetPosition = ray.origin_ + ray.direction_ * hit.distance_;
            }
        }
        else
        {
            //なににも当たらなかった場合
            //レイと銃口の高さの平面が交わるところをターゲットにする
            bulletTargetPosition = RayToPlaneHitPosition(ray.origin_, ray.direction_, SeedCore::Vector3{ 0.0f,1.0f,0.0f }, gunPosition.y);

            //ターゲット位置を最大飛距離まで飛んだ時の位置にする
            SeedCore::Vector3 direction = bulletTargetPosition - gunPosition;
            direction.Normalize();
            direction *= bulletRemoveDistance;
            bulletTargetPosition += direction;
        }

        //ターゲットに対してのベクトルをshotDirectionとする
        shotDirection = bulletTargetPosition - gunPosition;
        shotDirection.Normalize();

        //撃つ方向の高さを無視して見る方向として渡す
        SeedCore::Vector3 sD = shotDirection;
        sD.y = 0.0f;
        sD.Normalize();
        TurnFromDirection(elapsedTime,sD);
    }
    else
    {
        //通常時 移動方向(lookDirection)を向く
        TurnFromDirection(elapsedTime,lookDirection);
    }
}

void PlayerController::TurnFromDirection(float elapsedTime,const SeedCore::Vector3& direction)
{
    //軸とアングルを算出
    SeedCore::Vector3 front = GetActor().WorldMatrix().Forward();//右手系
    front.Normalize();
    float dot = front.Dot(direction);
    if (dot > 0.995f)return;//角度がほぼ0だったら終了
    const float minTurnSpeed = 0.2f;//角度が近づくにつれて旋回スピードを小さくするだけだと最後の方が遅すぎるため最低旋回速度を設ける
    float angle = ((1.0f - dot) + minTurnSpeed) * turnSpeed * elapsedTime;//内積から1フレームで旋回させる角度を計算
    SeedCore::Vector3 cross;
    cross = front.Cross(direction);
    cross.Normalize();

    //軸とアングルから回転分のクォータニオンを作成
    SeedCore::Quaternion quaternion = SeedCore::Quaternion::CreateFromAxisAngle(cross, angle);
    quaternion.Normalize();

    //ベクトルと合成してセット
    front = SeedCore::Vector3::Transform(front, quaternion);
    myCharacterController->ForwardDirection(front);
}

void PlayerController::UpdateInputShot(float elapsedTime)
{
    if (elapsedTime <= 0.0f)return;

    if (SeedCore::Input::MouseState(SeedCore::Input::MouseButton::Left, SeedCore::Input::OnPressed))
    {
        //発射キー押された瞬間にタイマーリセット
        shotReady = true;
        shotInputTimer = 0.0f;
        //チャージ音再生
        if(chargeAudio)chargeAudio->Play();

        if (chargeEffectActor)
        {
            //エフェクト再生
            SeedCore::Effect* chargeEffect = chargeEffectActor.GetComponent<SeedCore::Effect>();
            chargeEffect->Play();
        }
    }

    if (SeedCore::Input::MouseState(SeedCore::Input::MouseButton::Left, SeedCore::Input::IsPressed) && shotReady)
    {
        //発射キー押されている間タイマー経過
        shotInputTimer += elapsedTime;

        //チャージ時間からチャージ率を計算
        float chargeTime = std::min(shotInputTimer, maxShotChargeTime);
        shotChargeRate = chargeTime / maxShotChargeTime;

        //チャージ率からコストを計算
        costGaugeAdd = static_cast<int>(SeedCore::Lerp(static_cast<float>(minAddCostGauge), static_cast<float>(maxAddCostGauge), shotChargeRate));
        
        //追加コストゲージを最大値超えないようにする
        if (costGauge + costGaugeAdd > maxCostGauge)
        {
            costGaugeAdd = maxCostGauge - costGauge;
            shotChargeRate = static_cast<float>(costGaugeAdd) / static_cast<float>(maxAddCostGauge);
            if (costGaugeAdd < minAddCostGauge)shotChargeRate = 0.0f;
            else shotChargeRate = static_cast<float>(costGaugeAdd) / static_cast<float>(maxAddCostGauge);
        }

        SeedCore::Vector3 bulletOffset;
        bulletOffset.x = 0.0f;
        bulletOffset.y = bulletOffsetY;
        bulletOffset.z = SeedCore::Lerp(minBulletOffsetZ, maxBulletOffsetZ, shotChargeRate);//埋まり防止のため弾のサイズがでかいほどオフセットを空ける
        //プレイヤー姿勢、弾のローカルオフセットから弾のワールド位置を計算
        bulletPosition = SeedCore::Vector3::TransformPosition(bulletOffset, GetActor().WorldMatrix());

        hasGun = true;
        gunFinishTimer = 0.0f;
    }
    else
    {
        //銃を消すの待機
        gunFinishTimer += elapsedTime;
        if (gunFinishTimer >= gunFinishTime)
        {
            hasGun = false;
        }
    }

    if (SeedCore::Input::MouseState(SeedCore::Input::MouseButton::Left, SeedCore::Input::OnReleased) && shotReady)
    {
        //発射キーが離された瞬間に発射
        Shot();

        //チャージ音停止
        if(chargeAudio)chargeAudio->Stop();

        //ショットチャージ中のパラメータをリセット
        shotChargeRate = 0.0f;
        costGaugeAdd = 0;

        shotReady = false;

        if (chargeEffectActor)
        {
            //エフェクト停止
            SeedCore::Effect* chargeEffect = chargeEffectActor.GetComponent<SeedCore::Effect>();
            chargeEffect->Stop(SeedCore::EffectStopFlag::Immediate);
        }
    }

    //アニメーションフラグ切り替え
    myAnimator->SetBool("IsCharge", shotReady);

    /*
    //弾のナビがなければ以下の処理を行わない
    if (!bulletStartController)return;

    if (bulletStartController->IsTouch())
    {
        //弾のナビの始点が何かに当たれば発射キャンセル
        //何かにめり込んだ状態で発射されるのを防ぐため

        //ショットチャージ中のパラメータをリセット
        shotChargeRate = 0.0f;
        costGaugeAdd = 0;

        shotReady = false;
    }
    */
}

void PlayerController::Shot()
{
    //向く方向を撃つ方向にする
    //撃った後に元の向いていた方向に戻ってしまうのを防ぐため
    lookDirection = shotDirection;

    //コストが100超える場合撃たない
    if (costGauge + costGaugeAdd > maxCostGauge || shotChargeRate <= 0.0f)return;
    //コスト増加
    costGauge += costGaugeAdd;
    totalUseCost += costGaugeAdd;

    //コスト上限到達でアナウンス
    if(costGauge == maxCostGauge) 
        if(announceController)announceController->StartAnnounce(AnnounceController::Type::COST_OVER);

    SeedCore::Actor bullet = SeedCore::Prefab::Spawn(SeedCore::String("Bullet.prefab"));//弾生成
    BulletController* bulletController = bullet.GetComponent<BulletController>();

    bulletController->SetParam(bulletPosition,shotDirection, shotChargeRate,costGaugeAdd);//位置、見てる方向、チャージ率、増加コストを渡す

    if (shotChargeRate < 0.5f)
    {
        //小さい弾発射アニメーション
        myAnimator->SetTrigger("ShotSmall");
        FinishGun(0.4f);
    }
    else
    {
        //大きい弾発射アニメーション
        myAnimator->SetTrigger("ShotLarge");
        FinishGun(0.4f);
    }

    //音再生
    if (shotAudio)shotAudio->Play();

    //エフェクト再生
    if (shotEffectActor)
    {
        SeedCore::Effect* shotEffect = shotEffectActor.GetComponent<SeedCore::Effect>();
        shotEffect->Play();
    }
}

void PlayerController::UpdateFallJudge(float elapsedTime)
{
    if (position->y_ < deadPosY)
    {
        //落下のためチェックポイントから再開
        Reset();
    }
}

void PlayerController::UpdateAllBulletRemove(float elapsedTime)
{
    if (!SeedCore::Input::KeyState(SeedCore::Input::Key::R, SeedCore::Input::OnPressed))return;//Rキー押された瞬間じゃなければ終了

    //アナウンス
    if(announceController)announceController->StartAnnounce(AnnounceController::Type::COST_RESET);

    //アクターを走査
    for (SeedCore::Actor actor : GetWorld().Actors())
    {
        //全ての弾を削除
        if (actor.HasTag("Bullet"))
        {
            BulletController* bulletController = actor.GetComponent<BulletController>();
            bulletController->Remove();
        }

        //全てのギミックを動かす
        if (actor.LayerName() == "Gimmick")
        {
            StopController* stopController = actor.GetComponent<StopController>();
            stopController->Move();
        }
    }
}

void PlayerController::UpdateInputReset(float elapsedTime)
{
    if (SeedCore::Input::KeyState(SeedCore::Input::Key::R, SeedCore::Input::IsPressed))
    {
        //Rキーが押されている間タイマー更新
        resetInputTimer += elapsedTime;
        //一定時間でやり直し
        if (resetInputTimer >= resetInputTime)
        {
            //現在のシーンに遷移
            std::string currentScene = std::string(SeedCore::Scene::CurrentName()) + ".scene";
            SeedCore::Scene::Change(currentScene);
        }
    }
   
    if (SeedCore::Input::KeyState(SeedCore::Input::Key::R, SeedCore::Input::OnReleased))
    {
        //タイマーリセット
        resetInputTimer = 0.0f;
    }
}

void PlayerController::UpdateLand()
{
    bool isGround = myCharacterController->OnGround();
    if (isGround && !beforeIsGround)
    {
        //着地タイミングで音鳴らす
        if(landAudio)landAudio->Play();
    }
}

void PlayerController::FinishGun(float gunFinishTime)
{
    isGunFinishWait = true;
    gunFinishTimer = 0.0f;
    this->gunFinishTime = gunFinishTime;
}

void PlayerController::UpdateClearTimer(float elapsedTime)
{
    clearTimer += elapsedTime;
}

void PlayerController::UpdateInputPause()
{
    SeedCore::AudioSource* bgmAudio = bgmActor.GetComponent<SeedCore::AudioSource>();

    Button* continueButton = continueButtonActor.GetComponent<Button>();
    Button* retryButton = retryButtonActor.GetComponent<Button>();
    Button* backTitleButton = backTitleButtonActor.GetComponent<Button>();
    SeedCore::Position* selectPosition = pauseSelectActor.GetComponent<SeedCore::Position>();
    SeedCore::AudioSource* clickAudio = clickAudioActor.GetComponent<SeedCore::AudioSource>();
    SeedCore::AudioSource* hoverAudio = hoverAudioActor.GetComponent<SeedCore::AudioSource>();
    SeedCore::AudioSource* openAudio = openAudioActor.GetComponent<SeedCore::AudioSource>();
    SeedCore::AudioSource* closeAudio = closeAudioActor.GetComponent<SeedCore::AudioSource>();

    SeedCore::Image* pauseImage = pauseUIActor.GetComponent<SeedCore::Image>();
    SeedCore::Image* selectImage = pauseSelectActor.GetComponent<SeedCore::Image>();
    SeedCore::Image* continueButtonImage = continueButtonActor.GetComponent<SeedCore::Image>();
    SeedCore::Image* retryButtonImage = retryButtonActor.GetComponent<SeedCore::Image>();
    SeedCore::Image* backTitleImage = backTitleButtonActor.GetComponent<SeedCore::Image>();
    SeedCore::Image* pauseBackImage = pauseBackActor.GetComponent<SeedCore::Image>();

    if (isPause)
    {
        if (isPauseFadeIn)
        {
            pauseFadeInRate += GetWorld().GetService<SeedCore::GameTimer>()->Frame().unscaled_ / 0.1f;
            if (pauseFadeInRate >= 1.0f)
            {
                pauseFadeInRate = 1.0f;
                isPauseFadeIn = false;
            }
            pauseImage->color_.a = pauseFadeInRate;
            selectImage->color_.a = pauseFadeInRate;
            continueButtonImage->color_.a = pauseFadeInRate;
            retryButtonImage->color_.a = pauseFadeInRate;
            backTitleImage->color_.a = pauseFadeInRate;
            pauseBackImage->color_.a = pauseFadeInRate * 0.3f;
        }
        else
        {
            if (continueButton->IsBecomeOnCursor())
            {
                hoverAudio->Play();
                SeedCore::Vector3 targetPosition = continueButtonActor.WorldMatrix().Translation();
                targetPosition.x -= 960.0f;
                targetPosition.y -= 540.0f;
                SeedCore::Transform::Vector(*selectPosition, targetPosition);
            }

            if (retryButton->IsBecomeOnCursor())
            {
                hoverAudio->Play();
                SeedCore::Vector3 targetPosition = retryButtonActor.WorldMatrix().Translation();
                targetPosition.x -= 960.0f;
                targetPosition.y -= 540.0f;
                SeedCore::Transform::Vector(*selectPosition, targetPosition);
            }

            if (backTitleButton->IsBecomeOnCursor())
            {
                hoverAudio->Play();
                SeedCore::Vector3 targetPosition = backTitleButtonActor.WorldMatrix().Translation();
                targetPosition.x -= 960.0f;
                targetPosition.y -= 540.0f;
                SeedCore::Transform::Vector(*selectPosition, targetPosition);
            }

            if (continueButton->IsClick() || SeedCore::Input::KeyState(SeedCore::Input::Key::Escape, SeedCore::Input::OnPressed))
            {
                isPause = false;
                GetWorld().GetService<SeedCore::GameTimer>()->TimeScale(1.0f);
                bgmAudio->volume_ = 1.0f;
                pauseUIActor.Active(false);
                crossHair.Active(true);
                SeedCore::Input::HideCursor();
                if (isFirstPerson)SeedCore::Input::LockCursor();
                clickAudio->Play();
                return;
            }

            if (retryButton->IsClick())
            {
                isPause = false;
                openAudio->Play();
                std::string currentScene = std::string(SeedCore::Scene::CurrentName()) + ".scene";
                SeedCore::Scene::Change(currentScene, "Loading.scene", 0.6f, 0.6f);
                return;
            }

            if (backTitleButton->IsClick())
            {
                isPause = false;
                closeAudio->Play();
                SeedCore::Scene::Change("Title.scene", "Loading.scene", 0.6f, 0.6f);
                return;
            }

            pauseSelectFadeRadian += SeedCore::Pi<SeedCore::Float>().Two * GetWorld().GetService<SeedCore::GameTimer>()->Frame().unscaled_ / pauseSelectFadeTime;
            float rate = sinf(pauseSelectFadeRadian) * 0.5f + 0.5f;
            selectImage->color_.a = SeedCore::Lerp(0.3f, 1.0f, rate);
        }   
    }
    else
    {
        if (GetWorld().GetService<SeedCore::GameTimer>()->TimeScale() <= 0.0f)
            return;

        if (SeedCore::Input::KeyState(SeedCore::Input::Key::Escape, SeedCore::Input::OnPressed))
        {
            isPause = true;
            isPauseFadeIn = true;
            GetWorld().GetService<SeedCore::GameTimer>()->TimeScale(0.0f);
            bgmAudio->volume_ = 0.3f;
            pauseUIActor.Active(true);
            crossHair.Active(false);
            SeedCore::Input::RevealCursor();
            SeedCore::Input::UnlockCursor();
            pauseImage->color_.a = 0.0f;
            selectImage->color_.a = 0.0f;
            continueButtonImage->color_.a = 0.0f;
            retryButtonImage->color_.a = 0.0f;
            backTitleImage->color_.a = 0.0f;
            pauseBackImage->color_.a = 0.0f;
            pauseFadeInRate = 0.0f;
        }
    }
}

bool PlayerController::OnGroundOrCoyote()
{
    return myCharacterController->OnGround() || isCoyote;
}

const SeedCore::Vector3 PlayerController::RayToPlaneHitPosition(const SeedCore::Vector3& rayOrigin, const SeedCore::Vector3& rayDirection, const SeedCore::Vector3& planeNormal, float planeDistance)
{
    //レイと平面の交点を求める関数
    float dot1 = rayDirection.Dot(planeNormal);
    float dot2 = rayOrigin.Dot(planeNormal);
    float sub = planeDistance - dot2;
    float t = sub / dot1;
    SeedCore::Vector3 hitPosition = SeedCore::Vector3(rayOrigin.x + rayDirection.x * t,
                          rayOrigin.y + rayDirection.y * t,
                          rayOrigin.z + rayDirection.z * t);
    return hitPosition;
}
