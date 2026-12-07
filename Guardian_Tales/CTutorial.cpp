#include "pch.h"
#include "CTutorial.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CObjectManager.h"
#include "CAbstractFactory.h"
#include "CKeyManager.h"
#include "CDialog.h"
#include "CUIManager.h"
#include "CNPC.h"

CTutorial::~CTutorial()
{ Release(); }

void CTutorial::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/InGame/Tutorial.bmp", L"Tutorial");
	
}

int CTutorial::Update()
{

	return 0;
}

void CTutorial::LateUpdate()
{
}

void CTutorial::Render(HDC hDC)
{
	HDC		hTileDC = CBmpManager::GetInstance()->FindImage(L"Tutorial");
	int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();


	BitBlt(hDC, iScrollX, iScrollY, SCREEN_MAX_X, SCREEN_MAX_Y, hTileDC, 0, 0, SRCCOPY);
}

void CTutorial::Release()
{}

void CTutorial::Enter()
{
	CNPC* pNPC = static_cast<CNPC*>(CAbstractFactory<CNPC>::Create_Object(64 * 10 + 32, SCREEN_MAX_Y / 2 - 64 / 2));
	pNPC->SetScript(TUTORIAL);
	pNPC->SetAfterTalkMove(SCREEN_MAX_X - 128, SCREEN_MAX_Y / 2 - 64, true, true);
	CObjectManager::GetInstance()->Add_Object(OBJECT_NPC, pNPC);

	for (int i = 15; i <= 25;)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_ITEM,
			CAbstractFactory<CItem>::Create_Item(64 * i + 32, SCREEN_MAX_Y / 2, ITEM_PURPLE_COIN)
		);
		i += 5;
	}

	CObjectManager::GetInstance()->Add_Object(OBJECT_ITEM,
		CAbstractFactory<CItem>::Create_Item(416, 736, ITEM_STAR_PIECE));

}

void CTutorial::Exit()
{}
