#include "pch.h"
#include "CColl_Tile.h"
#include "CScrollManager.h"

CColl_Tile::~CColl_Tile()		{ Release(); }

void CColl_Tile::Initialize()
{
	m_tInfo.fScaleX = TILE_SCALE_X;
	m_tInfo.fScaleY = TILE_SCALE_Y;

}

void CColl_Tile::Update()
{
	__super::Update_Rect();
	__super::Update_HitBox();
}

void CColl_Tile::LateUpdate()
{}

void CColl_Tile::Render(HDC hDC)
{
	int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();
	if (m_tInfo.fPosX + iScrollX >= 0 && m_tInfo.fPosX + iScrollX < WINCX &&
		m_tInfo.fPosY + iScrollY >= 0 && m_tInfo.fPosY + iScrollY < WINCY)
	{
		if (m_iOption == 0)
		{
			return;
		}

		m_tRect.left += iScrollX;
		m_tRect.top += iScrollY;
		m_tRect.right += iScrollX;
		m_tRect.bottom += iScrollY;

		auto hPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));

		auto Old_Pen = SelectObject(hDC, hPen);

		MoveToEx(hDC, m_tRect.left, m_tRect.top, NULL);
		LineTo(hDC, m_tRect.left, m_tRect.bottom);
		LineTo(hDC, m_tRect.right, m_tRect.bottom);
		LineTo(hDC, m_tRect.right, m_tRect.top);
		LineTo(hDC, m_tRect.left, m_tRect.top);
		LineTo(hDC, m_tRect.right, m_tRect.bottom);

		SelectObject(hDC, Old_Pen);
		DeleteObject(hPen);
	}
}

void CColl_Tile::Release()
{}
