#pragma once
#include"SceneBase.h"
#include"SpriteRender.h"

#include<vector>
#include<random>

class GameManager;

//  ゲーム画面
class SceneIngame :public SceneBass
{
    //  定数
//#define PLAYERSPEEDLR 5.0f  //  プレイヤーの左右移動速度
    const float PLAYER_SPEED_LR = 300.0f;

#define PLAYER_IMAGE_W 75   //  プレイヤー画像の幅
#define PLAYER_IMAGE_H 75   //  プレイヤー画像の高さ

#define CAN_IMAGE_W 50      //   缶画像の幅
#define CAN_IMAGE_H 50      //  缶画像の高さ

    const float BG_IMAGE_H = 20000.0f;  //  背景画像の描画サイズ

    //  画像描画クラス呼び出し
    std::unique_ptr<SpriteRender>m_render;
  
    bool gameStart = false;     //  ゲーム開始フラグ

    //  座標
    float playerPos_x = 0;      //  プレイヤー
    float playerPos_y = 0;

    //  プレイヤーの状態
    enum
    {
        PLAYER_STATE_IDLE,
        PLAYER_STATE_JUMP,
        PLAYER_STATE_FALL,
        PLAYER_STATE_KICK,
    };
    int playerState = PLAYER_STATE_IDLE;

    float kickAnimaFlame = .0f;     //  蹴るアニメーションのフレーム数
    
    float canPos_x = 0;         //  缶
    float canPos_y = 0;

    //  サイズ
    float playerWidth = 0;      //  プレイヤー
    float playerHeight = 0;

    float canWidth = 0;         //  缶
    float canHeight = 0;

    //  ジャンプ関連
    float jumpHeight = 0.0f;            //  ジャンプ中の高さ
    float jumpSpd = 0.0f;               //  ジャンプ速度
    bool isJumping = false;             //  ジャンプ中かどうか

    const float JUMP_POWER = 900.0f;     //  ジャンプ開始時の上向きの力

    //  累積高度
    float totalHeight = 0.0f;

    //  エリアごとの目標高度
    const float EARTH_TO_SPACE_HEIGHT = 10000.0f;    //  地球から宇宙までの高度
    const float SPACE_TO_GALAXY_HEIGHT = 20000.0f;   //  宇宙から銀河までの高度

    //  重力
    const float EARTH_GRAVITY = 1800.0f;    //  地球の重力
    const float SPACE_GRAVITY = 360.0f;    //  宇宙の重力
    const float GALAXY_GRAVITY = 36.0f;   //  銀河の重力
    float GetGravity(float height);   //  高度に応じた重力を取得
    

    float cameraOffsetY = 0.0f;         //  カメラ移動量
    float topOverflow = 0.0f;           //  背景が止まった後のプレイヤーの画面上での上昇量

    //  缶の物理情報
    float canVelocityY = 0.0f;          //  上下速度
    float canVelocityX = 0.0f;
    bool canLaunched = false;           //  缶が蹴られたかどうか
    
    //  缶の蹴る力
    const float EARTH_KICH_POWER_UD = 900.0f;
    const float SPACE_KICK_POWER_UD = 360.0f;
    const float GALAXY_KICK_POWER_UD = 120.0f;

    
    const float EARTH_KICH_POWER_LR = 300.0f;
    const float SPACE_KICK_POWER_LR = 180.0f;
    const float GALAXY_KICK_POWER_LR = 120.0f;

    const float CAN_GRAVITY = 1800.0f;     //  缶にかかる重力

    //  ギミックの種類
    enum GimmicKType
    {
        GIMMICK_DEBRI1,
        GIMMICK_DEBRI2,
        GIMMICK_METEO
    };

    //  ギミック情報
    struct Gimmick
    {
        GimmicKType Type;   //  ギミックタイプ

        float pos_x;        //  X座標
        float altitude;     //  地面からの高度
        float velocityY;    //  落下速度（隕石に使用）

        float widht;        //  幅
        float height;       //  高さ
    };
    //  ギミック管理
    std::vector<Gimmick> gimmicks;

    //  宇宙ギミックの管理
    bool spaceGimmickInitalized = false;

    //  隕石の出現間隔
    float meteoSpawnTimer = 0.0f;
    const float METEO_SPAUN_INTERVAL = 30.0f;

    //  ランダム生成
    std::mt19937 randomEngine{ std::random_device{}() };


public:
    void OnEnter(GameManager* manager);
    void OnUpdate(GameManager* manager, float deltaTime);
    void OnExit(GameManager* manager);
    const std::string GetName()const;

    void Jump(float deltaTime);     //  プレイヤーのジャンプ処理

    enum
    {
        RIGHT,
        LEFT,
    };
    int CheckPlayerCanCollision(); //  プレイヤーと缶の当たり判定

    float GetCanKickPowerUD(float height);   //  高度に応じた缶の蹴る力を取得
    float GtetCanKickPowerLR(float height);

    //  ギミック関連関数
    void InitalizeSpaceGimmicks();          //  ギミックの初期配置
    void SpawnMeteo();                      //  隕石の出現
    void UpdateGimmicks(float deltaTime);   //  ギミックの更新
    void DrawGimmicks();                    //  ギミックの描画処理

    //  任意のオブジェクトとギミックの当たり判定
    bool HitObjectToGimmick(float leftA, float TopA, float rightA, float bottomA,
        float leftB, float TopB, float rightB, float bottomB);
    
    //  缶とギミックの当たり判定と当たり判定後の処理
    void ResolveCanGimmickCollision();

    //  表示用光年の計算
    float GetDisplayLighYears()const;
    bool GameOver();
    bool GameClear();
};