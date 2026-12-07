#include "pch.h"
#include "CBoss.h"
#include "CBmpManager.h"
#include "CObjectManager.h"
#include "CScrollManager.h"
#include "CSoundManager.h"
#include "CSceneManager.h"
#include "CInGame.h"
#include "CUIManager.h"
#include "CAbstractFactory.h"
#include "CBomb.h"

CBoss::CBoss() : m_eCur_Pattern(Pattern_Step::PATTERN_END), m_eNext_Pattern(Pattern_Step::RUSH), m_tPattern_CoolTime(0), m_iThrowCount(0), m_tTime(0)
{}

CBoss::~CBoss()			{ Release(); }

void CBoss::Initialize()
{
    m_tInfo.fPosX = 1000;
    m_tInfo.fPosY = 500;
    m_tInfo.fScaleX = 512.f;
    m_tInfo.fScaleY = 512.f;

    m_tStatus.fAtk   = 15.f;
    m_tStatus.fHP    = 900.f;
    m_tStatus.fMaxHP = m_tStatus.fHP;
    m_tStatus.fSpeed = 3.f;

    m_eRenderID = RENDER_OBJECT;

    if (!(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty()))
    {
        m_pTarget = CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front();
    }

    ChangeState_Boss(Monster_State::IDLE);

    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Monster/Boss/Boss_Left.bmp",      L"Boss_Left");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Monster/Boss/Boss_Right.bmp",     L"Boss_Right");
}

int CBoss::Update()
{
    if (m_eState == Monster_State::DEATH)
    {
        if (m_bMotionEnd)
        {
            CSceneManager::GetInstance()->RequestSceneChange(SCENE_CLEAR);

            return DEAD;
        }
        __super::Move_Frame();

        return NOEVENT;
    }
    __super::Move_Frame();
    __super::Hit();

    if (m_eState == Monster_State::TRACE)
    {
        if (m_tTime + 100 < GetTickCount64())
        {
            CSoundManager::GetInstance()->PlaySound(L"Boss_Trace.wav", SOUND_INTERACT_EFFECT, 0.1f);
            m_tTime = GetTickCount64();
        }
    }

    if (m_pTarget == nullptr)
    {
        return NOEVENT;
    }

    float remDist = sqrt(((m_tInfo.fPosY - m_pTarget->GetInfo()->fPosY) * (m_tInfo.fPosY - m_pTarget->GetInfo()->fPosY)) +
        ((m_pTarget->GetInfo()->fPosX - m_tInfo.fPosX) * (m_pTarget->GetInfo()->fPosX - m_tInfo.fPosX)));


    if (m_bHit && m_eState != Monster_State::ATTACK)
    {
        if (m_eState == Monster_State::IDLE || m_eState == Monster_State::TRACE)
        {
            ChangeState_Boss(Monster_State::HIT);
        }
            __super::Update_Rect();
            Update_HitBox();
            return NOEVENT;
    }

    if (m_eState != Monster_State::ATTACK)
    {
        if (remDist >= 2048.f)
        {
            ChangeState_Boss(Monster_State::IDLE);
        }
        else if (256.f < remDist && remDist < 2048.f)
        {
            ChangeState_Boss(Monster_State::TRACE);
            float    fWidth(0.f);

            fWidth = m_pTarget->GetInfo()->fPosX - m_tInfo.fPosX;

            float    fRadian = acosf(fWidth / remDist);

            m_fAngle = fRadian * (180.f / PI);

            if (m_pTarget->GetInfo()->fPosY > m_tInfo.fPosY)
            {
                m_fAngle *= -1.f;
            }

            if (m_tPattern_CoolTime + 5000 < GetTickCount64())
            {
                switch (m_eCur_Pattern)
                {
                case Pattern_Step::RUSH:
                    m_eAttack_State = Attack_Step::CASTING;
                    m_eCur_Pattern = Pattern_Step::RUSH;
                    m_eNext_Pattern = Pattern_Step::BOMB;
                    ChangeState_Boss(Monster_State::ATTACK);
                    break;
                case Pattern_Step::BOMB:
                    m_eAttack_State = Attack_Step::CASTING;
                    m_eCur_Pattern = Pattern_Step::BOMB;
                    m_eNext_Pattern = Pattern_Step::RUSH;
                    ChangeState_Boss(Monster_State::ATTACK);
                    break;
                }
            }

        }
        else if (remDist <= 256.f)
        {
            float fDY = m_pTarget->GetInfo()->fPosY - m_tInfo.fPosY;

            if (fabsf(fDY) > 60.f)
            {
                ChangeState_Boss(Monster_State::TRACE);
                m_fAngle = (fDY > 0.f) ? -90.f : 90.f;
            }
            else if (m_tAttack_CoolTime + 1000 < GetTickCount64())
            {
                m_eAttack_State = Attack_Step::CASTING;
                m_eCur_Pattern = Pattern_Step::ATTACK;
                ChangeState_Boss(Monster_State::ATTACK);
            }
            else
            {
                ChangeState_Boss(Monster_State::IDLE);
            }
        }
    }
    switch (m_eState)
    {
    case Monster_State::TRACE:
        
        m_tInfo.fPosX += m_tStatus.fSpeed * cosf(m_fAngle * PI / 180.f);
        m_tInfo.fPosY -= m_tStatus.fSpeed * sinf(m_fAngle * PI / 180.f);
        m_eCur_Pattern = m_eNext_Pattern;
        break;

    case Monster_State::ATTACK:
        switch (m_eCur_Pattern)
        {
        case Pattern_Step::ATTACK:
            Pattern_Attack();
            break;

        case Pattern_Step::RUSH:
            Pattern_Rush();
            break;

        case Pattern_Step::BOMB:
            Pattern_Bomb();
            break;
        }
    }


    __super::Update_Rect();
    Update_HitBox();

    return NOEVENT;
}
void CBoss::LateUpdate()
{
    if (m_tStatus.fHP <= 0)
    {
        ChangeState_Boss(Monster_State::DEATH);
    }
    if (m_eState != Monster_State::ATTACK &&
        m_eState != Monster_State::HIT &&
        m_eState != Monster_State::DEATH)
    {
        ChangeDir();
    }
}

void CBoss::Render(HDC hDC)
{
    int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

    HDC hMemDC = CBmpManager::GetInstance()->FindImage(m_pFrameKey);

    if ((m_eAttack_State == Attack_Step::CASTING || m_eAttack_State == Attack_Step::ACT) && m_eState == Monster_State::ATTACK && m_eCur_Pattern == Pattern_Step::RUSH)
    {
        float fT(0.f);
        float fLength(0.f);
        POINT ptEnd{};

        if ((m_eAttack_State == Attack_Step::CASTING || m_eAttack_State == Attack_Step::ACT) && m_eState == Monster_State::ATTACK && m_eCur_Pattern == Pattern_Step::RUSH)
        {
            float fT(0.f);
            float fLength(0.f);
            POINT ptEnd{};

            if (m_eAttack_State == Attack_Step::CASTING)
            {
                fT = (m_tFrameInfo.iStart) / 24.f;
            }
            else if (m_eAttack_State == Attack_Step::ACT)
            {
                fT = (m_tFrameInfo.iStart + 12) / 24.f;
            }
            fLength = 400 * fT;

            ptEnd.x = m_tInfo.fPosX + cosf(m_fAngle * PI / 180.f) * fLength;
            ptEnd.y = m_tInfo.fPosY - sinf(m_fAngle * PI / 180.f) * fLength;

            int iX1 = (int)(m_tInfo.fPosX + iScrollX);
            int iY1 = (int)(m_tInfo.fPosY + iScrollY);
            int iX2 = (int)(ptEnd.x + iScrollX);
            int iY2 = (int)(ptEnd.y + iScrollY);

            float fDX = cosf(m_fAngle * PI / 180.f);
            float fDY = -sinf(m_fAngle * PI / 180.f);
            float fHalf = 100.f;

            POINT pt[4] =
            {
                { (long)(iX1 - fDY * fHalf), (long)(iY1 + fDX * fHalf) },
                { (long)(iX1 + fDY * fHalf), (long)(iY1 - fDX * fHalf) },
                { (long)(iX2 + fDY * fHalf), (long)(iY2 - fDX * fHalf) },
                { (long)(iX2 - fDY * fHalf), (long)(iY2 + fDX * fHalf) }
            };

            HBRUSH Brush = CreateHatchBrush(HS_BDIAGONAL, RGB(255, 0, 0));
            HBRUSH OldBrush = (HBRUSH)SelectObject(hDC, Brush);
            HPEN   OldPen = (HPEN)SelectObject(hDC, GetStockObject(NULL_PEN));
            int    OldBk = SetBkMode(hDC, TRANSPARENT);

            Polygon(hDC, pt, 4);

            SetBkMode(hDC, OldBk);
            SelectObject(hDC, OldPen);
            SelectObject(hDC, OldBrush);
            DeleteObject(Brush);
        }
    }

    GdiTransparentBlt(
            hDC,
            (int)(m_tRect.left + iScrollX),
            (int)(m_tRect.top + iScrollY),
            (int)m_tInfo.fScaleX,
            (int)m_tInfo.fScaleY,
            hMemDC,
            256 * m_tFrameInfo.iStart,
            256 * m_tFrameInfo.iMotion_Number,
            256,
            256,
            RGB(255, 0, 255)
    );


    if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
    {
        Show_HitBox(hDC, iScrollX, iScrollY);
        ShowAttackHitBox(hDC, iScrollX, iScrollY);
    }
}

void CBoss::Release()
{}

void CBoss::ChangeDir()
{
    if (m_pTarget == nullptr)
    {
        return;
    }

    if (m_pTarget->GetInfo()->fPosX > m_tInfo.fPosX)
    {
        m_pFrameKey = L"Boss_Right";
        m_eDir = Direction::RIGHT;
    }
    else
    {
        m_pFrameKey = L"Boss_Left";
        m_eDir = Direction::LEFT;
    }

}

void CBoss::ChangeState_Boss(Monster_State eState)
{
    if (m_eState == eState)
    {
        return;
    }

    m_eState = eState;

    switch (m_eState)
    {
    case Monster_State::IDLE:
        m_tFrameInfo.iStart = 0;
        m_tFrameInfo.iMotion_Number = 0;
        m_tFrameInfo.dwMotion_Speed = 25;
        break;

    case Monster_State::TRACE:
        m_tFrameInfo.iStart = 0;
        m_tFrameInfo.iMotion_Number = 1;
        m_tFrameInfo.dwMotion_Speed = 50;
        break;

    case Monster_State::ATTACK:
        switch (m_eCur_Pattern)
        {
        case Pattern_Step::ATTACK:
            switch (m_eAttack_State)
            {
            case Attack_Step::CASTING:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 2;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;
            case Attack_Step::ACT:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 3;
                m_tFrameInfo.dwMotion_Speed = 0;
                break;
            case Attack_Step::FINISH:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 4;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;
            }
            break;



        case Pattern_Step::BOMB:
            switch (m_eAttack_State)
            {
            case Attack_Step::CASTING:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 5;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;
            case Attack_Step::ACT:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 6;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;
            case Attack_Step::FINISH:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 7;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;
            }
            break;



        case Pattern_Step::RUSH:
            switch (m_eAttack_State)
            {
            case Attack_Step::CASTING:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 8;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;
            case Attack_Step::ACT:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 9;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;
            case Attack_Step::FINISH:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 10;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;
            }
            break;
        }
        break;

    case Monster_State::HIT:
        m_tFrameInfo.iStart = 0;
        m_tFrameInfo.iMotion_Number = 11;
        m_tFrameInfo.dwMotion_Speed = 25;
        break;

    case Monster_State::DEATH:
        m_tFrameInfo.iStart = 0;
        m_tFrameInfo.iMotion_Number = 11;
        m_tFrameInfo.dwMotion_Speed = 100;
        break;
    }
    m_tFrameInfo.dwTime = GetTickCount64();
    m_tFrameInfo.iEnd = 11;
    m_bMotionEnd = false;
}

void CBoss::Pattern_Attack()
{
    if (m_bMotionEnd)
    {
        switch (m_eAttack_State)
        {
        case Attack_Step::CASTING:
            m_eAttack_State = Attack_Step::ACT;
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 3;
            m_tFrameInfo.dwTime = GetTickCount64();
            m_bMotionEnd = false;
            break;
        case Attack_Step::ACT:
            CSoundManager::GetInstance()->StopSound(SOUND_MONSTER_EFFECT);
            CSoundManager::GetInstance()->PlaySound(L"Boss_Attack.wav", SOUND_MONSTER_EFFECT, 0.1f);
            m_eAttack_State = Attack_Step::FINISH;
            m_tFrameInfo.iMotion_Number = 4;
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.dwTime = GetTickCount64();
            m_bMotionEnd = false;
            break;
        case Attack_Step::FINISH:
            m_tAttack_CoolTime = GetTickCount64();
            m_eAttack_State = Attack_Step::ATTACK_END;
            ChangeState_Boss(Monster_State::IDLE);
            break;
        }
    }
}
void CBoss::Pattern_Rush()
{
    if (m_eAttack_State == Attack_Step::FINISH)
    {
        m_tInfo.fPosX += 30.f * cosf(m_fAngle * PI / 180.f);
        m_tInfo.fPosY -= 30.f * sinf(m_fAngle * PI / 180.f);
    }
    if (m_bMotionEnd)
    {
        switch (m_eAttack_State)
        {
        case Attack_Step::CASTING:
            CSoundManager::GetInstance()->StopSound(SOUND_MONSTER_EFFECT);
            CSoundManager::GetInstance()->PlaySound(L"Boss_Casting.wav", SOUND_MONSTER_EFFECT, 0.1f);
            m_eAttack_State = Attack_Step::ACT;
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 9;
            m_tFrameInfo.dwTime = GetTickCount64();
            m_bMotionEnd = false;
            break;
        case Attack_Step::ACT:
            CSoundManager::GetInstance()->StopSound(SOUND_MONSTER_EFFECT);
            CSoundManager::GetInstance()->PlaySound(L"Boss_Rush.wav", SOUND_MONSTER_EFFECT, 0.05f);
            m_eAttack_State = Attack_Step::FINISH;
            m_tFrameInfo.iMotion_Number = 10;
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.dwTime = GetTickCount64();
            m_bMotionEnd = false;
            break;
        case Attack_Step::FINISH:
            m_tPattern_CoolTime = GetTickCount64();
            m_tAttack_CoolTime = GetTickCount64();
            m_eAttack_State = Attack_Step::ATTACK_END;
            ChangeState_Boss(Monster_State::IDLE);
            break;
        }
    }
}
void CBoss::Pattern_Bomb()
{
    if (m_bMotionEnd)
    {
        switch (m_eAttack_State)
        {
        case Attack_Step::CASTING:
            m_eAttack_State = Attack_Step::ACT;
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 6;
            m_tFrameInfo.dwTime = GetTickCount64();
            m_bMotionEnd = false;
            break;
        case Attack_Step::ACT:
            CSoundManager::GetInstance()->PlaySound(L"Monster_Attack.wav", SOUND_MONSTER_EFFECT, 0.1f);
            m_eAttack_State = Attack_Step::FINISH;
            m_tFrameInfo.iMotion_Number = 7;
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.dwTime = GetTickCount64();
            m_bMotionEnd = false;
            break;
        case Attack_Step::FINISH:
            ++m_iThrowCount;
            CObjectManager::GetInstance()->Add_Object(OBJECT_BOMB, CAbstractFactory<CBomb>::Create_Object(m_pTarget->GetInfo()->fPosX, m_pTarget->GetInfo()->fPosY));
            if (m_iThrowCount == 4)
            {
                m_tPattern_CoolTime = GetTickCount64();
                m_tAttack_CoolTime = GetTickCount64();
                m_iThrowCount = 0;
                m_eAttack_State = Attack_Step::ATTACK_END;
                ChangeState_Boss(Monster_State::IDLE);
            }
            else
            {
                m_eAttack_State = Attack_Step::CASTING;
            }
            break;
        }
    }
}
void CBoss::Update_HitBox()
{
    m_tHitBox.left = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 4.f));
    m_tHitBox.top = (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 4.f));
    m_tHitBox.right = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 4.f));
    m_tHitBox.bottom = (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 4.f));

    if (IsAttack_Boss())
    {
        m_tAttackHitBox = m_tHitBox;
        switch (m_eCur_Pattern)
        {
        case Pattern_Step::ATTACK:
        {
            const long lRange = 150;
            const long lWide = 30;

            switch (m_eDir)
            {
            case Direction::FRONT:
                m_tAttackHitBox.bottom = m_tHitBox.bottom + lRange;
                m_tAttackHitBox.top = m_tHitBox.bottom;
                m_tAttackHitBox.left = m_tHitBox.left - lWide;
                m_tAttackHitBox.right = m_tHitBox.right + lWide;
                break;
            case Direction::BACK:
                m_tAttackHitBox.top = m_tHitBox.top - lRange;
                m_tAttackHitBox.bottom = m_tHitBox.top;
                m_tAttackHitBox.left = m_tHitBox.left - lWide;
                m_tAttackHitBox.right = m_tHitBox.right + lWide;
                break;
            case Direction::LEFT:
                m_tAttackHitBox.left = m_tHitBox.left - lRange;
                m_tAttackHitBox.right = m_tHitBox.left;
                m_tAttackHitBox.top = m_tHitBox.top - lWide;
                m_tAttackHitBox.bottom = m_tHitBox.bottom + lWide;
                break;
            case Direction::RIGHT:
                m_tAttackHitBox.right = m_tHitBox.right + lRange;
                m_tAttackHitBox.left = m_tHitBox.right;
                m_tAttackHitBox.top = m_tHitBox.top - lWide;
                m_tAttackHitBox.bottom = m_tHitBox.bottom + lWide;
                break;
            }
            break;
        }

        case Pattern_Step::RUSH:
            break;

        case Pattern_Step::BOMB:
            m_tAttackHitBox = { 0,0,0,0 };
            break;
        }
    }
    else
    {
        m_tAttackHitBox = { 0,0,0,0 };

    }
}
