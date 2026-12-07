#include "pch.h"
#include "CItem.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CInGame.h"
#include "CSceneManager.h"

CItem::CItem() : m_eID(ITEM_END), m_bPickupLock(false)
{}

CItem::~CItem()
{}

void CItem::Update_HitBox()
{
	m_tHitBox.left	    = (long)(m_tInfo.fPosX - (m_tInfo.fScaleX / 2.f));
	m_tHitBox.top		= (long)(m_tInfo.fPosY - (m_tInfo.fScaleY / 2.f));
	m_tHitBox.right	    = (long)(m_tInfo.fPosX + (m_tInfo.fScaleX / 2.f));
	m_tHitBox.bottom	= (long)(m_tInfo.fPosY + (m_tInfo.fScaleY / 2.f));
}

void CItem::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Item/Items.bmp", L"Items");

	m_eRenderID = RENDER_OBJECT;

	m_tInfo.fScaleX = 32.f;
	m_tInfo.fScaleY = 32.f;
}

int CItem::Update()
{
	if (m_bDead)
	{
		return DEAD;
	}
	__super::Update_Rect();
	Update_HitBox();
	return 0;
}

void CItem::LateUpdate()
{}

void CItem::Render(HDC hDC)
{
	HDC hItem = CBmpManager::GetInstance()->FindImage(L"Items");

	int iScrollX = CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = CScrollManager::GetInstance()->GetScrollY();

	GdiTransparentBlt(
		hDC,
		(int)(m_tRect.left + iScrollX),
		(int)(m_tRect.top + iScrollY),
		(int)m_tInfo.fScaleX + 16,
		(int)m_tInfo.fScaleY + 16,
		hItem,
		(int)m_tInfo.fScaleX * m_eID,
		0,
		(int)m_tInfo.fScaleX,
		(int)m_tInfo.fScaleY,
		RGB(255, 0, 255)
	);

	if (static_cast<CInGame*>(CSceneManager::GetInstance()->GetScene())->GetMod() == 1)
	{
		Show_HitBox(hDC, iScrollX, iScrollY);
	}
}

void CItem::Release()
{}
