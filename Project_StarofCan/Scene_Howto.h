#pragma once
#include"SceneBase.h"
#include"SpriteRender.h"

class GameManager;

//  —V‚Ñ•û‰æ–Ê
class SceneHowto :public SceneBass
{
private:
    //  ‰æ‘œƒNƒ‰ƒX‚ÌŒÄ‚Ño‚µ
    std::unique_ptr<SpriteRender> m_render;

public:
    void OnEnter(GameManager* manager);
    void OnUpdate(GameManager* manager, float deltaTime);
    void OnExit(GameManager* manager);
    const std::string GetName()const;
};