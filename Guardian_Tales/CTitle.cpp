#include "pch.h"
#include "CTitle.h"
#include "CSceneManager.h"
#include "CBmpManager.h"
#include "CKeyManager.h"
#include "CUIManager.h"
#include "CAbstractFactory.h"
#include "CMenu_Button.h"
#include "CScrollManager.h"
#include "CSoundManager.h"

CTitle::CTitle()
{
    ZeroMemory(&m_UI, sizeof(m_UI));
}

CTitle::~CTitle()			{ Release(); }

void CTitle::Initialize()
{//  곽경규를 저주한다.
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/Title.bmp", L"Title");
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/TitleName.bmp", L"Title_Name");
	
    CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/MenuButton/GAME_START.bmp",   L"Game_Start");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/MenuButton/EDITOR.bmp",       L"Editor");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/MenuButton/EXIT.bmp",         L"Exit");

    CSoundManager::GetInstance()->StopSound(SOUND_BGM);
    CSoundManager::GetInstance()->PlayBGM(L"Title.mp3", 0.1f);


        m_UI[0] = CAbstractFactory<CMenu_Button>::Create_UI(UI_END, 675.f, 400.f);
        static_cast<CMenu_Button*>(m_UI[0])->SetFrameKey(L"Game_Start");

        m_UI[1] = CAbstractFactory<CMenu_Button>::Create_UI(UI_END, 675.f, 450.f);
        static_cast<CMenu_Button*>(m_UI[1])->SetFrameKey(L"Editor");

        m_UI[2] = CAbstractFactory<CMenu_Button>::Create_UI(UI_END, 675.f, 500.f);
        static_cast<CMenu_Button*>(m_UI[2])->SetFrameKey(L"Exit");
}

void CTitle::Update()
{
    for (int i = 0; i < 3; ++i)
    {
        if (m_UI[i])
        {
            m_UI[i]->Update();
        }
    }

}

void CTitle::LateUpdate()
{

    for (int i = 0; i < 3; ++i)
    {
        if (m_UI[i])
        {
            m_UI[i]->LateUpdate();
        }
    }
}

void CTitle::Render(HDC hDC)
{
	HDC	hTitleDC        = CBmpManager::GetInstance()->FindImage(L"Title");
    HDC hTitleNameDC    = CBmpManager::GetInstance()->FindImage(L"Title_Name");



	BitBlt(hDC, 0, 0, SCREEN_MAX_X, SCREEN_MAX_Y, hTitleDC, 0, 0, SRCCOPY);

    GdiTransparentBlt(
        hDC,
        (int)WINCX / 3,
        (int)WINCY / 10,
        (int)500,
        (int)268,
        hTitleNameDC,
        0, 0,
        500,
        268,
        RGB(255, 0, 255)
    );

    for (int i = 0; i < 3; ++i)
    {
        if (m_UI[i])
        {
            m_UI[i]->Render(hDC);
        }
    }
}

void CTitle::Release()
{
    for (int i = 0; i < 3; ++i)
    {
        Safe_Delete<CUI*>(m_UI[i]);
    }
}
