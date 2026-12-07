#include "pch.h"
#include "CMap.h"

CMap::CMap()
{}

CMap::~CMap()		{ Release(); }

void CMap::Initialize()
{
	m_tRect = {0, 0, 250, 250};
}

void CMap::Update()
{}

void CMap::LateUpdate()
{}

void CMap::Render(HDC hDC)
{
	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	//TextOut(hDC, (m_tRect.right + m_tRect.left) / 2, (m_tRect.top + m_tRect.bottom) / 2, L"Map", strlen("Map"));
}

void CMap::Release()
{}
