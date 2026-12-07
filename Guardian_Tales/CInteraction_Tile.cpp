#include "pch.h"
#include "CInteraction_Tile.h"
#include "CScrollManager.h"

CInteraction_Tile::~CInteraction_Tile()		{ Release(); }

void CInteraction_Tile::Initialize()
{
	m_tInfo.fScaleX = TILE_SCALE_X;
	m_tInfo.fScaleY = TILE_SCALE_Y;
}

void CInteraction_Tile::Update()
{
	__super::Update_Rect();
	__super::Update_HitBox();

}

void CInteraction_Tile::LateUpdate()
{}

void CInteraction_Tile::Render(HDC hDC)
{
	if (m_iOption == 0)
	{
		return;
	}
	int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

	m_tRect.left += iScrollX;
	m_tRect.top += iScrollY;
	m_tRect.right += iScrollX;
	m_tRect.bottom += iScrollY;

	auto hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));

	auto Old_Pen = SelectObject(hDC, hPen);

	MoveToEx	(hDC, m_tRect.left, m_tRect.top, NULL);
	LineTo		(hDC, m_tRect.left, m_tRect.bottom);
	LineTo		(hDC, m_tRect.right, m_tRect.bottom);
	LineTo		(hDC, m_tRect.right, m_tRect.top);
	LineTo		(hDC, m_tRect.left, m_tRect.top);
	LineTo		(hDC, m_tRect.right, m_tRect.bottom);
	MoveToEx	(hDC, m_tRect.right, m_tRect.top, NULL);
	LineTo		(hDC, m_tRect.left, m_tRect.bottom);

	SelectObject(hDC, Old_Pen);
	DeleteObject(hPen);
}

void CInteraction_Tile::Release()
{}
