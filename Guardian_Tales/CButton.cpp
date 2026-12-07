#include "pch.h"
#include "CButton.h"
#include "CBmpManager.h"
#include "CCollisionManager.h"
#include "CObjectManager.h"
#include "CScrollManager.h"
#include "CSceneManager.h"
#include "CInGame.h"

CButton::CButton() :m_bIsPress(false)
{}

CButton::~CButton()     { Release(); }

void CButton::Update_HitBox()
{
    m_tHitBox.left	    = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 2.f));
	m_tHitBox.top		= (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 2.f));
	m_tHitBox.right	    = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 2.f));
	m_tHitBox.bottom	= (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2.f));
}

void CButton::Initialize()
{
    m_eRenderID = RENDER_BACKGROUND;

    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Interaction/Buttons.bmp", L"Button");

    m_tInfo.fScaleX = 64.f;
    m_tInfo.fScaleY = 64.f;
}

int CButton::Update()
{
    m_bIsPress = false;

    __super::Update_Rect();
    Update_HitBox();

    return 0;
}

void CButton::LateUpdate()
{
    
}

void CButton::Render(HDC hDC)
{
    HDC hButton = CBmpManager::GetInstance()->FindImage(L"Button");

    int iScrollX = CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = CScrollManager::GetInstance()->GetScrollY();

    if (m_bIsPress)
    {
        GdiTransparentBlt(
            hDC,
            (int)(m_tRect.left + iScrollX),
            (int)(m_tRect.top + iScrollY),
            (int)m_tInfo.fScaleX,
            (int)m_tInfo.fScaleY,
            hButton,
            64, 0,
            (INT)m_tInfo.fScaleX,
            (INT)m_tInfo.fScaleY,
            RGB(255, 0, 255)
        );
    }
    else
    {
        GdiTransparentBlt(
            hDC,
            (int)(m_tRect.left + iScrollX),
            (int)(m_tRect.top + iScrollY),
            (int)m_tInfo.fScaleX,
            (int)m_tInfo.fScaleY,
            hButton,
            0, 0,
            (INT)m_tInfo.fScaleX,
            (INT)m_tInfo.fScaleY,
            RGB(255, 0, 255)
        );
    }

    if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
    {
        Show_HitBox(hDC, iScrollX, iScrollY);

    }
}

void CButton::Release()
{}

void CButton::Interact(Direction eDir)
{}
