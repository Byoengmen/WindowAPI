#include "pch.h"
#include "CArrow.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CObjectManager.h"
#include "CCollisionManager.h"
#include "CTileManager.h"
#include "CSceneManager.h"
#include "CInGame.h"
#include "CMonster.h"

CArrow::CArrow() : m_fDirX(0.f), m_fDirY(1.f), m_fSpeed(0.f), m_fDamage(0.f),
m_fAngle(0.f), m_bStrong(false), m_tSpawnTime(0)
{}

CArrow::~CArrow() { Release(); }

void CArrow::Initialize()
{
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Arrow.bmp", L"Arrow");

    m_tInfo.fScaleX = 24.f;
    m_tInfo.fScaleY = 24.f;

    m_eRenderID = RENDER_OBJECT;
    m_tSpawnTime = GetTickCount64();
}

void CArrow::Launch(float fDirX, float fDirY, float fDamage, bool bStrong)
{
    float fLen = sqrtf(fDirX * fDirX + fDirY * fDirY);
    if (fLen < 0.001f)
    {
        fDirX = 0.f;
        fDirY = 1.f;
        fLen = 1.f;
    }

    m_fDirX = fDirX / fLen;
    m_fDirY = fDirY / fLen;

    m_fAngle = atan2f(m_fDirX, -m_fDirY) * 180.f / PI;
    if (m_fAngle < 0.f)
    {
        m_fAngle += 360.f;
    }

    m_fDamage = fDamage;
    m_bStrong = bStrong;
    m_fSpeed = bStrong ? 26.f : 18.f;
}

int CArrow::Update()
{
    if (m_bDead)
    {
        return DEAD;
    }

    m_tInfo.fPosX += m_fDirX * m_fSpeed;
    m_tInfo.fPosY += m_fDirY * m_fSpeed;

    Update_HitBox();

    if (m_tSpawnTime + 2000 < GetTickCount64() ||
        m_tInfo.fPosX < 0.f || m_tInfo.fPosX > SCREEN_MAX_X ||
        m_tInfo.fPosY < 0.f || m_tInfo.fPosY > SCREEN_MAX_Y)
    {
        m_bDead = true;
        return DEAD;
    }

    if (CCollisionManager::CollisionTargetPos(CTileManager::GetInstance()->GetTileVector(), m_tHitBox))
    {
        m_bDead = true;
        return DEAD;
    }

    // 몬스터, 보스
    if (Hit_Target(OBJECT_MONSTER) || Hit_Target(OBJECT_BOSS))
    {
        m_bDead = true;
        return DEAD;
    }

    return NOEVENT;
}

void CArrow::LateUpdate()
{}

void CArrow::Render(HDC hDC)
{
    int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

    HDC hArrow = CBmpManager::GetInstance()->FindImage(L"Arrow");

    int iCell = (int)roundf(m_fAngle / 11.25f) % 32;
    int iHalf = m_iRenderSize / 2;

    GdiTransparentBlt(
        hDC,
        (int)m_tInfo.fPosX - iHalf + iScrollX,
        (int)m_tInfo.fPosY - iHalf + iScrollY,
        m_iRenderSize,
        m_iRenderSize,
        hArrow,
        m_iCellSize * iCell,
        0,
        m_iCellSize,
        m_iCellSize,
        RGB(255, 0, 255)
    );

    if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
    {
        Show_HitBox(hDC, iScrollX, iScrollY);
    }
}

void CArrow::Release()
{}

void CArrow::Update_HitBox()
{
    float fTipX = m_tInfo.fPosX + m_fDirX * m_fTipOffset;
    float fTipY = m_tInfo.fPosY + m_fDirY * m_fTipOffset;

    m_tHitBox.left = (long)(fTipX - 12.f);
    m_tHitBox.top = (long)(fTipY - 12.f);
    m_tHitBox.right = (long)(fTipX + 12.f);
    m_tHitBox.bottom = (long)(fTipY + 12.f);
}

bool CArrow::Hit_Target(Object_ID eID)
{
    RECT rc{};

    for (auto& pObj : CObjectManager::GetInstance()->GetList()[eID])
    {
        CMonster* pMonster = static_cast<CMonster*>(pObj);

        if (pMonster->GetStatus().fHP <= 0.f)
        {
            continue;
        }

        if (IntersectRect(&rc, &m_tHitBox, pMonster->GetHitBox()))
        {
            pMonster->SetDamage(m_fDamage);
            return true;
        }
    }
    return false;
}