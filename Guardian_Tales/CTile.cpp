#include "pch.h"
#include "CTile.h"

CTile::CTile() : m_iOption(0)
{
	ZeroMemory(&m_tInfo, sizeof(INFO));
	ZeroMemory(&m_tRect, sizeof(RECT));
	ZeroMemory(&m_tHitBox, sizeof(RECT));
}

CTile::~CTile()
{}

void CTile::Update_Rect()
{
	m_tRect.left	= long(m_tInfo.fPosX - (m_tInfo.fScaleX / 2.f));
	m_tRect.top		= long(m_tInfo.fPosY - (m_tInfo.fScaleY / 2.f));
	m_tRect.right	= long(m_tInfo.fPosX + (m_tInfo.fScaleX / 2.f));
	m_tRect.bottom	= long(m_tInfo.fPosY + (m_tInfo.fScaleY / 2.f));
}

void CTile::Update_HitBox()
{
	m_tHitBox.left		= long(m_tInfo.fPosX - (m_tInfo.fScaleX / 2.f));
	m_tHitBox.top		= long(m_tInfo.fPosY - (m_tInfo.fScaleY / 2.f));
	m_tHitBox.right		= long(m_tInfo.fPosX + (m_tInfo.fScaleX / 2.f));
	m_tHitBox.bottom	= long(m_tInfo.fPosY + (m_tInfo.fScaleY / 2.f));
}
