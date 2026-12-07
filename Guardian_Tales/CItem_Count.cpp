#include "pch.h"
#include "CItem_Count.h"
#include "CBmpManager.h"
#include "CObjectManager.h"
#include "CPlayer.h"

CItem_Count::CItem_Count() : m_hFont(nullptr)
{}

CItem_Count::~CItem_Count() { Release(); }

void CItem_Count::Initialize()
{
	m_tRect = { 800, 0, 1260, 50 };

	CBmpManager::GetInstance()->InserBmp(L"../Resource/Object/Item/Items.bmp", L"Items");

	m_hFont = CreateFont(
		32, 0, 0, 0, FW_NORMAL, 0, 0, 0,
		HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		L"Neo둥근모 Pro");
}

void CItem_Count::Update()
{}

void CItem_Count::LateUpdate()
{}

void CItem_Count::Render(HDC hDC)
{
	if (CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
		return;

	CPlayer* pPlayer = static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front());
	HDC hItems = CBmpManager::GetInstance()->FindImage(L"Items");

	Draw_Count(hDC, hItems, ITEM_STAR_PIECE, 1060, 9, pPlayer->GetItemCount(ITEM_STAR_PIECE));
	Draw_Count(hDC, hItems, ITEM_PURPLE_COIN, 1156, 9, pPlayer->GetItemCount(ITEM_PURPLE_COIN));
}

void CItem_Count::Release()
{
	if (m_hFont != nullptr)
	{
		DeleteObject(m_hFont);
		m_hFont = nullptr;
	}
}

void CItem_Count::Draw_Count(HDC hDC, HDC hItems, Item_ID eID, int iX, int iY, int iCount)
{
	GdiTransparentBlt(
		hDC,
		iX, iY,
		32, 32,
		hItems,
		32 * eID,
		0,
		32, 32,
		RGB(255, 0, 255)
	);

	wchar_t szText[8];
	swprintf_s(szText, L"%d", iCount);
	int iLen = lstrlen(szText);

	auto OldFont = SelectObject(hDC, m_hFont);
	auto OldMode = SetBkMode(hDC, TRANSPARENT);
	auto OldColor = SetTextColor(hDC, RGB(0, 0, 0));

	TextOut(hDC, iX + 40 + 2, iY + 2, szText, iLen);	// 그림자
	SetTextColor(hDC, RGB(255, 255, 255));
	TextOut(hDC, iX + 40, iY, szText, iLen);

	SetTextColor(hDC, OldColor);
	SetBkMode(hDC, OldMode);
	SelectObject(hDC, OldFont);
}