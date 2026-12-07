#include "pch.h"
#include "CRock.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CSceneManager.h"
#include "CInGame.h"
#include "CObjectManager.h"
#include "CSoundManager.h"
#include "CAbstractFactory.h"
#include "CEffect.h"

CRock::CRock() : m_bTouch(false)
{}

CRock::~CRock()         { Release(); }

void CRock::Update_HitBox()
{
    m_tHitBox.left      = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 2));
    m_tHitBox.top       = (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 2));
    m_tHitBox.right     = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 2));
    m_tHitBox.bottom    = (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2));
}

void CRock::Initialize()
{
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Interaction/Rock.bmp", L"Rock");
    m_tInfo.fScaleX = 64.f;
    m_tInfo.fScaleY = 64.f;

    m_eAction = CRUSH;
    m_eRenderID = RENDER_OBJECT;

    m_pFrameKey = L"Rock";
}

int CRock::Update()
{
    if (m_bDead)
    {
        return DEAD;
    }
    __super::Update_Rect();
    Update_HitBox();
    return 0;
}

void CRock::LateUpdate()
{}

void CRock::Render(HDC hDC)
{
    int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

    HDC hMemDC = CBmpManager::GetInstance()->FindImage(m_pFrameKey);

    GdiTransparentBlt(
        hDC,
        (int)(m_tRect.left + iScrollX),
        (int)(m_tRect.top + iScrollY),
        (int)m_tInfo.fScaleX,
        (int)m_tInfo.fScaleY,
        hMemDC,
        (INT)m_tInfo.fScaleX * m_tFrameInfo.iStart,
        (INT)m_tInfo.fScaleY * m_tFrameInfo.iMotion_Number,
        (INT)m_tInfo.fScaleX,
        (INT)m_tInfo.fScaleY,
        RGB(255, 0, 255)
    );

    if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
    {
        Show_HitBox(hDC, iScrollX, iScrollY);
    }
}

void CRock::Release()
{}

void CRock::Interact(Direction eDir)
{
    if (CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
    {
        return;
    }

    if (static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front())->Has_Item(ITEM_DRILL))
    {
        CSoundManager::GetInstance()->StopSound(SOUND_INTERACT_EFFECT);
        CSoundManager::GetInstance()->PlaySound(L"Destroy_Rock.wav", SOUND_INTERACT_EFFECT, 0.1);
        CEffect* pLT    = CAbstractFactory<CEffect>::Create_FX(FX_DEBRIS, m_tInfo.fPosX, m_tInfo.fPosY);
        CEffect* pRT    = CAbstractFactory<CEffect>::Create_FX(FX_DEBRIS, m_tInfo.fPosX, m_tInfo.fPosY);
        CEffect* pLB    = CAbstractFactory<CEffect>::Create_FX(FX_DEBRIS, m_tInfo.fPosX, m_tInfo.fPosY);
        CEffect* pRB    = CAbstractFactory<CEffect>::Create_FX(FX_DEBRIS, m_tInfo.fPosX, m_tInfo.fPosY);
        
        pLT->SetSpeed(-0.5f, -0.5f);
        pRT->SetSpeed( 0.5f, -0.5f);
        pLB->SetSpeed(-0.5f,  0.5f);
        pRB->SetSpeed( 0.5f,  0.5f);

        CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pLT);
        CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pRT);
        CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pLB);
        CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pRB);
        SetDead();
    }
    else
    {
        m_bTouch = true;

        CSoundManager::GetInstance()->StopSound(SOUND_INTERACT_EFFECT);
        CSoundManager::GetInstance()->PlaySound(L"Rock_Fail.wav", SOUND_INTERACT_EFFECT, 0.1f);
    }
}
