#include "pch.h"
#include "CMonster.h"
#include "CObjectManager.h"
#include "CEffect.h"
#include "CAbstractFactory.h"

CMonster::CMonster() :	m_fAngle(0.f), m_pTarget(nullptr), m_tHitTime(0), m_bHit(false),
						m_eState(Monster_State::STATE_END), m_eAttack_State(Attack_Step::ATTACK_END),
						m_tAttack_CoolTime(0), m_eDir(Direction::FRONT), m_bShowHp_Bar(false)
{
	ZeroMemory(&m_tStatus, sizeof(STAT));
	ZeroMemory(&m_tAttackHitBox, sizeof(RECT));
}

CMonster::~CMonster()
{}

void CMonster::SetDamage(float fAttack)
{
	if (!m_bHit)
	{
		CEffect* pFX = CAbstractFactory<CEffect>::Create_FX(FX_DAMAGE, m_tInfo.fPosX, (m_tInfo.fPosY - m_tInfo.fScaleY / 4));
		pFX->SetDamage((int)fAttack);
		CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, pFX);

		m_tStatus.fHP -= fAttack;
		m_bHit = true;
		m_bShowHp_Bar = true;
		m_tHitTime = GetTickCount64();
	}
}
void CMonster::Hit()
{
	if (m_tHitTime + 500 < GetTickCount64())
	{
		m_bHit = false;
	}
}

void CMonster::ChangeState(Monster_State eState)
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
		m_tFrameInfo.dwMotion_Speed = 25;
		break;

	case Monster_State::ATTACK:
		m_tFrameInfo.iStart = 0;
		m_tFrameInfo.iMotion_Number = 2;
		m_tFrameInfo.dwMotion_Speed = 25;
		m_eAttack_State = Attack_Step::CASTING;
		break;

	case Monster_State::HIT:
		m_tFrameInfo.iStart = 0;
		m_tFrameInfo.iMotion_Number = 3;
		m_tFrameInfo.dwMotion_Speed = 25;

		break;

	case Monster_State::DEATH:
		m_tFrameInfo.iStart = 0;
		m_tFrameInfo.iMotion_Number = 3;
		m_tFrameInfo.dwMotion_Speed = 100;
		break;

	}
	m_tFrameInfo.dwTime = GetTickCount64();
	m_tFrameInfo.iEnd	= 11;
	m_bMotionEnd = false;
}

void CMonster::ShowAttackHitBox(HDC hDC, int iScrollX, int iScrollY)
{
	auto hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));

	auto Old_Pen = SelectObject(hDC, hPen);

	MoveToEx(hDC, m_tAttackHitBox.left + iScrollX, m_tAttackHitBox.top + iScrollY, NULL);
	LineTo(hDC, m_tAttackHitBox.left + iScrollX, m_tAttackHitBox.bottom + iScrollY);
	LineTo(hDC, m_tAttackHitBox.right + iScrollX, m_tAttackHitBox.bottom + iScrollY);
	LineTo(hDC, m_tAttackHitBox.right + iScrollX, m_tAttackHitBox.top + iScrollY);
	LineTo(hDC, m_tAttackHitBox.left + iScrollX, m_tAttackHitBox.top + iScrollY);
	LineTo(hDC, m_tAttackHitBox.right + iScrollX, m_tAttackHitBox.bottom + iScrollY);

	SelectObject(hDC, Old_Pen);
	DeleteObject(hPen);
}

void CMonster::Render_HpBar(HDC hDC, int iScrollX, int iScrollY)
{
	if (m_bShowHp_Bar == false || m_eState == Monster_State::DEATH)
	{
		return;
	}

	RECT rc	{
		(long)(m_tInfo.fPosX - (35 / 2.f) + iScrollX),
		(long)(m_tInfo.fPosY - (6 / 2.f)  + iScrollY - m_tInfo.fScaleY / 4.f ),
		(long)(m_tInfo.fPosX + (35 / 2.f) + iScrollX),
		(long)(m_tInfo.fPosY + (6 / 2.f)  + iScrollY - m_tInfo.fScaleY / 4.f )
	};

	RECT rcRedBar = rc;

	RECT rcOutline = rc;

	rcOutline.left	 += -1;
	rcOutline.top	 += -1;
	rcOutline.right  += +1;
	rcOutline.bottom += +1;

	RECT rcMaxHP = rc;
	Rectangle_Brush(hDC, rcOutline, 0, 0, 0);
	Rectangle_Brush(hDC, rcMaxHP, 128, 128, 128);

	float fHp	 = m_tStatus.fHP;
	float fMaxHp = m_tStatus.fMaxHP;

	float fRatio = std::clamp((fHp / fMaxHp), 0.f, 1.f);


	float fWidth = rcRedBar.right - rcRedBar.left;


	rcRedBar.right = rcRedBar.left + fWidth * fRatio;
	Rectangle_Brush(hDC, rcRedBar, 255, 0, 0);


}


