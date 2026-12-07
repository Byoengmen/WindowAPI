#include "pch.h"
#include "CVirtual_Pad.h"
#include "CBmpManager.h"
#include "CKeyManager.h"

CVirtual_Pad::CVirtual_Pad()
{ 
    ZeroMemory(&m_tVritual_Pad, sizeof(RECT));
    ZeroMemory(&m_iFrameKey, sizeof(m_iFrameKey));
}

CVirtual_Pad::~CVirtual_Pad()			{ Release(); }

void CVirtual_Pad::Initialize()
{
    
	CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/DirKey.bmp", L"DirKey");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/PadKey.bmp", L"PadKey");

}

void CVirtual_Pad::Update()
{}

void CVirtual_Pad::LateUpdate()
{
    InputKey();
}

void CVirtual_Pad::Render(HDC hDC)
{
    HDC hDirPed = CBmpManager::GetInstance()->FindImage(L"DirKey");
    HDC hPadKey = CBmpManager::GetInstance()->FindImage(L"PadKey");
    BLENDFUNCTION bf;

    bf.BlendOp = AC_SRC_OVER;
    bf.BlendFlags = 0;
    bf.SourceConstantAlpha = 128;
    bf.AlphaFormat = AC_SRC_ALPHA;
    AlphaBlend(
        hDC,
        m_tButton_Pos[DIR_PAD].fPosX,
        m_tButton_Pos[DIR_PAD].fPosY,
        m_tButton_Pos[DIR_PAD].fScaleX,
        m_tButton_Pos[DIR_PAD].fScaleY,
        hDirPed,
        m_iFrameKey[DIR_PAD] * 250,
        0,
        250,
        250,
        bf
    );
    for (int i = (int)SKILL_KEY; i < (int)PAD_END; ++i)
    {
        AlphaBlend(
            hDC,
            m_tButton_Pos[i].fPosX,
            m_tButton_Pos[i].fPosY,
            m_tButton_Pos[i].fScaleX,
            m_tButton_Pos[i].fScaleY,
            hPadKey,
            m_iFrameKey[i] * 164,
            (i - 1) * 164,
            164,
            164,
            bf
        );
    }
}

void CVirtual_Pad::Release()
{}

void CVirtual_Pad::InputKey()
{
    if (CKeyManager::GetInstance()->KeyPressing(VK_UP))
    {
        m_iFrameKey[DIR_PAD] = 1;
    }
    else if (CKeyManager::GetInstance()->KeyPressing(VK_DOWN))
    {
        m_iFrameKey[DIR_PAD] = 2;
    }
    else if (CKeyManager::GetInstance()->KeyPressing(VK_LEFT))
    {
        m_iFrameKey[DIR_PAD] = 3;
    }
    else if (CKeyManager::GetInstance()->KeyPressing(VK_RIGHT))
    {
        m_iFrameKey[DIR_PAD] = 4;
    }
    else
    {
        m_iFrameKey[DIR_PAD] = 0;
    }

    if (CKeyManager::GetInstance()->KeyPressing('Q'))
    {
        m_iFrameKey[SKILL_KEY] = 1;
    }
    else
    {
        m_iFrameKey[SKILL_KEY] = 0;
    }
    if (CKeyManager::GetInstance()->KeyPressing('A'))
    {
        m_iFrameKey[ATTACK_KEY] = 1;
    }
    else
    {
        m_iFrameKey[ATTACK_KEY] = 0;
    }
    if (CKeyManager::GetInstance()->KeyPressing(VK_SHIFT))
    {
        m_iFrameKey[RUN_KEY] = 1;
    }
    else
    {
        m_iFrameKey[RUN_KEY] = 0;
    }
   
}
// 앙 기모띠