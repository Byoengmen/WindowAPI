#include "pch.h"
#include "CEffect.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CInGame.h"
#include "CSceneManager.h"
#include "CObjectManager.h"
#include "CPlayer.h"
#include "CMonster.h"

CEffect::CEffect() :    m_fMoveSpeed_X(0.f), m_fMoveSpeed_Y(0.f), m_tStartTime(0), 
                        m_tEndTime(0), m_iDamage(0), m_eID(FX_END), m_eDir(Direction::FRONT),
                        m_fRatio(0.f)
{}

CEffect::~CEffect()
{ Release(); }

void CEffect::Initialize()
{
    m_eRenderID = RENDER_EFFECT;
    m_tStartTime = GetTickCount64();
}

int CEffect::Update()
{
    if (m_bDead)
    {
        return DEAD;
    }

    if (m_eID == FX_SLASH_1 ||
        m_eID == FX_SLASH_2 ||
        m_eID == FX_THRUST  ||
        m_eID == FX_EXPLOSION)
    {
        __super::Move_Frame();

    }
    else if (m_eID == FX_DUST)
    {
        if (m_tEndTime < GetTickCount64())
        {
            m_fRatio = 0.f;
        }
        else
        {
            float Dst = m_tEndTime - GetTickCount64();
            float Src = m_tEndTime - m_tStartTime;

            m_fRatio = Dst / Src;
        }

        m_tInfo.fScaleX = m_fStartScaleX * m_fRatio;
        m_tInfo.fScaleY = m_fStartScaleY * m_fRatio;
    }
    else if (m_eID == FX_DEBRIS)
    {
        if (m_tEndTime < GetTickCount64())
        {
            m_fRatio = 0.f;
        }
        else
        {
            float Dst = m_tEndTime - GetTickCount64();
            float Src = m_tEndTime - m_tStartTime;

            m_fRatio = Dst / Src;
        }

        m_tInfo.fScaleX = m_fStartScaleX * 1 + (1 - m_fRatio) * 0.5f;
        m_tInfo.fScaleY = m_fStartScaleY * 1 + (1 - m_fRatio) * 0.5f;
    }

    else if (m_eID == FX_SPAWN)
    {
        if (m_tEndTime < GetTickCount64())
        {
            m_fRatio = 0.f;
        }
        else
        {
            float Dst = m_tEndTime - GetTickCount64();
            float Src = m_tEndTime - m_tStartTime;

            m_fRatio = Dst / Src;
        }

        m_tInfo.fScaleX = m_fStartScaleX * (1 + (1 - m_fRatio) * 0.5f);
        m_tInfo.fScaleY = m_fStartScaleY * (1 + (1 - m_fRatio) * 0.5f);
    }

    __super::Update_Rect();
    Update_HitBox();

    m_tInfo.fPosX += m_fMoveSpeed_X;
    m_tInfo.fPosY += m_fMoveSpeed_Y;

    return NOEVENT;
}

void CEffect::LateUpdate()
{
    if (m_eID == FX_DAMAGE)
    {
        if (m_tEndTime < GetTickCount64())
        {
            m_bDead = true;
        }
    }

    if (m_eID == FX_SLASH_1 ||
        m_eID == FX_SLASH_2 ||
        m_eID == FX_THRUST ||
        m_eID == FX_EXPLOSION)
    {
        if (m_bMotionEnd)
        {
            m_bDead = true;
        }
    }

    if (m_eID == FX_DUST)
    {
        if (m_tEndTime < GetTickCount64())
        {
            m_bDead = true;
        }
    }

    if (m_eID == FX_DEBRIS)
    {
        if (m_tEndTime < GetTickCount64())
        {
            m_bDead = true;
        }
    }

    if (m_eID == FX_SPAWN)
    {
        if (m_tEndTime < GetTickCount64())
        {
            m_bDead = true;
        }
    }
}

void CEffect::Render(HDC hDC)
{
    int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

    int iDamage = m_iDamage;
    int iDigit(0);
   
    
    if (m_tInfo.fPosX + iScrollX >= 0 && m_tInfo.fPosX + iScrollX < WINCX &&
        m_tInfo.fPosY + iScrollY >= 0 && m_tInfo.fPosY + iScrollY < WINCY)
    {
        if (m_eID == FX_DAMAGE)
        {
            int temp = (int)(m_tRect.left + iScrollX);
            while (true)
            {
                if (iDamage == 0)
                {
                    break;
                }
                HDC hMemDC = CBmpManager::GetInstance()->FindImage(m_pFrameKey);
                GdiTransparentBlt(
                    hDC,
                    temp,
                    (int)(m_tRect.top + iScrollY),
                    (int)m_tInfo.fScaleX,
                    (int)m_tInfo.fScaleY,
                    hMemDC,
                    (INT)m_tInfo.fScaleX * (iDamage % 10),
                    0,
                    (INT)m_tInfo.fScaleX,
                    (INT)m_tInfo.fScaleY,
                    RGB(255, 0, 255)
                );
                iDamage /= 10;
                ++iDigit;
                temp -= 24;
            }
        }
        else if (m_eID == FX_SLASH_1 ||
                 m_eID == FX_SLASH_2 ||
                 m_eID == FX_THRUST)
        {
            if (m_bMotionEnd)
            {
                return;
            }

            switch (m_eDir)
            {
            case Direction::FRONT:
                m_pFrameKey = L"Attack_Effect_Down";
                break;

            case  Direction::BACK:
                m_pFrameKey = L"Attack_Effect_Up";
                break;

            case Direction::LEFT:
                m_pFrameKey = L"Attack_Effect_Left";
                break;

            case Direction::RIGHT:
                m_pFrameKey = L"Attack_Effect_Right";
                break;
            }
            HDC hMemDC = CBmpManager::GetInstance()->FindImage(m_pFrameKey);
            const float fMul = 3.f;

            GdiTransparentBlt(
                hDC,
                (int)(m_tRect.left + iScrollX + m_tInfo.fScaleX / 2.f - m_tInfo.fScaleX * fMul / 2.f),
                (int)(m_tRect.top + iScrollY + m_tInfo.fScaleY / 2.f - m_tInfo.fScaleY * fMul / 2.f),
                (int)(m_tInfo.fScaleX * fMul),
                (int)(m_tInfo.fScaleY * fMul),
                hMemDC,
                (INT)m_tInfo.fScaleX * m_tFrameInfo.iStart,
                (INT)m_tInfo.fScaleY * m_tFrameInfo.iMotion_Number,
                (INT)m_tInfo.fScaleX,
                (INT)m_tInfo.fScaleY,
                RGB(255, 0, 255)
            );
        }
        else if (m_eID == FX_DUST)
        {
            HDC hDust = CBmpManager::GetInstance()->FindImage(m_pFrameKey);

            if (m_tInfo.fScaleX < 1 ||
                m_tInfo.fScaleY < 1)
            {
                return;
            }

            BLENDFUNCTION bf;

            bf.BlendOp = AC_SRC_OVER;
            bf.BlendFlags = 0;
            bf.SourceConstantAlpha = (BYTE)(255 * m_fRatio);
            bf.AlphaFormat = AC_SRC_ALPHA;

            AlphaBlend(
                hDC,
                (int)m_tRect.left    + iScrollX,
                (int)m_tRect.top     + iScrollY,
                (int)m_tInfo.fScaleX,
                (int)m_tInfo.fScaleY,
                hDust,
                0,
                0,
                107,
                88,
                bf
            );

        }
        else if (m_eID == FX_DEBRIS)
        {
            HDC hDebris = CBmpManager::GetInstance()->FindImage(m_pFrameKey);

            if (m_tInfo.fScaleX < 1 ||
                m_tInfo.fScaleY < 1)
            {
                return;
            }

            BLENDFUNCTION bf;

            bf.BlendOp = AC_SRC_OVER;
            bf.BlendFlags = 0;
            bf.SourceConstantAlpha = (BYTE)(255 * m_fRatio);
            bf.AlphaFormat = AC_SRC_ALPHA;

            AlphaBlend(
                hDC,
                (int)m_tRect.left + iScrollX,
                (int)m_tRect.top + iScrollY,
                (int)m_tInfo.fScaleX,
                (int)m_tInfo.fScaleY,
                hDebris,
                0,
                0,
                100,
                104,
                bf
            );
        }
        else if (m_eID == FX_SPAWN)
        {
            HDC hSpawn = CBmpManager::GetInstance()->FindImage(m_pFrameKey);

            if (m_tInfo.fScaleX < 1 ||
                m_tInfo.fScaleY < 1)
            {
                return;
            }

            BLENDFUNCTION bf;

            bf.BlendOp = AC_SRC_OVER;
            bf.BlendFlags = 0;
            bf.SourceConstantAlpha = (BYTE)(255 * m_fRatio);
            bf.AlphaFormat = AC_SRC_ALPHA;

            AlphaBlend(
                hDC,
                (int)m_tRect.left + iScrollX,
                (int)m_tRect.top + iScrollY,
                (int)m_tInfo.fScaleX,
                (int)m_tInfo.fScaleY,
                hSpawn,
                0,
                0,
                122,
                124,
                bf
            );
        }
        else if (m_eID == FX_EXPLOSION)
        {
            if (m_bMotionEnd)
            {
                return;
            }

            HDC hExplosion = CBmpManager::GetInstance()->FindImage(m_pFrameKey);

            BLENDFUNCTION bf;

            bf.BlendOp = AC_SRC_OVER;
            bf.BlendFlags = 0;
            bf.SourceConstantAlpha = 255;
            bf.AlphaFormat = AC_SRC_ALPHA;

            AlphaBlend(
                hDC,
                (int)m_tInfo.fPosX - m_tInfo.fScaleX + iScrollX,
                (int)m_tInfo.fPosY - m_tInfo.fScaleY + iScrollY,
                (int)m_tInfo.fScaleX * 2,
                (int)m_tInfo.fScaleY * 2,
                hExplosion,
                128 * m_tFrameInfo.iStart,
                0,
                128,
                128,
                bf
            );
        }

        if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
        {
            Show_HitBox(hDC, iScrollX, iScrollY);
        }

    }
}

void CEffect::Release()
{}

void CEffect::Update_HitBox()
{
    m_tHitBox.left      = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 2));
    m_tHitBox.top       = (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 2));
    m_tHitBox.right     = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 2));
    m_tHitBox.bottom    = (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2));
}

void CEffect::SetID(Effect_ID eID)
{
    m_eID = eID; 

    switch (eID)
    {
    case FX_DAMAGE:
        CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Numbers.bmp", L"Numbers");
        m_pFrameKey = L"Numbers";
        m_tEndTime = m_tStartTime + 800;
        m_fMoveSpeed_X = 0.f;
        m_fMoveSpeed_Y = -1.f;
        m_tInfo.fScaleX = 26.f;
        m_tInfo.fScaleY = 38.f;
        break;

    case FX_DEBRIS:
        CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Debris.bmp", L"Debris");
        m_pFrameKey = L"Debris";
        m_tEndTime = m_tStartTime + 600;
        m_tInfo.fScaleX = 44.f * 4.f;
        m_tInfo.fScaleY = 46.f * 4.f;
        m_fStartScaleX = m_tInfo.fScaleX;
        m_fStartScaleY = m_tInfo.fScaleY;
        break;

    case FX_DUST:
        CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Dust.bmp", L"Dust");
        m_pFrameKey = L"Dust";
        m_tEndTime = m_tStartTime + 400;
        m_tInfo.fScaleX = 36.f;
        m_tInfo.fScaleY = 30.f;
        m_fStartScaleX  = m_tInfo.fScaleX;
        m_fStartScaleY  = m_tInfo.fScaleY;
        m_fMoveSpeed_X  = 0.f;
        m_fMoveSpeed_Y  = -0.5f;
        break;

    case FX_EXPLOSION:
        CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/eExplosion.bmp", L"Explosion");
        m_pFrameKey = L"Explosion";
        m_tInfo.fScaleX = 128.f;
        m_tInfo.fScaleY = 128.f;
        m_fStartScaleX = m_tInfo.fScaleX;
        m_fStartScaleY = m_tInfo.fScaleY;
        m_fMoveSpeed_X = 0.f;
        m_fMoveSpeed_Y = 0.f;
        
        m_tFrameInfo.iStart         = 0;
        m_tFrameInfo.iEnd           = 15;
        m_tFrameInfo.iMotion_Number = 0;
        m_tFrameInfo.dwMotion_Speed = 30;
        m_tFrameInfo.dwTime         = GetTickCount64();

        break;

    case FX_SPARKLE:
        break;

    case FX_SPAWN:
        CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Smoke.bmp", L"Smoke");
        m_pFrameKey = L"Smoke";
        m_tEndTime = m_tStartTime + 700;
        m_tInfo.fScaleX = 70.f;
        m_tInfo.fScaleY = 70.f;
        m_fStartScaleX  = m_tInfo.fScaleX;
        m_fStartScaleY  = m_tInfo.fScaleY;
        m_fMoveSpeed_X  = 0.f;
        m_fMoveSpeed_Y  = 0.f;
        break;

    case FX_SLASH_1:
    case FX_SLASH_2:
    case FX_THRUST:
        CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Attack_Effect_Up.bmp", L"Attack_Effect_Up");
        CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Attack_Effect_Down.bmp", L"Attack_Effect_Down");
        CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Attack_Effect_Left.bmp", L"Attack_Effect_Left");
        CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Attack_Effect_Right.bmp", L"Attack_Effect_Right");

        m_tInfo.fScaleX = 72.f;
        m_tInfo.fScaleY = 72.f;
        m_tFrameInfo.dwTime = GetTickCount64();

        switch (m_eID)
        {
        case FX_SLASH_1:
            m_tFrameInfo.iMotion_Number = 0;
            m_tFrameInfo.iEnd = 3;
            m_tFrameInfo.dwMotion_Speed = 65;
            break;
        case FX_SLASH_2:
            m_tFrameInfo.iMotion_Number = 1;
            m_tFrameInfo.iEnd = 3;
            m_tFrameInfo.dwMotion_Speed = 65;
            break;
        case FX_THRUST:
            m_tFrameInfo.iMotion_Number = 2;
            m_tFrameInfo.iEnd = 2;
            m_tFrameInfo.dwMotion_Speed = 80;
            break;
        }
        break;

    }
}
