#include "pch.h"
#include "CClear.h"
#include "CBmpManager.h"
#include "CKeyManager.h"
#include "CSceneManager.h"
#include "CSoundManager.h"
#include "CScoreManager.h"

static void DrawShadowText(HDC hDC, const wchar_t* pText, RECT rc, UINT uFormat, COLORREF crColor, int iOffset = 2)
{
	RECT rcShadow = rc;
	OffsetRect(&rcShadow, iOffset, iOffset);

	SetTextColor(hDC, RGB(0, 0, 0));
	DrawText(hDC, pText, -1, &rcShadow, uFormat);

	SetTextColor(hDC, crColor);
	DrawText(hDC, pText, -1, &rc, uFormat);
}

static void Play_StepSound(int iStep)
{
	if (iStep >= 4)
	{
		CSoundManager::GetInstance()->StopSound(SOUND_ITEM);
		CSoundManager::GetInstance()->PlaySound(L"Get_StarPiece.wav", SOUND_ITEM, 0.1f);
	}
	else
	{
		CSoundManager::GetInstance()->StopSound(SOUND_UI);
		CSoundManager::GetInstance()->PlaySound(L"UI_Transition.wav", SOUND_UI, 0.1f);
	}
}

CClear::CClear() : m_hFont(nullptr), m_hGradeFont(nullptr), m_tStepTime(0), m_iStep(0)
{}

CClear::~CClear() { Release(); }

void CClear::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/CLEAR.bmp", L"Clear");
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Item/Items.bmp", L"Items");

	CSoundManager::GetInstance()->StopAll();
	CSoundManager::GetInstance()->PlaySound(L"Stage_Clear.wav", SOUND_SYSTEM, 0.1f);

	m_hFont = CreateFont(
		36, 0, 0, 0, FW_NORMAL, 0, 0, 0,
		HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		L"Neo둥근모 Pro");

	m_hGradeFont = CreateFont(
		160, 0, 0, 0, FW_NORMAL, 0, 0, 0,
		HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		L"Neo둥근모 Pro");

	m_iStep = 0;
	m_tStepTime = GetTickCount64();
}

void CClear::Update()
{
	ULONGLONG tNow = GetTickCount64();

	if (m_iStep < 4 && m_tStepTime + 1000 < tNow)
	{
		m_iStep = 4;
		m_tStepTime = tNow;
		Play_StepSound(m_iStep);
	}

	if (CKeyManager::GetInstance()->KeyDown(VK_RETURN) ||
		CKeyManager::GetInstance()->KeyDown(VK_RBUTTON) ||
		CKeyManager::GetInstance()->KeyDown(VK_LBUTTON))
	{
		if (m_iStep < 4)
		{
			m_iStep = 4;
			m_tStepTime = tNow;
			Play_StepSound(m_iStep);
			return;
		}

		CSceneManager::GetInstance()->RequestSceneChange(SCENE_TITLE);
		return;
	}
}

void CClear::LateUpdate()
{}

void CClear::Render(HDC hDC)
{
	HDC hClear = CBmpManager::GetInstance()->FindImage(L"Clear");
	HDC hItems = CBmpManager::GetInstance()->FindImage(L"Items");

	GdiTransparentBlt(
		hDC,
		WINCX / 2 - 198 / 2,
		60,
		198, 64,
		hClear,
		0, 0,
		198, 64,
		RGB(255, 0, 255)
	);

	CScoreManager* pScore = CScoreManager::GetInstance();

	auto OldFont = SelectObject(hDC, m_hFont);
	auto OldMode = SetBkMode(hDC, TRANSPARENT);
	auto OldColor = GetTextColor(hDC);

	const int iLeft = 400;
	const int iRight = 880;
	const COLORREF crWhite = RGB(255, 255, 255);
	const COLORREF crGold = RGB(255, 215, 0);

	auto DrawRow = [&](int iIcon, const wchar_t* pLabel, int iCount, int iMax, int iScore, int iY)
		{
			wchar_t szText[32];

			GdiTransparentBlt(
				hDC,
				iLeft, iY,
				40, 40,
				hItems,
				32 * iIcon, 0,
				32, 32,
				RGB(255, 0, 255)
			);

			RECT rcLabel = { iLeft + 56, iY, iLeft + 256, iY + 40 };
			DrawShadowText(hDC, pLabel, rcLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE, crWhite);

			swprintf_s(szText, L"%d / %d", iCount, iMax);
			RECT rcCount = { iLeft + 256, iY, iLeft + 380, iY + 40 };
			DrawShadowText(hDC, szText, rcCount, DT_RIGHT | DT_VCENTER | DT_SINGLELINE, crWhite);

			swprintf_s(szText, L"%d", iScore);
			RECT rcScore = { iLeft + 380, iY, iRight, iY + 40 };
			DrawShadowText(hDC, szText, rcScore, DT_RIGHT | DT_VCENTER | DT_SINGLELINE, crWhite);
		};

	if (m_iStep >= 1)
	{
		DrawRow(ITEM_STAR_PIECE, L"스타피스", pScore->GetStar(), CScoreManager::STAR_MAX, pScore->GetStarScore(), 190);
	}

	if (m_iStep >= 2)
	{
		DrawRow(ITEM_PURPLE_COIN, L"보라색 코인", pScore->GetCoin(), CScoreManager::COIN_MAX, pScore->GetCoinScore(), 250);
	}

	if (m_iStep >= 3)
	{
		HBRUSH hBrush = CreateSolidBrush(RGB(255, 255, 255));
		RECT rcLine = { iLeft, 310, iRight, 312 };
		FillRect(hDC, &rcLine, hBrush);
		DeleteObject(hBrush);

		wchar_t szTotal[32];
		swprintf_s(szTotal, L"%d", pScore->GetTotal());

		RECT rcLabel = { iLeft + 56, 322, iLeft + 256, 362 };
		DrawShadowText(hDC, L"합계", rcLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE, crGold);

		RECT rcTotal = { iLeft + 380, 322, iRight, 362 };
		DrawShadowText(hDC, szTotal, rcTotal, DT_RIGHT | DT_VCENTER | DT_SINGLELINE, crGold);
	}

	if (m_iStep >= 4)
	{
		wchar_t cGrade = pScore->GetGrade();
		wchar_t szGrade[2] = { cGrade, 0 };

		COLORREF crGrade = RGB(200, 200, 200);
		switch (cGrade)
		{
		case L'S': crGrade = RGB(255, 215, 0);   break;
		case L'A': crGrade = RGB(255, 140, 0);   break;
		case L'B': crGrade = RGB(120, 200, 255); break;
		}

		SelectObject(hDC, m_hGradeFont);
		RECT rcGrade = { 0, 390, WINCX, 570 };
		DrawShadowText(hDC, szGrade, rcGrade, DT_CENTER | DT_VCENTER | DT_SINGLELINE, crGrade, 4);

		SelectObject(hDC, m_hFont);
		if ((GetTickCount64() / 500) % 2 == 0)
		{
			RECT rcGuide = { 0, 630, WINCX, 680 };
			DrawShadowText(hDC, L"클릭하면 타이틀로 이동합니다", rcGuide, DT_CENTER | DT_VCENTER | DT_SINGLELINE, crWhite);
		}
	}

	SetTextColor(hDC, OldColor);
	SetBkMode(hDC, OldMode);
	SelectObject(hDC, OldFont);
}

void CClear::Release()
{
	if (m_hFont != nullptr)
	{
		DeleteObject(m_hFont);
		m_hFont = nullptr;
	}

	if (m_hGradeFont != nullptr)
	{
		DeleteObject(m_hGradeFont);
		m_hGradeFont = nullptr;
	}
}