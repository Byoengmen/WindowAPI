#include "pch.h"
#include "CInventory.h"
#include "CObjectManager.h"
#include "CPlayer.h"

CInventory::CInventory() : m_bShowInven(false), m_pPlayer(nullptr)
{
	m_vecItem.reserve(10);
}

CInventory::~CInventory()		{ Release(); }

void CInventory::Initialize()
{
	if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
	{
		m_pPlayer = static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front());

		m_tInfo.fPosX = m_pPlayer->GetInfo()->fPosX;
		m_tInfo.fPosY = m_pPlayer->GetInfo()->fPosY;
		m_tInfo.fScaleX = 128.f;
		m_tInfo.fScaleY = 128.f;

	}
}

void CInventory::Update()
{
	__super::Update_Rect();
}

void CInventory::LateUpdate()
{}

void CInventory::Render(HDC hDC)
{
	Rectangle_Brush(hDC, m_tRect, 0,0,0);
}

void CInventory::Release()
{}
