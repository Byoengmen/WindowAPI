#include "pch.h"
#include "CPlayer.h"
#include "CInGame.h"
#include "CKeyManager.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CInteractable_Object.h"
#include "CSoundManager.h"
#include "CSceneManager.h"
#include "CUIManager.h"
#include "CHp_Bar.h"
#include "CAbstractFactory.h"
#include "CInventory.h"
#include "CObjectManager.h"
#include "CArrow.h"

CPlayer::CPlayer() :    m_ePreState(Player_State::STATE_END), m_eCurState(Player_State::IDLE),
                        m_eCurAttackState(AttackState::ATTACK_1), m_bCombo(false),
                        m_eCostume(Costume::BASIC), m_eDir(Direction::FRONT),
                        m_bAction(false), m_eAction(ACT_END),
                        m_pTarget_Interactable_Object(nullptr), m_tHitTime(0), m_bHit(false), m_bShowInventory(false), m_bKeyLock(false),
                        m_eWeapon(Weapon::SWORD), m_tChargeStart(0), m_fAimDX(0.f), m_fAimDY(1.f)

{ 
    ZeroMemory(&m_tStatus, sizeof(STAT)); 
    ZeroMemory(&m_tAttackHitBox, sizeof(RECT));
    ZeroMemory(&m_tInteractedRect, sizeof(RECT));
    ZeroMemory(&m_iItem, sizeof(m_iItem));
}

CPlayer::~CPlayer()     { Release(); }

void CPlayer::Initialize()
{
    // 이미지 읽어오기.
    // 플레이어 리소스 128 x 128 사이즈 / 동작당 12프레임
    /*
        0. IDLE
        1. WALK
        2. RUN
        3. ATTACK_1
        4. ATTACK_2
        5. ATTACK_3
        6. DEAD     (후면은 없음)
    */
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Interact.bmp", L"Interact");

    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Knight/Sword/Knight_Back_Sword.bmp",               L"Player_Up");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Knight/Sword/Knight_Front_Sword.bmp",              L"Player_Down");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Knight/Sword/Knight_Left_Side_Sword.bmp",          L"Player_Left");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Knight/Sword/Knight_Right_Side_Sword.bmp",         L"Player_Right");

    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Cat/Sword/Cat_Knight_Back_Sword.bmp",              L"Cat_Player_Up");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Cat/Sword/Cat_Knight_Front_Sword.bmp",             L"Cat_Player_Down");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Cat/Sword/Cat_Knight_Left_Side_Sword.bmp",         L"Cat_Player_Left");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Cat/Sword/Cat_Knight_Right_Side_Sword.bmp",        L"Cat_Player_Right");

    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Knight/Bow/Knight_Back_Bow.bmp",                   L"Bow_Player_Up");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Knight/Bow/Knight_Front_Bow.bmp",                  L"Bow_Player_Down");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Knight/Bow/Knight_Left_Bow.bmp",                   L"Bow_Player_Left");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Knight/Bow/Knight_Right_Bow.bmp",                  L"Bow_Player_Right");

    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Cat/Bow/Cat_Knight_Back_Bow.bmp",             L"Cat_Bow_Player_Up");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Cat/Bow/Cat_Knight_Front_Bow.bmp",            L"Cat_Bow_Player_Down");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Cat/Bow/Cat_Knight_Left_Bow.bmp",             L"Cat_Bow_Player_Left");
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Player/Cat/Bow/Cat_Knight_Right_Bow.bmp",            L"Cat_Bow_Player_Right");

    m_tInfo.fPosX               =   SCREEN_MAX_X / 2;
    m_tInfo.fPosY               =   SCREEN_MAX_Y / 2;
    m_tInfo.fScaleX             =   256.f;
    m_tInfo.fScaleY             =   256.f;


    m_tStatus.fAtk              =   30.f;
    m_tStatus.fHP               =   100.f;
    m_tStatus.fMaxHP            =   m_tStatus.fHP;
    m_tStatus.fSpeed            =   m_FWALKSPEED;

    m_eDir                      =   Direction::FRONT;
    m_eCurState                 =   Player_State::IDLE;
    m_eCurAttackState           =   AttackState::ATTACK_1;
    m_pFrameKey                 =   L"Player_Down";

    m_tFrameInfo.dwTime         =   GetTickCount64();
    m_tFrameInfo.iMotion_Number =   0;
    m_tFrameInfo.iStart         =   0;
    m_tFrameInfo.iEnd           =   11;


    m_eRenderID                 =   RENDER_OBJECT;

    CScrollManager::GetInstance()->Initialize((WINCX / 2) - m_tInfo.fPosX, (WINCY / 2) - m_tInfo.fPosY);

}

int CPlayer::Update()
{
    if (m_bDead)
    {
        return DEAD;
    }
    __super::Move_Frame();
    Hit();

    if (m_eCurState == Player_State::DEATH)
    {
        if (m_bMotionEnd)
        {
            CSceneManager::GetInstance()->RequestSceneChange(SCENE_OVER);
            return DEAD;
        }
        return NOEVENT;
    }

    if (m_bHit)
    {
        m_eCurState = Player_State::HIT;
    }

    __super::Update_Rect();
    Update_HitBox();

    return NOEVENT;
}
void CPlayer::LateUpdate()
{
    if (m_eCurState == Player_State::DEATH)
    {
        return;
    }
    if (m_tStatus.fHP <= 0)
    {
        m_eCurState = Player_State::DEATH;
    }

    if (!m_bHit && m_eCurState == Player_State::HIT)
    {
        m_eCurState = Player_State::IDLE;
    }

    if (m_eCurState != Player_State::HIT &&
        m_eCurState != Player_State::DEATH &&
        m_bKeyLock == false)
    {
        InputKey();
    }
    Update_FrameKey();
    Offset();
    MotionChange();
    Update_HitBox();
}

void CPlayer::Render(HDC hDC)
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
        RGB(255,0,255)
    );
    if (m_bAction)
    {
        HDC hInterDC = CBmpManager::GetInstance()->FindImage(L"Interact");
        GdiTransparentBlt(
            hDC,
            (int)(m_tRect.left + iScrollX + 100),
            (int)(m_tRect.top + iScrollY),
            64,
            64,
            hInterDC,
            64 * m_eAction,
            0,
            64,
            64,
            RGB(255, 0, 255)
        );
        
    }

    if (m_bShowInventory)
    {
        // 인벤토리 UI 출력
    }

    
    if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
    {
        Show_HitBox(hDC, iScrollX, iScrollY);
        ShowAttackHitBox(hDC, iScrollX, iScrollY);
        ShowInteractedRect(hDC, iScrollX, iScrollY);
    }
}

void CPlayer::Release()
{}

void CPlayer::InputKey()
{
    m_ePreState = m_eCurState;
    if (m_eCurState == Player_State::ATTACK)
    {
        Attack();
        return;
    }

    if (m_eCurState == Player_State::BOW_DRAW ||
        m_eCurState == Player_State::BOW_HOLD ||
        m_eCurState == Player_State::BOW_SHOOT)
    {
        Bow_Attack();
        return;
    }

    if (CKeyManager::GetInstance()->KeyDown('E') && m_bAction && m_pTarget_Interactable_Object != nullptr)
    {
        m_pTarget_Interactable_Object->Interact(m_eDir);
    }

    if (m_eWeapon == Weapon::BOW && CKeyManager::GetInstance()->KeyDown('A'))
    {
        m_eCurState = Player_State::BOW_DRAW;
        m_tChargeStart = GetTickCount64();

        CSoundManager::GetInstance()->StopSound(SOUND_PLAYER_EFFECT);
        CSoundManager::GetInstance()->PlaySound(L"Bow_Charge.wav", SOUND_PLAYER_EFFECT, 0.1f);
        return;
    }

    if (CKeyManager::GetInstance()->KeyPressing(VK_UP))
    {
        m_eDir = Direction::BACK;
        if (CKeyManager::GetInstance()->KeyPressing(VK_SHIFT))
        {
            m_eCurState = Player_State::RUN;
        }
        else
        {
            m_eCurState = Player_State::WALK;
        }
        switch (m_eCostume)
        {
        case Costume::BASIC:
            m_pFrameKey = L"Player_Up";
            break;
        case Costume::CAT:
            m_pFrameKey = L"Cat_Player_Up";
            break;
        }
        m_tInfo.fPosY -= m_tStatus.fSpeed;
    }
    else if (CKeyManager::GetInstance()->KeyPressing(VK_DOWN))
    {
        m_eDir = Direction::FRONT;
        if (CKeyManager::GetInstance()->KeyPressing(VK_SHIFT))
        {
            m_eCurState = Player_State::RUN;
        }
        else
        {
            m_eCurState = Player_State::WALK;
        }
        switch (m_eCostume)
        {
        case Costume::BASIC:
            m_pFrameKey = L"Player_Down";

            break;
        case Costume::CAT:
            m_pFrameKey = L"Cat_Player_Down";
            break;
        }
        m_tInfo.fPosY += m_tStatus.fSpeed;
    }
    else if (CKeyManager::GetInstance()->KeyPressing(VK_LEFT))
    {
        m_eDir = Direction::LEFT;
        if (CKeyManager::GetInstance()->KeyPressing(VK_SHIFT))
        {
            m_eCurState = Player_State::RUN;
        }
        else
        {
            m_eCurState = Player_State::WALK;
        }
        switch (m_eCostume)
        {
        case Costume::BASIC:
            m_pFrameKey = L"Player_Left";
            break;
        case Costume::CAT:
            m_pFrameKey = L"Cat_Player_Left";
            break;
        }
        m_tInfo.fPosX -= m_tStatus.fSpeed;
    }
    else if (CKeyManager::GetInstance()->KeyPressing(VK_RIGHT))
    {
        m_eDir = Direction::RIGHT;
        if (CKeyManager::GetInstance()->KeyPressing(VK_SHIFT))
        {
            m_eCurState = Player_State::RUN;
        }
        else
        {
            m_eCurState = Player_State::WALK;
        }
        switch (m_eCostume)
        {
        case Costume::BASIC:
            m_pFrameKey = L"Player_Right";
            break;
        case Costume::CAT:
            m_pFrameKey = L"Cat_Player_Right";
            break;
        }
        m_tInfo.fPosX += m_tStatus.fSpeed;
    }
    else if (CKeyManager::GetInstance()->KeyDown('A'))
    {
        CSoundManager::GetInstance()->StopSound(SOUND_PLAYER_EFFECT);
        CEffect* pFX = nullptr;
        int iOffsetX(0), iOffsetY(0);
        switch (m_eDir)
        {
        case Direction::FRONT:
            iOffsetY = 150;
            break;

        case Direction::BACK:
            iOffsetY = -150;
            break;

        case Direction::LEFT:
            iOffsetX = -110;
            break;

        case Direction::RIGHT:
            iOffsetX = 110;
            break;
        }
        switch (m_eCurAttackState)
        {
        case AttackState::ATTACK_1:
            CSoundManager::GetInstance()->PlaySound(L"Player_Sword_Attack_1.wav", SOUND_PLAYER_EFFECT, 0.1f);
            pFX = CAbstractFactory<CEffect>::Create_FX(FX_SLASH_1,m_tInfo.fPosX + iOffsetX, m_tInfo.fPosY + iOffsetY);
            pFX->SetDir(m_eDir);
            CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT,pFX);
            break;

        case AttackState::ATTACK_2:
            CSoundManager::GetInstance()->PlaySound(L"Player_Sword_Attack_2.wav", SOUND_PLAYER_EFFECT, 0.1f);
            pFX = CAbstractFactory<CEffect>::Create_FX(FX_SLASH_2, m_tInfo.fPosX + iOffsetX, m_tInfo.fPosY + iOffsetY);
            pFX->SetDir(m_eDir);
            CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pFX);
            break;

        case AttackState::ATTACK_3:
            CSoundManager::GetInstance()->PlaySound(L"Player_Sword_Attack_3.wav", SOUND_PLAYER_EFFECT, 0.1f);
            pFX = CAbstractFactory<CEffect>::Create_FX(FX_THRUST, m_tInfo.fPosX + iOffsetX, m_tInfo.fPosY + iOffsetY);
            pFX->SetDir(m_eDir);
            CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pFX);
            break;
        }
        m_eCurState = Player_State::ATTACK;
    }
    else if (CKeyManager::GetInstance()->KeyDown('C'))
    {
        CSoundManager::GetInstance()->StopSound(SOUND_ITEM);
        CSoundManager::GetInstance()->PlaySound(L"Costume_Change.wav", SOUND_ITEM, 0.1f);

        switch (m_eCostume)
        {
        case Costume::BASIC:
            m_eCostume = Costume::CAT;
            break;
        case Costume::CAT:
            m_eCostume = Costume::BASIC;
            break;
        }

    }
    else if (CKeyManager::GetInstance()->KeyDown('I'))
    {
        if (m_bShowInventory)
        {
            m_bShowInventory = false;
        }
        else
        {
            m_bShowInventory = true;
        }
    }
    else
    {
        m_eCurState = Player_State::IDLE;
    }
}

void CPlayer::Offset()
{
    int     iOffsetminX     =   (int)(WINCX / 2.f - 100);
    int     iOffsetmaxX     =   (int)(WINCX / 2.f + 100);
    int     iOffsetminY     =   (int)(WINCY / 2.f - 100);
    int     iOffsetmaxY     =   (int)(WINCY / 2.f + 100);

    int iScrollX    =   (int)CScrollManager::GetInstance()->GetScrollX();
    int iScrollY    =   (int)CScrollManager::GetInstance()->GetScrollY();

    if (iOffsetminX > m_tInfo.fPosX + iScrollX)
    {
        CScrollManager::GetInstance()->SetScrollX(m_tStatus.fSpeed);
    }

    if (iOffsetmaxX < m_tInfo.fPosX + iScrollX)
    {
        CScrollManager::GetInstance()->SetScrollX(-m_tStatus.fSpeed);
    }

    if (iOffsetminY > m_tInfo.fPosY + iScrollY)
    {
        CScrollManager::GetInstance()->SetScrollY(m_tStatus.fSpeed);
    }

    if (iOffsetmaxY < m_tInfo.fPosY + iScrollY)
    {
        CScrollManager::GetInstance()->SetScrollY(-m_tStatus.fSpeed);
    }
}

void CPlayer::MotionChange()
{
    if (m_eCurState != m_ePreState)
    {
        CSoundManager::GetInstance()->StopSound(SOUND_PLAYER_MOVE);

        switch (m_eCurState)
        {
        case Player_State::IDLE:
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 0;
            m_tFrameInfo.dwMotion_Speed = 25;
            break;
        case Player_State::WALK:
            CSoundManager::GetInstance()->PlayLoopSound(L"Player_Walk.wav", SOUND_PLAYER_MOVE, 0.1f);
            m_tStatus.fSpeed = m_FWALKSPEED;
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 1;
            m_tFrameInfo.dwMotion_Speed = 25;
            break;
        case Player_State::RUN:
            CSoundManager::GetInstance()->PlayLoopSound(L"Player_Run.wav", SOUND_PLAYER_MOVE, 0.1f);
            m_tStatus.fSpeed = m_FRUNSPEED;
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 2;
            m_tFrameInfo.dwMotion_Speed = 25;
            break;
        case Player_State::ATTACK:
            switch (m_eCurAttackState)
            {
            case AttackState::ATTACK_1:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 3;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;

            case AttackState::ATTACK_2:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 4;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;

            case AttackState::ATTACK_3:
                m_tFrameInfo.iStart = 0;
                m_tFrameInfo.iMotion_Number = 5;
                m_tFrameInfo.dwMotion_Speed = 25;
                break;
            }
            m_tFrameInfo.dwTime = GetTickCount64();
            break;

        case Player_State::HIT:
            CSoundManager::GetInstance()->StopSound(SOUND_PLAYER_EFFECT);
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 6;
            m_tFrameInfo.dwMotion_Speed = 0;
            break;

        case Player_State::BOW_DRAW:
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 3;
            m_tFrameInfo.dwMotion_Speed = 30;
            m_tFrameInfo.dwTime = GetTickCount64();
            break;

        case Player_State::BOW_HOLD:
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 4;
            m_tFrameInfo.dwMotion_Speed = 50;
            m_tFrameInfo.dwTime = GetTickCount64();
            break;

        case Player_State::BOW_SHOOT:
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 5;
            m_tFrameInfo.dwMotion_Speed = 25;
            m_tFrameInfo.dwTime = GetTickCount64();
            break;

        case Player_State::DEATH:
            m_tFrameInfo.iStart = 0;
            m_tFrameInfo.iMotion_Number = 7;
            m_tFrameInfo.dwMotion_Speed = 100;
            break;
        }
        m_bMotionEnd = false;
    }
}

void CPlayer::Attack()
{
    if (CKeyManager::GetInstance()->KeyDown('A'))   // 공격 도중 공격키 재입력 시 플래그 활성
    {
        m_bCombo = true;
    }
    if (m_bMotionEnd && m_bCombo)   // 모션 끝나면서 플래그 켜지면 공격상태 변경
    {
        switch (m_eCurAttackState)
        {
        case AttackState::ATTACK_1:
            m_eCurAttackState = AttackState::ATTACK_2;
            break;

        case AttackState::ATTACK_2:
            m_eCurAttackState = AttackState::ATTACK_3;
            break;

        case AttackState::ATTACK_3:
            m_eCurAttackState = AttackState::ATTACK_1;
            m_eCurState = Player_State::IDLE;  // 콤보 끝 
            break;
        }
        
        m_bCombo = false;
    }
    else if (m_bMotionEnd)      // 연격 X, 모션만 끝났으면 다시 IDLE로.
    {
        m_eCurState = Player_State::IDLE;
        m_bCombo = false;
        m_bMotionEnd = false;
    }
}

void CPlayer::Hit()
{
    if (m_tHitTime + 500 < GetTickCount64())
    {
        m_bHit = false;
    }
}

void CPlayer::ShowAttackHitBox(HDC hDC, int iScrollX, int iScrollY)
{
    auto hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));

    auto Old_Pen = SelectObject(hDC, hPen);

    MoveToEx(hDC,   m_tAttackHitBox.left + iScrollX,  m_tAttackHitBox.top    + iScrollY, NULL);
    LineTo(hDC,     m_tAttackHitBox.left + iScrollX,  m_tAttackHitBox.bottom + iScrollY);
    LineTo(hDC,     m_tAttackHitBox.right+ iScrollX,  m_tAttackHitBox.bottom + iScrollY);
    LineTo(hDC,     m_tAttackHitBox.right+ iScrollX,  m_tAttackHitBox.top    + iScrollY);
    LineTo(hDC,     m_tAttackHitBox.left + iScrollX,  m_tAttackHitBox.top    + iScrollY);
    LineTo(hDC,     m_tAttackHitBox.right+ iScrollX,  m_tAttackHitBox.bottom + iScrollY);

    SelectObject(hDC, Old_Pen);
    DeleteObject(hPen);
}

void CPlayer::ShowInteractedRect(HDC hDC, int iScrollX, int iScrollY)
{
    auto hPen = CreatePen(PS_SOLID, 2, RGB(0, 255, 255));

    auto Old_Pen = SelectObject(hDC, hPen);

    MoveToEx(hDC,   m_tInteractedRect.left + iScrollX,  m_tInteractedRect.top    + iScrollY, NULL);
    LineTo(hDC,     m_tInteractedRect.left + iScrollX,  m_tInteractedRect.bottom + iScrollY);
    LineTo(hDC,     m_tInteractedRect.right+ iScrollX,  m_tInteractedRect.bottom + iScrollY);
    LineTo(hDC,     m_tInteractedRect.right+ iScrollX,  m_tInteractedRect.top    + iScrollY);
    LineTo(hDC,     m_tInteractedRect.left + iScrollX,  m_tInteractedRect.top    + iScrollY);
    LineTo(hDC,     m_tInteractedRect.right+ iScrollX,  m_tInteractedRect.bottom + iScrollY);

    SelectObject(hDC, Old_Pen);
    DeleteObject(hPen);
}

void CPlayer::Bow_Attack()
{
    Aim();

    switch (m_eCurState)
    {
    case Player_State::BOW_DRAW:
        if (!CKeyManager::GetInstance()->KeyPressing('A'))
        {
            Fire_Arrow();
            m_eCurState = Player_State::BOW_SHOOT;
        }
        else if (m_bMotionEnd)
        {
            m_eCurState = Player_State::BOW_HOLD;
        }
        break;

    case Player_State::BOW_HOLD:
        if (!CKeyManager::GetInstance()->KeyPressing('A'))
        {
            Fire_Arrow();
            m_eCurState = Player_State::BOW_SHOOT;
        }
        break;

    case Player_State::BOW_SHOOT:
        if (m_bMotionEnd)
        {
            m_eCurState = Player_State::IDLE;
        }
        break;
    }
}


void CPlayer::Fire_Arrow()
{
    CSoundManager::GetInstance()->StopSound(SOUND_PLAYER_EFFECT);
    CSoundManager::GetInstance()->PlaySound(L"Bow_Shoot.wav", SOUND_PLAYER_EFFECT, 0.1f);

    bool  bStrong = (GetTickCount64() - m_tChargeStart) >= m_tChargeTime;
    float fDamage = m_tStatus.fAtk * (bStrong ? 2.f : 1.f);

    CArrow* pArrow = static_cast<CArrow*>(CAbstractFactory<CArrow>::Create_Object(
        m_tInfo.fPosX + m_fAimDX * 40.f,
        m_tInfo.fPosY + m_fAimDY * 40.f));

    pArrow->Launch(m_fAimDX, m_fAimDY, fDamage, bStrong);
    CObjectManager::GetInstance()->Add_Object(OBJECT_ARROW, pArrow);
}

bool CPlayer::Aim()
{
    int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
    int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

    Object_ID   eList[2] = { OBJECT_MONSTER, OBJECT_BOSS };
    bool        bFound = false;
    float       fMinDist = 1e30f;
    float       fTX = 0.f, fTY = 0.f;

    for (Object_ID eID : eList)
    {
        for (auto& pObj : CObjectManager::GetInstance()->GetList()[eID])
        {
            if (static_cast<CMonster*>(pObj)->GetStatus().fHP <= 0.f)
            {
                continue;
            }

            RECT* pRc = pObj->GetHitBox();
            float fCX = (pRc->left + pRc->right) / 2.f;
            float fCY = (pRc->top + pRc->bottom) / 2.f;

          
            float fSX = fCX + iScrollX;
            float fSY = fCY + iScrollY;
            if (fSX < 0.f || fSX > WINCX || fSY < 0.f || fSY > WINCY)
            {
                continue;
            }

            float fDX = fCX - m_tInfo.fPosX;
            float fDY = fCY - m_tInfo.fPosY;
            float fDist = fDX * fDX + fDY * fDY;

            if (fDist < fMinDist)
            {
                fMinDist = fDist;
                fTX = fDX;
                fTY = fDY;
                bFound = true;
            }
        }
    }

    if (bFound)
    {
        float fLen = sqrtf(fTX * fTX + fTY * fTY);
        if (fLen > 0.001f)
        {
            m_fAimDX = fTX / fLen;
            m_fAimDY = fTY / fLen;

            if (fabsf(fTX) > fabsf(fTY))
            {
                m_eDir = (fTX > 0.f) ? Direction::RIGHT : Direction::LEFT;
            }
            else
            {
                m_eDir = (fTY > 0.f) ? Direction::FRONT : Direction::BACK;
            }
            return true;
        }
    }

    switch (m_eDir)
    {
    case Direction::FRONT:  m_fAimDX = 0.f;  m_fAimDY = 1.f;  break;
    case Direction::BACK:   m_fAimDX = 0.f;  m_fAimDY = -1.f; break;
    case Direction::LEFT:   m_fAimDX = -1.f; m_fAimDY = 0.f;  break;
    case Direction::RIGHT:  m_fAimDX = 1.f;  m_fAimDY = 0.f;  break;
    }
    return false;
}


void CPlayer::Update_FrameKey()
{
    static const TCHAR* const pKey[2][2][4] =
    {
        {   
            { L"Player_Down", L"Player_Up", L"Player_Left", L"Player_Right" },
            { L"Bow_Player_Down", L"Bow_Player_Up", L"Bow_Player_Left", L"Bow_Player_Right" }
        },
        {   
            { L"Cat_Player_Down", L"Cat_Player_Up", L"Cat_Player_Left", L"Cat_Player_Right" },
            { L"Cat_Bow_Player_Down", L"Cat_Bow_Player_Up", L"Cat_Bow_Player_Left", L"Cat_Bow_Player_Right" }
        }
    };

    int  iCostume = (m_eCostume == Costume::CAT) ? 1 : 0;

   
    bool bBow = (m_eWeapon == Weapon::BOW) &&
        m_eCurState != Player_State::HIT &&
        m_eCurState != Player_State::DEATH;

    m_pFrameKey = pKey[iCostume][bBow ? 1 : 0][(int)m_eDir];
}

void CPlayer::SetDamage(float fAttack)
{
    if (!m_bHit)
    { 
        CEffect* pFX = CAbstractFactory<CEffect>::Create_FX(FX_DAMAGE, m_tInfo.fPosX, (m_tInfo.fPosY - m_tInfo.fScaleY / 4));
        pFX->SetDamage((int)fAttack);
        CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pFX);
        m_tStatus.fHP -= fAttack;
        m_bHit = true;
        m_tHitTime = GetTickCount64();
    }
}

void CPlayer::SetAction(bool bAction, int iAction, CInteractable_Object* pTarget)
{
    
    m_bAction = bAction;
    m_eAction = (ActionType)iAction;
    m_pTarget_Interactable_Object = pTarget;

}

void CPlayer::Add_Item(Item_ID eID)
{
    if (eID >= ITEM_END)
    {
        return;
    }
    ++m_iItem[eID];
}

bool CPlayer::Has_Item(Item_ID eID)
{
    if (eID >= ITEM_END)
    {
        return false;
    }
    if (m_iItem[eID] == 0)
    {
        return false;
    }
    return true;
}

bool CPlayer::Equip_Weapon(Item_ID eID)
{
    Weapon eNew = (eID == ITEM_BOW) ? Weapon::BOW : Weapon::SWORD;

    if (eNew == m_eWeapon)
    {
        return false;
    }

    Item_ID eDrop = (m_eWeapon == Weapon::SWORD) ? ITEM_SWORD : ITEM_BOW;

    CItem* pDrop = CAbstractFactory<CItem>::Create_Item(m_tInfo.fPosX, m_tInfo.fPosY, eDrop);
    pDrop->SetPickupLock(true);
    pDrop->Update_HitBox();
    CObjectManager::GetInstance()->Add_Object(OBJECT_ITEM, pDrop);

    m_eWeapon = eNew;

    m_eCurState = Player_State::IDLE;
    m_eCurAttackState = AttackState::ATTACK_1;
    m_bCombo = false;
    m_tFrameInfo.iStart = 0;
    m_tFrameInfo.iMotion_Number = 0;
    m_tFrameInfo.dwMotion_Speed = 25;
    m_bMotionEnd = false;

    return true;
}

void CPlayer::Update_HitBox()
{
    m_tHitBox.left      = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 10.f));
    m_tHitBox.top       = (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 10.f));
    m_tHitBox.right     = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 10.f));
    m_tHitBox.bottom    = (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 10.f));

    m_tInteractedRect = m_tHitBox;

    if (m_eCurState == Player_State::ATTACK)
{
    const long lRange = 160;
    const long lWide  = 40;

    m_tAttackHitBox = m_tHitBox;
    switch (m_eDir)
    {
        case Direction::FRONT:
            m_tAttackHitBox.bottom  =   m_tHitBox.bottom + lRange;
            m_tAttackHitBox.top     =   m_tHitBox.bottom;
            m_tAttackHitBox.left    =   m_tHitBox.left   - lWide;
            m_tAttackHitBox.right   =   m_tHitBox.right  + lWide;
            break;
        case Direction::BACK:
            m_tAttackHitBox.top     =   m_tHitBox.top - lRange;
            m_tAttackHitBox.bottom  =   m_tHitBox.top;
            m_tAttackHitBox.left    =   m_tHitBox.left   - lWide;
            m_tAttackHitBox.right   =   m_tHitBox.right  + lWide;
            break;
        case Direction::LEFT:
            m_tAttackHitBox.top     =   m_tHitBox.top    - lWide;
            m_tAttackHitBox.bottom  =   m_tHitBox.bottom + lWide;
            m_tAttackHitBox.left    =   m_tHitBox.left - lRange;
            m_tAttackHitBox.right   =   m_tHitBox.left;
            break;
        case Direction::RIGHT:
            m_tAttackHitBox.top     =   m_tHitBox.top    - lWide;
            m_tAttackHitBox.bottom  =   m_tHitBox.bottom + lWide;
            m_tAttackHitBox.right   =   m_tHitBox.right + lRange;
            m_tAttackHitBox.left    =   m_tHitBox.right;
            break;
        }
    }
    else
    {
        m_tAttackHitBox  = {0,0,0,0};

    }

    switch (m_eDir)
    {
    case Direction::FRONT:
        m_tInteractedRect.top     = m_tHitBox.bottom - 4;
        m_tInteractedRect.bottom  = m_tHitBox.bottom + 16;
        break;                                                                
    case Direction::BACK:                                                     
        m_tInteractedRect.top     = m_tHitBox.top - 16;
        m_tInteractedRect.bottom  = m_tHitBox.top + 4;
        break;                                                                
    case Direction::LEFT:                                                     
        m_tInteractedRect.left    = m_tHitBox.left - 16;
        m_tInteractedRect.right   = m_tHitBox.left + 4;
        break;                                                               
    case Direction::RIGHT:                                                   
        m_tInteractedRect.left    = m_tHitBox.right - 4;
        m_tInteractedRect.right   = m_tHitBox.right + 16;
        break;
    }
}
