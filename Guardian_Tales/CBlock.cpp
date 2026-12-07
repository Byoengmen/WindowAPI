#include "pch.h"
#include "CBlock.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CCollisionManager.h"
#include "CTileManager.h"
#include "CSoundManager.h"
#include "CSceneManager.h"
#include "CInGame.h"
#include "CObjectManager.h"
#include "CAbstractFactory.h"
#include "CEffect.h"

CBlock::CBlock() : m_fMoveSpeed(0.f), m_eState(State::Push_Block), m_tEffectTime(0)
{
    ZeroMemory(&m_tTarget_Pos, sizeof(POINT));
    ZeroMemory(&m_tDir_Pos, sizeof(POINT));
}

CBlock::~CBlock()           { Release(); }

void CBlock::Update_HitBox()
{
    m_tHitBox.left      = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 2));
    m_tHitBox.top       = (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 2));
    m_tHitBox.right     = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 2));
    m_tHitBox.bottom    = (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2));

}

void CBlock::Initialize()
{

    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Interaction/Small_Block.bmp", L"Small_Block");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Interaction/Big_Block.bmp",   L"Big_Block");

    m_eAction       =   PUSH;
    m_fMoveSpeed    =   4.f;

    m_tInfo.fScaleX = 64.f;
    m_tInfo.fScaleY = 64.f;

    m_eRenderID     =   RENDER_OBJECT;
}

int CBlock::Update()
{
    if (m_bInter)
    {
        m_tInfo.fPosX += m_tDir_Pos.x * m_fMoveSpeed;
        m_tInfo.fPosY += m_tDir_Pos.y * m_fMoveSpeed;
        CSoundManager::GetInstance()->PlaySound(L"Push.wav", SOUND_INTERACT_EFFECT, 0.1f);

        if (m_tEffectTime + 100 < GetTickCount64())
        {
            m_tEffectTime = GetTickCount64();

            float fPosX = m_tInfo.fPosX - m_tDir_Pos.x * 20;
            float fPosY = m_tInfo.fPosY - m_tDir_Pos.y * 20 + 20;

            CEffect* pFX = CAbstractFactory<CEffect>::Create_FX(FX_DUST, fPosX, fPosY);

            CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pFX);
        }
    }
    //if (fabs(m_tInfo.fPosX - m_tTarget_Pos.x) >= m_tTarget_Pos.x)
    //{
    //    ZeroMemory(&m_tDir_Pos, sizeof(POINT));                       // 진섭이형이 말한 쭉 미는 바위
    //    m_bMove = false;
    //}

    if (m_bInter && ((m_tTarget_Pos.x - m_tInfo.fPosX) * m_tDir_Pos.x + (m_tTarget_Pos.y - m_tInfo.fPosY) * m_tDir_Pos.y <= 0))
    {
        ZeroMemory(&m_tDir_Pos, sizeof(POINT));
        m_bInter = false;
    }
    __super::Update_Rect();
    Update_HitBox();
    __super::Move_Frame();
    return 0;
}

void CBlock::LateUpdate()
{
}

void CBlock::Render(HDC hDC)
{

    int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

    if (m_tInfo.fPosX + iScrollX >= 0 && m_tInfo.fPosX + iScrollX < WINCX &&
        m_tInfo.fPosY + iScrollY >= 0 && m_tInfo.fPosY + iScrollY < WINCY)
    {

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
}

void CBlock::Release()
{}

void CBlock::Interact(Direction eDir)
{
    if (m_eState == State::Push_Block)
    {

        if (m_bInter)
        {
            return;
        }

        ZeroMemory(&m_tDir_Pos, sizeof(POINT));
        switch (eDir)
        {
        case Direction::FRONT:
            m_tDir_Pos.y = 1;
            break;
        case Direction::BACK:
            m_tDir_Pos.y = -1;
            break;

        case Direction::LEFT:
            m_tDir_Pos.x = -1;
            break;

        case Direction::RIGHT:
            m_tDir_Pos.x = 1;
            break;

        }
        RECT rc = m_tHitBox;
        rc.left += m_tDir_Pos.x * TILE_SCALE_X;
        rc.top += m_tDir_Pos.y * TILE_SCALE_Y;
        rc.right += m_tDir_Pos.x * TILE_SCALE_X;
        rc.bottom += m_tDir_Pos.y * TILE_SCALE_Y;

        if (CCollisionManager::CollisionTargetPos(CTileManager::GetInstance()->GetTileVector(), rc))
        {

            ZeroMemory(&m_tDir_Pos, sizeof(POINT));
            return;
        }
        RECT  Temp{};
        for (auto pObject : CObjectManager::GetInstance()->GetList()[OBJECT_ROCK])
        {
            if (IntersectRect(&Temp, &rc, pObject->GetHitBox()))
            {
                ZeroMemory(&m_tDir_Pos, sizeof(POINT));
                return;
            }
        }
        for (auto pObject : CObjectManager::GetInstance()->GetList()[OBJECT_BLOCK])
        {
            if (IntersectRect(&Temp, &rc, pObject->GetHitBox()))
            {
                if (pObject == this)
                {
                    continue;
                }
                ZeroMemory(&m_tDir_Pos, sizeof(POINT));
                return;
            }
        }
        for (auto pObject : CObjectManager::GetInstance()->GetList()[OBJECT_GATE])
        {
            if (IntersectRect(&Temp, &rc, pObject->GetHitBox()))
            {
                ZeroMemory(&m_tDir_Pos, sizeof(POINT));
                return;
            }
        }
        m_bInter = true;
        m_tTarget_Pos.x = (LONG)(m_tInfo.fPosX + m_tDir_Pos.x * TILE_SCALE_X);
        m_tTarget_Pos.y = (LONG)(m_tInfo.fPosY + m_tDir_Pos.y * TILE_SCALE_Y);


    }
}


void CBlock::SetOption(int iOption)
{
    m_eState = (State)iOption;

    switch (m_eState)
    {
        case Push_Block:
            m_pFrameKey = L"Small_Block";

            break;

        case Fix_Block:
            m_pFrameKey = L"Big_Block";
            break;
    }
}
