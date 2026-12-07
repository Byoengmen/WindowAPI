#include "pch.h"
#include "CUI.h"

CUI::CUI()		
{ 
	ZeroMemory(&m_tInfo, sizeof(INFO)); 
	ZeroMemory(&m_tRect, sizeof(RECT)); 
}

void CUI::Update_Rect()
{	
	m_tRect.left	= (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 2.f));
	m_tRect.top		= (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 2.f));
	m_tRect.right	= (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 2.f));
	m_tRect.bottom	= (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2.f));
}
