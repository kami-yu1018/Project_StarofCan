#pragma once
#include"SceneBase.h"
#include"SpriteRender.h"

class GameManager;

//  結果画面
class SceneResult :public SceneBass
{
    std::unique_ptr<SpriteRender>m_render;  //  画像描画クラスの呼び出し

    enum
    {
        MODE_RETRY,
        MODE_BACKTITLE
    };
    int choseMode = MODE_RETRY; //  選択中のモード

    float m_resultHeight = 0.0f;    //  到達した最高高度
    bool m_isLigthYear = false;     //  銀河系を突破したか
    bool gameResult = false;        //  ゲームオーバーかクリアか

public:
    explicit SceneResult(float height = 0.0f, bool result = false) :m_resultHeight(height), gameResult(result) {};

    void OnEnter(GameManager* manager);
    void OnUpdate(GameManager* manager, float deltaTime);
    void OnExit(GameManager* manager);
    const std::string GetName()const;

    explicit SceneResult(float height = 0.0f, bool isLightYear = false, bool result = false)
        :m_resultHeight(height), m_isLigthYear(isLightYear), gameResult(result)
    { }

};