#include "pch.h"
#include "CMoument.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CSoundManager.h"
#include "CEffect.h"
#include "CAbstractFactory.h"
#include "CObjectManager.h"
#include "CInGame.h"
#include "CSceneManager.h"

CMoument::CMoument() : m_eState(Moument_State::STATE_END), m_bUse(false), m_bFX(false)
{}

CMoument::~CMoument()
{  Release(); }

void CMoument::Update_HitBox()
{
    m_tHitBox.left      = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 2));
    m_tHitBox.top       = (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 2));
    m_tHitBox.right     = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 2));
    m_tHitBox.bottom    = (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2));
}

void CMoument::Initialize()
{
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Interaction/Moument.bmp", L"Moument");

    m_tInfo.fScaleX = 64.f;
    m_tInfo.fScaleY = 128.f;

    m_tFrameInfo.iStart = 0;
    m_tFrameInfo.iEnd = 11;
    m_tFrameInfo.dwTime = GetTickCount64();
    m_tFrameInfo.dwMotion_Speed = 100;

    m_eState = Moument_State::UP;

    m_eAction = ActionType::TALK;

    m_eRenderID = RENDER_OBJECT;
}

int CMoument::Update()
{
    if (m_bDead)
    {
        return DEAD;
    }
    __super::Update_Rect();
    Update_HitBox();

    if (m_eState == Moument_State::UP)
    {   
        __super::Move_Frame();
        if (!m_bFX)
        {
            CSoundManager::GetInstance()->StopSound(SOUND_INTERACT_EFFECT);
            CSoundManager::GetInstance()->PlaySound(L"Gate_Up.wav", SOUND_INTERACT_EFFECT, 0.1f);

            for (int i = -3; i < 4; ++i)
            {
                CEffect* pFX = CAbstractFactory<CEffect>::Create_FX(FX_DUST, m_tInfo.fPosX + i * 20, m_tInfo.fPosY + m_tInfo.fScaleY / 2 - 10);

                CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pFX);
            }
            m_bFX = true;
        }
    }
    if (m_bMotionEnd)
    {
        m_tFrameInfo.iStart = m_tFrameInfo.iEnd;
        m_eState = Moument_State::DONE;
    }

    return NOEVENT;
}

void CMoument::LateUpdate()
{}

void CMoument::Render(HDC hDC)
{
    HDC hMoument = CBmpManager::GetInstance()->FindImage(L"Moument");

    int iScrollX = CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = CScrollManager::GetInstance()->GetScrollY();

    GdiTransparentBlt(
        hDC,
        (int)(m_tRect.left + iScrollX),
        (int)(m_tRect.top + iScrollY),
        (int)m_tInfo.fScaleX,
        (int)m_tInfo.fScaleY,
        hMoument,
        m_tInfo.fScaleX * m_tFrameInfo.iStart,
        0,
        (INT)m_tInfo.fScaleX,
        (INT)m_tInfo.fScaleY,
        RGB(255, 0, 255)
    );

    if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
    {
        Show_HitBox(hDC, iScrollX, iScrollY);
    }
}

void CMoument::Release()
{}

void CMoument::Interact(Direction eDir)
{
    if (m_eState == Moument_State::DONE)
    {
        m_bUse = true;

    }
}
