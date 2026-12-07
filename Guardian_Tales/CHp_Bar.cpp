#include "pch.h"
#include "CHp_Bar.h"
#include "CObjectManager.h"
#include "CMonster.h"
#include "CBmpManager.h"
CHp_Bar::CHp_Bar() : m_eID(UI_END), m_fPrevRatio(1.f), m_fDelayRatio(1.f), m_tHitTime(0), m_hFont(nullptr)
{}

CHp_Bar::CHp_Bar(UI_ID eID) : m_eID(eID), m_fPrevRatio(1.f), m_fDelayRatio(1.f), m_tHitTime(0), m_hFont(nullptr)
{}

CHp_Bar::~CHp_Bar()			{ Release(); }

void CHp_Bar::Initialize()
{
	switch (m_eID)
	{
	case UI_PLAYER_HP:
		m_tInfo.fPosX		=	42.f;
		m_tInfo.fPosY		=	88.5f;
		m_tInfo.fScaleX		=	78.f;
		m_tInfo.fScaleY		=	9.f;
		break;

	case UI_MONSTER_HP:

		break;

	case UI_BOSS_HP:
		m_tInfo.fPosX = WINCX / 2.f;
		m_tInfo.fPosY = 100.f;
		m_tInfo.fScaleX = 400.f;
		m_tInfo.fScaleY = 20.f;

		CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/Boss_HP_Frame.bmp", L"Boss_HP_Frame");
		CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/Boss_HP_Fill.bmp", L"Boss_HP_Fill");
		CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/Boss_HP_Delay.bmp", L"Boss_HP_Delay");
		CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/Boss_HP_Cap.bmp", L"Boss_HP_Cap");

		m_hFont = CreateFont(
			28, 0, 0, 0, FW_NORMAL, 0, 0, 0,
			HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
			L"Neo둥근모 Pro");
		break;
	}
}

void CHp_Bar::Update()
{
	__super::Update_Rect();

	float fRatio = 0.f;

	if (m_eID == UI_BOSS_HP)
	{
		if (CObjectManager::GetInstance()->GetList()[OBJECT_BOSS].empty())
		{
			m_fPrevRatio = 1.f;
			m_fDelayRatio = 1.f;
			return;
		}

		CMonster* pBoss = static_cast<CMonster*>(CObjectManager::GetInstance()->GetList()[OBJECT_BOSS].front());
		fRatio = std::clamp(pBoss->GetStatus().fHP / pBoss->GetStatus().fMaxHP, 0.f, 1.f);
	}
	else if (m_eID == UI_PLAYER_HP)
	{
		if (CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
		{
			m_fPrevRatio = 1.f;
			m_fDelayRatio = 1.f;
			return;
		}

		CPlayer* pPlayer = static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front());
		fRatio = std::clamp(pPlayer->GetStatus().fHP / pPlayer->GetStatus().fMaxHP, 0.f, 1.f);
	}
	else
	{
		return;
	}

	if (fRatio < m_fPrevRatio)
	{
		m_tHitTime = GetTickCount64();
	}
	m_fPrevRatio = fRatio;

	if (fRatio >= m_fDelayRatio)
	{
		m_fDelayRatio = fRatio;
	}
	else if (m_tHitTime + 600 < GetTickCount64())
	{
		m_fDelayRatio = fRatio;
	}
}

void CHp_Bar::LateUpdate()
{
}


void CHp_Bar::Render(HDC hDC)
{
	RECT rcRedBar = m_tRect;

	RECT rcOutline = m_tRect;
	

	switch (m_eID)
	{
	case UI_PLAYER_HP:

		if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
		{
			rcOutline.left += -1;
			rcOutline.top += -1;
			rcOutline.right += +1;
			rcOutline.bottom += +1;

			RECT rcMaxHP = m_tRect;
			Rectangle_Brush(hDC, rcOutline, 0, 0, 0);
			Rectangle_Brush(hDC, rcMaxHP, 128, 128, 128);

			float fHp = static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front())->GetStatus().fHP;
			float fMaxHp = static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front())->GetStatus().fMaxHP;

			float fRatio = std::clamp((fHp / fMaxHp), 0.f, 1.f);  

			float fWidth = rcRedBar.right - rcRedBar.left;

			RECT rcDelay = m_tRect;
			rcDelay.right = rcDelay.left + (LONG)(fWidth * m_fDelayRatio);
			Rectangle_Brush(hDC, rcDelay, 255, 255, 255);

			rcRedBar.right = rcRedBar.left + fWidth * fRatio;
			Rectangle_Brush(hDC, rcRedBar, 255, 0, 0);
		}

		break;

	case UI_MONSTER_HP:

		break;

	case UI_BOSS_HP:
	{
		if (CObjectManager::GetInstance()->GetList()[OBJECT_BOSS].empty())
		{
			return;
		}

		const float		fS = 1.5f;
		const COLORREF	crKey = RGB(255, 0, 255);

		CMonster* pBoss = static_cast<CMonster*>(CObjectManager::GetInstance()->GetList()[OBJECT_BOSS].front());
		float fRatio = std::clamp(pBoss->GetStatus().fHP / pBoss->GetStatus().fMaxHP, 0.f, 1.f);

		HDC hFrame = CBmpManager::GetInstance()->FindImage(L"Boss_HP_Frame");
		HDC hFill = CBmpManager::GetInstance()->FindImage(L"Boss_HP_Fill");
		HDC hDelay = CBmpManager::GetInstance()->FindImage(L"Boss_HP_Delay");
		HDC hCap = CBmpManager::GetInstance()->FindImage(L"Boss_HP_Cap");

		int iCX = (int)m_tInfo.fPosX;
		int iCY = (int)m_tInfo.fPosY;
		int iW = (int)m_tInfo.fScaleX;
		int iH = (int)(17 * fS);
		int iL = iCX - iW / 2;
		int iT = iCY - iH / 2;

		const float fCapS = 0.8f;

		int iCapW = (int)(30 * fCapS);
		int iCapH = (int)(52 * fCapS);
		int iGap = 4;
		GdiTransparentBlt(
			hDC,
			iL - iGap - iCapW,
			iCY - iCapH / 2,
			iCapW, iCapH, hCap,
			0, 0, 30, 52,
			crKey
		);
		GdiTransparentBlt(
			hDC,
			iL + iW + iGap,
			iCY - iCapH / 2,
			iCapW,
			iCapH,
			hCap,
			30, 0,
			30, 52,
			crKey
		);

		int iEnd = (int)(8 * fS);
		GdiTransparentBlt(
			hDC,
			iL, iT,
			iEnd, iH,
			hFrame,
			0, 0,
			8, 17,
			crKey
		);
		GdiTransparentBlt(
			hDC,
			iL + iEnd,
			iT,
			iW - iEnd * 2,
			iH,
			hFrame,
			8, 0,
			68, 17,
			crKey
		);
		GdiTransparentBlt(
			hDC,
			iL + iW - iEnd,
			iT, 
			iEnd, 
			iH, 
			hFrame, 
			76, 0, 
			8, 17,
			crKey
		);

		int iPadX = (int)(6 * fS);
		int iFillL = iL + iPadX;
		int iFillW = iW - iPadX * 2;
		int iFillH = (int)(iH * 0.5f);
		int iFillT = iCY - iFillH / 2;

		int iDelayW = (int)(iFillW * m_fDelayRatio);
		int iHpW = (int)(iFillW * fRatio);

		if (iDelayW > 0)
		{
			GdiTransparentBlt(
				hDC, 
				iFillL, 
				iFillT,
				iDelayW,
				iFillH,
				hDelay,
				3, 2, 
				4, 9, 
				crKey
			);
		}
		if (iHpW > 0)
		{
			GdiTransparentBlt(
				hDC, 
				iFillL,
				iFillT, 
				iHpW, 
				iFillH,
				hFill, 
				3, 2, 
				4, 9, 
				crKey
			);
		}

		HFONT    hOldFont = (HFONT)SelectObject(hDC, m_hFont);
		int      iOldBk = SetBkMode(hDC, TRANSPARENT);
		COLORREF crOld = SetTextColor(hDC, RGB(0, 0, 0));

		RECT rcName = { iL, iT - 40, iL + iW, iT - 6 };
		RECT rcShadow = rcName;
		OffsetRect(&rcShadow, 2, 2);

		DrawText(hDC, L"고블린 족장", -1, &rcShadow, DT_CENTER | DT_BOTTOM | DT_SINGLELINE);
		SetTextColor(hDC, RGB(255, 255, 255));
		DrawText(hDC, L"고블린 족장", -1, &rcName, DT_CENTER | DT_BOTTOM | DT_SINGLELINE);

		SetTextColor(hDC, crOld);
		SetBkMode(hDC, iOldBk);
		SelectObject(hDC, hOldFont);
		break;
	}

	}
}

void CHp_Bar::Release()
{
	if (m_hFont)
	{
		DeleteObject(m_hFont);
		m_hFont = nullptr;
	}
}
