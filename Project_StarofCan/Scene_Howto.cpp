#include"Scene_Howto.h"
#include"GameManager.h"
#include"Scene_Title.h"

#include"key.h"

//  初期化処理
void SceneHowto::OnEnter(GameManager* manager)
{
    //  画像読み込み
    m_render = std::make_unique<SpriteRender>();

    if (!m_render->Initialize())
        return;

    m_render->LoadTexture("HowTo", L"../data/image/HowtoPlay.png");
}

//  更新処理
void SceneHowto::OnUpdate(GameManager* manager, float deltaTime)
{
    //  バックスペースでタイトルに戻る
    if (PushHitKey(VK_BACK))
    {
        manager->ChangeState(std::make_unique<SceneTitle>());
    }

    //  ウィンドウサイズ取得
    float screenW = static_cast<float>(D3D.m_screenWidth);
    float screenH = static_cast<float>(D3D.m_screenHeight);

    float imageW = screenW / 3.0f;
    float imageH = screenH;
    float imageX = (screenW - imageW) * 0.5f;
    float imageY = 0.0f;

    //  画像の描画
    m_render->Begin();

    m_render->Draw("HowTo", imageX, imageY, imageW, imageH);

    m_render->End();
}

//  終了処理
void SceneHowto::OnExit(GameManager* manager)
{

}

const std::string SceneHowto::GetName()const
{
    return"Howto";
}
