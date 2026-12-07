#include "pch.h"
#include "CObject.h"

CObject::CObject() : m_pFrameKey(nullptr), m_bDead(false), m_bMotionEnd(false)
{
	ZeroMemory(&m_tInfo,		sizeof(INFO));
	ZeroMemory(&m_tRect,		sizeof(RECT));
	ZeroMemory(&m_tHitBox,		sizeof(RECT));
	ZeroMemory(&m_tFrameInfo,	sizeof(FRAME));
}

void CObject::Update_Rect()
{
	m_tRect.left	= (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 2.f));
	m_tRect.top		= (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 2.f));
	m_tRect.right	= (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 2.f));
	m_tRect.bottom	= (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2.f));
}

void CObject::Move_Frame()
{
	if (m_tFrameInfo.dwTime + m_tFrameInfo.dwMotion_Speed < GetTickCount64())
	{
		++m_tFrameInfo.iStart;
		m_tFrameInfo.dwTime = GetTickCount64();

		if (m_tFrameInfo.iStart > m_tFrameInfo.iEnd)
		{
			m_tFrameInfo.iStart = 0;
			m_bMotionEnd = true;
		}
	}
}

void CObject::Show_HitBox(HDC hDC, int iScrollX, int iScrollY)
{
	m_tHitBox.left   += iScrollX;
	m_tHitBox.top	 += iScrollY;
	m_tHitBox.right  += iScrollX;
	m_tHitBox.bottom += iScrollY;

	auto hPen = CreatePen(PS_SOLID, 2, RGB(0, 255, 0));

	auto Old_Pen = SelectObject(hDC, hPen);

	MoveToEx	(hDC,	m_tHitBox.left,		m_tHitBox.top, NULL);
	LineTo		(hDC,	m_tHitBox.left,		m_tHitBox.bottom);
	LineTo		(hDC,	m_tHitBox.right,	m_tHitBox.bottom);
	LineTo		(hDC,	m_tHitBox.right,	m_tHitBox.top);
	LineTo		(hDC,	m_tHitBox.left,		m_tHitBox.top);
	LineTo		(hDC,	m_tHitBox.right,	m_tHitBox.bottom);

	SelectObject(hDC, Old_Pen);
	DeleteObject(hPen);
}