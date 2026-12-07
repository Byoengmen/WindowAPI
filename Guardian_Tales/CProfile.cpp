#include "pch.h"
#include "CProfile.h"
#include "CBmpManager.h"

CProfile::CProfile()
{}

CProfile::~CProfile()		{ Release(); }

void CProfile::Initialize()
{
	m_tInfo.fPosX = 43.f;
	m_tInfo.fPosY = 43.f;
	m_tInfo.fScaleX = 66.f;
	m_tInfo.fScaleY = 66.f;
	
	CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/Player_Profile.bmp", L"Player_Profile");
}

void CProfile::Update()
{
	__super::Update_Rect();
}

void CProfile::LateUpdate()
{}

void CProfile::Render(HDC hDC)
{
	HDC hProfile = CBmpManager::GetInstance()->FindImage(L"Player_Profile");

	RECT rcOutline = m_tRect;

	rcOutline.left += -1;
	rcOutline.top += -1;
	rcOutline.right += +1;
	rcOutline.bottom += +1;

	Rectangle_Brush(hDC, rcOutline, 0, 0, 0);

	GdiTransparentBlt(
		hDC,
		(int)(m_tRect.left),
		(int)(m_tRect.top),
		(int)m_tInfo.fScaleX,
		(int)m_tInfo.fScaleY,
		hProfile,
		0,
		0,
		33,
		33,
		RGB(255, 0, 255)
	);
}

void CProfile::Release()
{}
