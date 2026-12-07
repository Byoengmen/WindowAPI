#include "pch.h"
#include "CPuzzle_2.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CObjectManager.h"
#include "CAbstractFactory.h"
#include "CNPC.h"
#include "CUIManager.h"
#include "CDialog.h"
#include "CQuestManager.h"

CPuzzle_2::CPuzzle_2() : m_iScene(0)
{}

CPuzzle_2::~CPuzzle_2()			{ Release(); }

void CPuzzle_2::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/InGame/Puzzle_2.bmp", L"Puzzle_2");
}

int CPuzzle_2::Update()
{
	Update_Scene();
	return 0;
}

void CPuzzle_2::LateUpdate()
{}

void CPuzzle_2::Render(HDC hDC)
{
	HDC		hTileDC = CBmpManager::GetInstance()->FindImage(L"Puzzle_2");
	int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

	BitBlt(hDC, iScrollX, iScrollY, SCREEN_MAX_X, SCREEN_MAX_Y, hTileDC, 0, 0, SRCCOPY);
}

void CPuzzle_2::Release()
{}

void CPuzzle_2::Enter()
{
	for (int i = 10; i <= 25;)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_ITEM,
			CAbstractFactory<CItem>::Create_Item(64 * i + 32, SCREEN_MAX_Y / 2, ITEM_PURPLE_COIN)
		);
		i += 5;
	}
	CNPC* pNPC = static_cast<CNPC*>(CAbstractFactory<CNPC>::Create_Object(SCREEN_MAX_Y / 2, SCREEN_MAX_Y / 2));
	if (!CQuestManager::GetInstance()->IsAccepted())
	{
		pNPC->SetScript(QUEST);
	}
	CObjectManager::GetInstance()->Add_Object(OBJECT_NPC, pNPC);

	CObjectManager::GetInstance()->Add_Object(OBJECT_ITEM,
		CAbstractFactory<CItem>::Create_Item(1888, 288, ITEM_STAR_PIECE));
}

void CPuzzle_2::Exit()
{}

void CPuzzle_2::Update_Scene()
{
	CDialog* pDialog = static_cast<CDialog*>(CUIManager::GetInstance()->GetUI(UI_DIALOG));
	if (pDialog == nullptr)
		return;

	switch (m_iScene)
	{
	case 0:
		if (pDialog->GetActive())
			m_iScene = 1;
		break;

	case 1:
		if (!pDialog->GetActive())
		{
			CQuestManager::GetInstance()->Accept();

			if (!CObjectManager::GetInstance()->GetList()[OBJECT_NPC].empty())
				static_cast<CNPC*>(CObjectManager::GetInstance()->GetList()[OBJECT_NPC].front())->SetScript(SCRIPT_END);

			m_iScene = 2;
		}
		break;
	}
}