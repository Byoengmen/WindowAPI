#include "pch.h"
#include "CGate.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CSceneManager.h"
#include "CInGame.h"
#include "CKeyManager.h"
#include "CObjectManager.h"
#include "CButton.h"
#include "CAbstractFactory.h"
#include "CSoundManager.h"
#include "CEffect.h"

CGate::CGate() : m_eState(Gate_State::CLOSE)
{
}

CGate::~CGate()     { Release(); }

void CGate::Update_HitBox()
{

    if (m_eState == Gate_State::OPEN)
    {
        m_tHitBox = {0,0,0,0};
        return;
    }
    m_tHitBox.left	    = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 2.f));
	m_tHitBox.top		= (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 2.f));
	m_tHitBox.right	    = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 2.f));
	m_tHitBox.bottom	= (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2.f));

    
}

void CGate::Initialize()
{
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Interaction/Gate.bmp", L"Gate");

    m_tInfo.fScaleX = 128.f;
    m_tInfo.fScaleY = 192.f;

    m_eRenderID = RENDER_OBJECT;

    m_tFrameInfo.iStart = 0;
    m_tFrameInfo.iEnd = 11;
    m_tFrameInfo.iMotion_Number = 0;
    m_tFrameInfo.dwMotion_Speed = 100;
    m_tFrameInfo.dwTime = GetTickCount64();
}

int CGate::Update()
{
    __super::Update_Rect();
    Update_HitBox();

    if (m_eState == Gate_State::OPENING )
    {
        Open();
    }
    else if (m_eState == Gate_State::CLOSING)
    {   
        Close();
    }


    return 0;
}

void CGate::LateUpdate()
{
}

void CGate::Render(HDC hDC)
{
    HDC hGate = CBmpManager::GetInstance()->FindImage(L"Gate");

    int iScrollX = CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = CScrollManager::GetInstance()->GetScrollY();

    GdiTransparentBlt(
        hDC,
        (int)(m_tRect.left + iScrollX),
        (int)(m_tRect.top + iScrollY),
        (int)m_tInfo.fScaleX,
        (int)m_tInfo.fScaleY,
        hGate,
        (int)m_tInfo.fScaleX * m_tFrameInfo.iStart,
        (int)m_tInfo.fScaleY * m_tFrameInfo.iMotion_Number,
        (int)m_tInfo.fScaleX,
        (int)m_tInfo.fScaleY,
        RGB(255, 0, 255)
    );

    if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
    {
        Show_HitBox(hDC, iScrollX, iScrollY);
    }

}

void CGate::Release()
{}

void CGate::Interact(Direction eDir)
{}

void CGate::Open()
{

    if (m_eState == Gate_State::OPEN)
    {
        return;
    }

    if (m_eState != Gate_State::OPENING)
    {
        CSoundManager::GetInstance()->StopSound(SOUND_INTERACT_EFFECT);
        CSoundManager::GetInstance()->PlaySound(L"Gate_Down.wav", SOUND_INTERACT_EFFECT, 0.1f);
        for (int i = -3; i < 4; ++i)
        {
            CEffect* pFX = CAbstractFactory<CEffect>::Create_FX(FX_DUST, m_tInfo.fPosX + i * 20, m_tInfo.fPosY + m_tInfo.fScaleY / 2 - 10);

            CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pFX);
        }

        m_eState = Gate_State::OPENING;
    }
    if (m_tFrameInfo.dwTime + m_tFrameInfo.dwMotion_Speed < GetTickCount64())
    {
        ++m_tFrameInfo.iStart;
        m_tFrameInfo.dwTime = GetTickCount64();

        if (m_tFrameInfo.iStart > m_tFrameInfo.iEnd)
        {
            m_tFrameInfo.iStart = 11;
            m_eState = Gate_State::OPEN;
            m_bMotionEnd = true;
        }
    }
}

void CGate::Close()
{

    if (m_eState == Gate_State::CLOSE)
    {
        return;
    }
    if (m_eState != Gate_State::CLOSING)
    {
        CSoundManager::GetInstance()->StopSound(SOUND_INTERACT_EFFECT);
        CSoundManager::GetInstance()->PlaySound(L"Gate_Up.wav", SOUND_INTERACT_EFFECT, 0.1f);
        for (int i = -3; i < 4; ++i)
        {
            CEffect* pFX = CAbstractFactory<CEffect>::Create_FX(FX_DUST, m_tInfo.fPosX + i * 20, m_tInfo.fPosY + m_tInfo.fScaleY / 2 - 10);

            CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pFX);
        }

        m_eState = Gate_State::CLOSING;
    }

    if (m_tFrameInfo.dwTime + m_tFrameInfo.dwMotion_Speed < GetTickCount64())
    {
        --m_tFrameInfo.iStart;
        m_tFrameInfo.dwTime = GetTickCount64();

        if (m_tFrameInfo.iStart <= 0)
        {
            m_tFrameInfo.iStart = 0;
            m_eState = Gate_State::CLOSE;
            m_bMotionEnd = true;
        }
    }
}
