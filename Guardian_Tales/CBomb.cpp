#include "pch.h"
#include "CBomb.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CSceneManager.h"
#include "CInGame.h"
#include "CObjectManager.h"
#include "CAbstractFactory.h"
#include "CEffect.h"
#include "CSoundManager.h"

CBomb::CBomb() : m_bExplosion(false), m_tExplosionTime(0), m_tSpawnTime(0), m_fRadius(0.f), m_fDamage(0.f), m_fOffsetY(0.f)
{}

CBomb::~CBomb()         { Release(); }

void CBomb::Initialize()
{
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Monster/Boss/Bomb.bmp", L"Bomb");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Effect/Bomb_Warning.bmp", L"Warning");

    m_tSpawnTime = GetTickCount64();

    m_fRadius = 128.f;

    m_fDamage = 10.f;

    m_tInfo.fScaleX = 64.f;
    m_tInfo.fScaleY = 64.f;



    m_eRenderID = RENDER_EFFECT;
}

int CBomb::Update()
{
    if (m_bDead)
    {
        return DEAD;
    }

    float fRatio = (float)(GetTickCount64() - m_tSpawnTime) / 1000.f;

    fRatio = std::clamp(fRatio, 0.f, 1.f);

    m_fOffsetY = -400 * (1 - fRatio * fRatio);

    if (m_tSpawnTime + 1000 < GetTickCount64() && !m_bExplosion)
    {
        m_bExplosion = true;
        m_tExplosionTime = GetTickCount64();
        CSoundManager::GetInstance()->StopSound(SOUND_MONSTER_EFFECT);
        CSoundManager::GetInstance()->PlaySound(L"Bomb.wav", SOUND_MONSTER_EFFECT, 0.1f);
        CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT,
            CAbstractFactory<CEffect>::Create_FX(FX_EXPLOSION, m_tInfo.fPosX, m_tInfo.fPosY));
    }

    
    __super::Update_Rect();
    Update_HitBox();

    return NOEVENT;
}

void CBomb::LateUpdate()
{
    if (m_tExplosionTime + 200 < GetTickCount64() && m_bExplosion)
    {
        m_bDead = true;
        return;
    }
}

void CBomb::Render(HDC hDC)
{
    int iScrollX = CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = CScrollManager::GetInstance()->GetScrollY();


    HDC hBomb = CBmpManager::GetInstance()->FindImage(L"Bomb");
    HDC hWarning = CBmpManager::GetInstance()->FindImage(L"Warning");
    //RECT rc;

    //rc.left     = m_tInfo.fPosX - m_fRadius + iScrollX;
    //rc.top      = m_tInfo.fPosY - m_fRadius + iScrollY;
    //rc.right    = m_tInfo.fPosX + m_fRadius + iScrollX;
    //rc.bottom   = m_tInfo.fPosY + m_fRadius + iScrollY;

    if (!m_bExplosion)
    {
        BLENDFUNCTION bf;

        bf.BlendOp = AC_SRC_OVER;
        bf.BlendFlags = 0;
        bf.SourceConstantAlpha = 255;
        bf.AlphaFormat = AC_SRC_ALPHA;
        AlphaBlend(
            hDC,
            (int)m_tInfo.fPosX - m_fRadius + iScrollX,
            (int)m_tInfo.fPosY - m_fRadius + iScrollY,
            (int)m_fRadius * 2,
            (int)m_fRadius * 2,
            hWarning,
            0,
            0,
            256,
            256,
            bf
        );
        //Ellipse_Brush(hDC, rc, 255, 0, 0);
        GdiTransparentBlt(
            hDC,
            (int)m_tInfo.fPosX - m_tInfo.fScaleX / 2 + iScrollX,
            (int)m_tInfo.fPosY - m_tInfo.fScaleY / 2 + m_fOffsetY + iScrollY,
            (int)m_tInfo.fScaleX * 1.5,
            (int)m_tInfo.fScaleY * 1.5,
            hBomb,
            0, 0,
            (int)m_tInfo.fScaleX,
            (int)m_tInfo.fScaleY,
            RGB(255, 0, 255)
        );
    }
    else
    {

        //Ellipse_Brush(hDC, rc, 255, 165, 0);
    }

    if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
    {
        Show_HitBox(hDC, iScrollX, iScrollY);
    }
}

void CBomb::Release()
{}

void CBomb::Update_HitBox()
{
    m_tHitBox.left    =   m_tInfo.fPosX - m_fRadius;
    m_tHitBox.right   =   m_tInfo.fPosX + m_fRadius;
    m_tHitBox.top     =   m_tInfo.fPosY - m_fRadius;
    m_tHitBox.bottom  =   m_tInfo.fPosY + m_fRadius;
}
