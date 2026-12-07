#include "pch.h"
#include "CNPC.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CSceneManager.h"
#include "CInGame.h"
#include "CUIManager.h"
#include "CDialog.h"
#include "CSoundManager.h"

CNPC::CNPC() :	m_eState(IDLE), m_eNowRoom(ROOM_END),
				m_eScript(SCRIPT_END), m_eArriveScript(SCRIPT_END), m_bWait(false),
				m_fTargetX(0.f), m_fTargetY(0.f),
				m_bAfterMove(false), m_fAfterX(0.f), m_fAfterY(0.f), m_bAfterRun(false), 
				m_bAfterDisappear(false), m_bDisappearOnArrive(false)
{}
CNPC::~CNPC()
{ Release(); }

void CNPC::Update_HitBox()
{
	m_tHitBox.left      = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 7.f));
    m_tHitBox.top       = (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 10.f));
    m_tHitBox.right     = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 4.f));
    m_tHitBox.bottom    = (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2.f));
}

void CNPC::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/NPC/NPC.bmp", L"NPC");

	m_tInfo.fScaleX				= 150.f;
	m_tInfo.fScaleY				= 150.f;

	m_tFrameInfo.iStart			= 0;
	m_tFrameInfo.iEnd			= 11;
	m_tFrameInfo.dwTime			= GetTickCount64();
	m_tFrameInfo.dwMotion_Speed = 100;

	m_eRenderID					= RENDER_OBJECT;
	m_eAction					= TALK;


}

int CNPC::Update()
{
	if (m_bDead)
	{
		return DEAD;
	}

	if (m_bWait)
	{
		CDialog* pDialog = static_cast<CDialog*>(CUIManager::GetInstance()->GetUI(UI_DIALOG));
		if (pDialog && !pDialog->GetActive())
		{
			m_bWait = false;
			if (m_bAfterMove)
			{
				m_bAfterMove = false;
				m_bDisappearOnArrive = m_bAfterDisappear;
				MoveTo(m_fAfterX, m_fAfterY, m_bAfterRun);
			}
		}
	}

	Move();

	__super::Update_Rect();
	__super::Move_Frame();
	Update_HitBox();

	return NOEVENT;
}

void CNPC::LateUpdate()
{}

void CNPC::Render(HDC hDC)
{
	HDC hNPC = CBmpManager::GetInstance()->FindImage(L"NPC");

	int iScrollX = CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = CScrollManager::GetInstance()->GetScrollY();

	GdiTransparentBlt(
		hDC,
		(int)(m_tRect.left + iScrollX),
		(int)(m_tRect.top + iScrollY),
		(int)m_tInfo.fScaleX,
		(int)m_tInfo.fScaleY,
		hNPC,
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

void CNPC::Release()
{}

void CNPC::Interact(Direction eDir)
{
	if (m_eState != IDLE || m_eScript == SCRIPT_END)
		return;

	CDialog* pDialog = static_cast<CDialog*>(CUIManager::GetInstance()->GetUI(UI_DIALOG));
	if (pDialog == nullptr || pDialog->GetActive())
		return;

	pDialog->Open(m_eScript);
	m_bWait = true;
}

void CNPC::SetAfterTalkMove(float fX, float fY, bool bRun, bool bDisappear)
{
	m_bAfterMove = true;
	m_fAfterX = fX;
	m_fAfterY = fY;
	m_bAfterRun = bRun;
	m_bAfterDisappear = bDisappear;
}

void CNPC::MoveTo(float fX, float fY, bool bRun, SCRIPT_ID eArriveScript)
{
	if (bRun)
	{
		CSoundManager::GetInstance()->PlaySound(L"NPC_Bark.wav", SOUND_NPC, 0.1f);
	}

	m_fTargetX = fX;
	m_fTargetY = fY;
	m_eArriveScript = eArriveScript;
	SetState(bRun ? RUN : WALK);
}

void CNPC::SetState(NPC_State eState)
{
	if (m_eState == eState)
		return;

	m_eState = eState;
	m_tFrameInfo.iMotion_Number = (int)eState;	// IDLE 0, WALK 1, RUN 2, DEATH 3
	m_tFrameInfo.iStart = 0;
	m_tFrameInfo.dwTime = GetTickCount64();
}

void CNPC::Move()
{
	if (m_eState != WALK && m_eState != RUN)
	{
		return;
	}


	const float fWalkSpeed = 3.f;
	const float fRunSpeed = 8.f;
	float fSpeed = (m_eState == RUN) ? fRunSpeed : fWalkSpeed;

	float fDX = m_fTargetX - m_tInfo.fPosX;
	float fDY = m_fTargetY - m_tInfo.fPosY;
	float fDist = sqrtf(fDX * fDX + fDY * fDY);

	if (fDist <= fSpeed)
	{
		m_tInfo.fPosX = m_fTargetX;
		m_tInfo.fPosY = m_fTargetY;

		if (m_bDisappearOnArrive)
		{
			SetDead();
			return;
		}

		SetState(IDLE);

		if (m_eArriveScript != SCRIPT_END)
		{
			CDialog* pDialog = static_cast<CDialog*>(CUIManager::GetInstance()->GetUI(UI_DIALOG));
			if (pDialog)
			{
				pDialog->Open(m_eArriveScript);
				m_bWait = true;
			}
			m_eArriveScript = SCRIPT_END;
		}
		return;
	}

	m_tInfo.fPosX += fDX / fDist * fSpeed;
	m_tInfo.fPosY += fDY / fDist * fSpeed;
}
