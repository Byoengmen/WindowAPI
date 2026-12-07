#include "pch.h"
#include "CGoblin.h"
#include "CScrollManager.h"
#include "CObjectManager.h"
#include "CBmpManager.h"
#include "CSoundManager.h"
#include "CSceneManager.h"
#include "CInGame.h"
#include "CQuestManager.h"

CGoblin::CGoblin() : m_tTime(0)
{}

CGoblin::~CGoblin()         { Release(); }

void CGoblin::Initialize()
{
    m_tInfo.fPosX       =   1000;
    m_tInfo.fPosY       =   500;
    m_tInfo.fScaleX     =   256.f;
    m_tInfo.fScaleY     =   256.f;

    m_tStatus.fAtk      =   3.f;
    m_tStatus.fHP       =   30.f;
    m_tStatus.fMaxHP    =   m_tStatus.fHP;
    m_tStatus.fSpeed    =   2.f;
    
    m_tTime             =   GetTickCount64();

    if (!(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty()))
    {
        m_pTarget = CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front();
    }

    ChangeState(Monster_State::IDLE);

    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Monster/Goblin/Goblin_Back.bmp",          L"Goblin_Up");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Monster/Goblin/Goblin_Front.bmp",         L"Goblin_Down");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Monster/Goblin/Goblin_Left.bmp",          L"Goblin_Left");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Monster/Goblin/Goblin_Right.bmp",         L"Goblin_Right");
}

int CGoblin::Update()
{
    if (m_bDead)
    {
        return DEAD;
    }
    __super::Move_Frame();
    __super::Hit();


    if (m_pTarget == nullptr)
    {
        return NOEVENT;
    }

    float remDist = sqrt(((m_tInfo.fPosY - m_pTarget->GetInfo()->fPosY) * (m_tInfo.fPosY - m_pTarget->GetInfo()->fPosY)) +
        ((m_pTarget->GetInfo()->fPosX - m_tInfo.fPosX) * (m_pTarget->GetInfo()->fPosX - m_tInfo.fPosX)));
    
    if (m_eState == Monster_State::DEATH)
    {
        if (m_bMotionEnd)
        {
            return DEAD;
        }

        return NOEVENT;
    }

    if (m_bHit)
    {
        CSoundManager::GetInstance()->PlaySound(L"Goblin_Hit.wav", SOUND_MONSTER_EFFECT, 0.1f);
        ChangeState(Monster_State::HIT);
        
        return NOEVENT;
    }

    if (m_eState != Monster_State::ATTACK)
    {
        if (remDist > 128.f)
        {
            ChangeState(Monster_State::TRACE);
            float    fWidth(0.f);

            fWidth = m_pTarget->GetInfo()->fPosX - m_tInfo.fPosX;

            float    fRadian = acosf(fWidth / remDist);

            m_fAngle = fRadian * (180.f / PI);

            if (m_pTarget->GetInfo()->fPosY > m_tInfo.fPosY)
            {
                m_fAngle *= -1.f;
            }
        }
        else
        {
            if (m_tAttack_CoolTime + 1000 < GetTickCount64())
            {
                ChangeState(Monster_State::ATTACK);
            }
            else
            {
                ChangeState(Monster_State::IDLE);
            }
        }
    }
    
    switch (m_eState)
    {
    case Monster_State::TRACE:
        m_tInfo.fPosX += m_tStatus.fSpeed * cosf(m_fAngle * PI / 180.f);
        m_tInfo.fPosY -= m_tStatus.fSpeed * sinf(m_fAngle * PI / 180.f);

        for (auto& pOther : CObjectManager::GetInstance()->GetList()[OBJECT_MONSTER])
        {
            if (pOther == this)
            {
                continue;
            }

            float fDX = m_tInfo.fPosX - pOther->GetInfo()->fPosX;
            float fDY = m_tInfo.fPosY - pOther->GetInfo()->fPosY;
            float fDist = sqrtf(fDX * fDX + fDY * fDY);

            if (fDist < 48.f)
            {
                if (fDist < 0.01f)
                {
                    fDX = 1.f;
                    fDY = 0.f;
                    fDist = 1.f;
                }

                float fPush = (48.f - fDist) * 0.3f;
                m_tInfo.fPosX += fDX / fDist * fPush;
                m_tInfo.fPosY += fDY / fDist * fPush;
            }
        }
        break;

    case Monster_State::ATTACK:
        if (m_bMotionEnd)
        {
            m_tAttack_CoolTime = GetTickCount64();
            ChangeState(Monster_State::IDLE);

            break;
        }

        CSoundManager::GetInstance()->PlaySound(L"Monster_Attack.wav",SOUND_MONSTER_EFFECT, 0.1);

        if (0 <= m_tFrameInfo.iStart && m_tFrameInfo.iStart <= 3)
        {
            m_eAttack_State = Attack_Step::CASTING;
        }
        else if (4 <= m_tFrameInfo.iStart && m_tFrameInfo.iStart <= 8)
        {
            m_eAttack_State = Attack_Step::ACT;
        }
        else if (9 <= m_tFrameInfo.iStart && m_tFrameInfo.iStart <= 11)
        {
            m_eAttack_State = Attack_Step::FINISH;
        }
        break;
    }

    if (m_tTime + 5000 < GetTickCount64())
    {
        CSoundManager::GetInstance()->StopSound(SOUND_MONSTER_EFFECT);
        CSoundManager::GetInstance()->PlaySound(L"Goblin.wav", SOUND_MONSTER_EFFECT, 0.1f);
        m_tTime = GetTickCount64();
    }

    __super::Update_Rect();
    Update_HitBox();

    return NOEVENT;
}

void CGoblin::LateUpdate()
{
    if (m_tStatus.fHP <= 0 && m_eState != Monster_State::DEATH)
    {
        CQuestManager::GetInstance()->AddKill();
        ChangeState(Monster_State::DEATH);
    }

    if (m_eState != Monster_State::ATTACK &&
        m_eState != Monster_State::HIT &&
        m_eState != Monster_State::DEATH)
    {
        ChangeDir();
    }
}

void CGoblin::Render(HDC hDC)
{
    int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

    HDC hMemDC = CBmpManager::GetInstance()->FindImage(m_pFrameKey);

    if ((m_eState == Monster_State::HIT || m_eState == Monster_State::DEATH) &&
        m_eDir == Direction::BACK)
    {
        m_pFrameKey = L"Goblin_Down";
    }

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

    Render_HpBar(hDC, iScrollX, iScrollY);

    if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
    {
        Show_HitBox(hDC, iScrollX, iScrollY);
        ShowAttackHitBox(hDC, iScrollX, iScrollY);
    }
}

void CGoblin::Release()
{}

void CGoblin::ChangeDir()
{
    if (m_pTarget == nullptr)
    {
        return;
    }

    float fX = fabs(m_pTarget->GetInfo()->fPosX - m_tInfo.fPosX);
    float fY = fabs(m_pTarget->GetInfo()->fPosY - m_tInfo.fPosY);

    if (fX > fY)
    {
        if (m_pTarget->GetInfo()->fPosX > m_tInfo.fPosX)
        {
            m_pFrameKey = L"Goblin_Right";
            m_eDir = Direction::RIGHT;
        }
        else
        {
            m_pFrameKey = L"Goblin_Left";
            m_eDir = Direction::LEFT;
        }
    }
    else
    {
        if (m_pTarget->GetInfo()->fPosY > m_tInfo.fPosY)
        {
            m_pFrameKey = L"Goblin_Down";
            m_eDir = Direction::FRONT;
        }
        else
        {
            m_pFrameKey = L"Goblin_Up";
            m_eDir = Direction::BACK;
        }
    }
}

void CGoblin::Update_HitBox()
{
    m_tHitBox.left   = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 10.f));
    m_tHitBox.top    = (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 5.f));
    m_tHitBox.right  = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 10.f));
    m_tHitBox.bottom = (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 10.f));

    if (m_eState == Monster_State::ATTACK)
    {
        m_tAttackHitBox = m_tHitBox;
        switch (m_eDir)
        {
        case Direction::FRONT:
            m_tAttackHitBox.bottom = m_tHitBox.bottom + 70;
            m_tAttackHitBox.top = m_tHitBox.bottom;
            break;
        case Direction::BACK:
            m_tAttackHitBox.top = m_tHitBox.top - 70;
            m_tAttackHitBox.bottom = m_tHitBox.top;
            break;
        case Direction::LEFT:
            m_tAttackHitBox.left = m_tHitBox.left - 70;
            m_tAttackHitBox.right = m_tHitBox.left;
            break;
        case Direction::RIGHT:
            m_tAttackHitBox.right = m_tHitBox.right + 70;
            m_tAttackHitBox.left = m_tHitBox.right;
            break;
        }
    }
    else
    {
        m_tAttackHitBox = { 0,0,0,0 };

    }
}
