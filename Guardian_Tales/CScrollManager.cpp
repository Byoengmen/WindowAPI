#include "pch.h"
#include "CScrollManager.h"
#include "Define.h"
#include "CObjectManager.h"
#include "CPlayer.h"

CScrollManager::CScrollManager() :	m_fScrollX(0.f), m_fScrollY(0.f)
{}

void CScrollManager::ScrollLock()
{
	if (0.f < m_fScrollX)
	{
		m_fScrollX = 0.f;
	}

	if (0.f < m_fScrollY)
	{
		m_fScrollY = 0.f;
	}

	if (WINCX - SCREEN_MAX_X > m_fScrollX)
	{
		m_fScrollX = WINCX - SCREEN_MAX_X;
	}
	if (WINCY - SCREEN_MAX_Y > m_fScrollY)
	{
		m_fScrollY = WINCY - SCREEN_MAX_Y;
	}
}
