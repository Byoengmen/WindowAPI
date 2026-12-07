#include "pch.h"
#include "CPuzzle_1.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CObjectManager.h"
#include "CAbstractFactory.h"
#include "CButton.h"
#include "CGate.h"
#include "CRock.h"
#include "CKeyManager.h"
#include "CNPC.h"
#include "CUIManager.h"
#include "CDialog.h"

CPuzzle_1::CPuzzle_1() : m_iScene(0)
{}

CPuzzle_1::~CPuzzle_1()         { Release(); }

void CPuzzle_1::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/InGame/Puzzle_1.bmp", L"Puzzle_1");
}

int CPuzzle_1::Update()
{
	Update_Scene();
	if (CKeyManager::GetInstance()->KeyDown('R') && m_iScene != 2)
	{
		CObjectManager::GetInstance()->Delete_Object(OBJECT_BUTTON);
		CObjectManager::GetInstance()->Delete_Object(OBJECT_GATE);
		CObjectManager::GetInstance()->Delete_Object(OBJECT_BLOCK);
		CObjectManager::GetInstance()->Delete_Object(OBJECT_ROCK);
		CObjectManager::GetInstance()->Delete_Object(OBJECT_ITEM);
		CObjectManager::GetInstance()->Delete_Object(OBJECT_EFFECT);

		if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
		{
			CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->SetInfo_Pos(64, SCREEN_MAX_Y / 2);
			CScrollManager::GetInstance()->Initialize((WINCX / 2) - CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->GetInfo()->fPosX,
				(WINCY / 2) - CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->GetInfo()->fPosY);

			static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front())->SetAction(false, ACT_END, nullptr);
			
		}
		Set_Object();
	}
    return 0;
}

void CPuzzle_1::LateUpdate()
{
	if (CObjectManager::GetInstance()->GetList()[OBJECT_BUTTON].empty() ||
		CObjectManager::GetInstance()->GetList()[OBJECT_GATE].empty())
	{
		return;
	}

	for (auto	Button_iter = CObjectManager::GetInstance()->GetList()[OBJECT_BUTTON].begin(),
				Gate_iter	= CObjectManager::GetInstance()->GetList()[OBJECT_GATE].begin();
				Button_iter != CObjectManager::GetInstance()->GetList()[OBJECT_BUTTON].end() && 
				Gate_iter	!= CObjectManager::GetInstance()->GetList()[OBJECT_GATE].end();
				++Button_iter, ++Gate_iter)
	{
		if (static_cast<CButton*>(*Button_iter)->GetPress())
		{
			static_cast<CGate*>(*Gate_iter)->Open();
		}
		else
		{
			static_cast<CGate*>(*Gate_iter)->Close();
		}
	}
}

void CPuzzle_1::Render(HDC hDC)
{
	HDC		hTileDC = CBmpManager::GetInstance()->FindImage(L"Puzzle_1");
	int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

	BitBlt(hDC, iScrollX, iScrollY, SCREEN_MAX_X, SCREEN_MAX_Y, hTileDC, 0, 0, SRCCOPY);
}

void CPuzzle_1::Release()
{
}

void CPuzzle_1::Enter()
{
	Set_Object();


}

void CPuzzle_1::Exit()
{
}

void CPuzzle_1::Set_Object()
{
	CObjectManager::GetInstance()->Add_Object(OBJECT_BUTTON,
		CAbstractFactory<CButton>::
		Create_Object(928, 864));

	CObjectManager::GetInstance()->Add_Object(OBJECT_BUTTON,
		CAbstractFactory<CButton>::
		Create_Interactable_Object(1888, 864));

	CObjectManager::GetInstance()->Add_Object(OBJECT_GATE,
		CAbstractFactory<CGate>::
		Create_Interactable_Object(1024, 992));

	CObjectManager::GetInstance()->Add_Object(OBJECT_GATE,
		CAbstractFactory<CGate>::
		Create_Interactable_Object(1984, 992));

	CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
		CAbstractFactory<CBlock>::
		Create_Interactable_Object(352, 992, 0));

	CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
		CAbstractFactory<CBlock>::
		Create_Interactable_Object(1184, 992, 0));


	CObjectManager::GetInstance()->Add_Object(OBJECT_ROCK,
		CAbstractFactory<CRock>::
		Create_Interactable_Object(1568, 992));

	for (int i = 15; i <= 16; ++i)
	{
		for (int j = 13; j <= 14; ++j)
		{
			CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
				CAbstractFactory<CBlock>::
				Create_Interactable_Object(64 * i + 32, 64 * j + 32, 1));
		}
		for (int j = 17; j <= 18; ++j)
		{
			CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
				CAbstractFactory<CBlock>::
				Create_Interactable_Object(64 * i + 32, 64 * j + 32, 1));
		}
	}

	for (int i = 11; i <= 14; ++i)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
			CAbstractFactory<CBlock>::
			Create_Interactable_Object(64 * i + 32, 64 * 14 + 32, 1));
	}

	for (int i = 13; i <= 14; ++i)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
			CAbstractFactory<CBlock>::
			Create_Interactable_Object(64 * 24 + 32, 64 * i + 32, 1));
	}
	for (int i = 16; i <= 18; ++i)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
			CAbstractFactory<CBlock>::
			Create_Interactable_Object(64 * 24 + 32, 64 * i + 32, 1));
	}

	for (int i = 25; i <= 27; ++i)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
			CAbstractFactory<CBlock>::
			Create_Interactable_Object(64 * i + 32, 64 * 14 + 32, 1));

	}

	for (int i = 25; i <= 27; ++i)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
			CAbstractFactory<CBlock>::
			Create_Interactable_Object(64 * i + 32, 64 * 16 + 32, 1));
	}

	for (int i = 2; i <= 16; ++i)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
			CAbstractFactory<CBlock>::
			Create_Interactable_Object(64 * i + 32, 64 * 12 + 32, 1));
	}

	for (int i = 19; i <= 25; ++i)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
			CAbstractFactory<CBlock>::
			Create_Interactable_Object(64 * i + 32, 64 * 12 + 32, 1));
	}

	for (int i = 2; i <= 7; ++i)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
			CAbstractFactory<CBlock>::
			Create_Interactable_Object(64 * i + 32, 64 * 19 + 32, 1));
	}

	for (int i = 10; i <= 25; ++i)
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_BLOCK,
			CAbstractFactory<CBlock>::
			Create_Interactable_Object(64 * i + 32, 64 * 19 + 32, 1));
	}

	if (m_iScene == 3 &&
		!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty() &&
		!static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front())->Has_Item(ITEM_DRILL))
	{
		CObjectManager::GetInstance()->Add_Object(OBJECT_ITEM,
			CAbstractFactory<CItem>::Create_Item(DRILL_DROP_X, DRILL_DROP_Y, ITEM_DRILL));
	}
}

void CPuzzle_1::Update_Scene()
{
	CObjectManager* pOM = CObjectManager::GetInstance();
	if (pOM->GetList()[OBJECT_PLAYER].empty())
		return;

	CPlayer* pPlayer = static_cast<CPlayer*>(pOM->GetList()[OBJECT_PLAYER].front());
	CDialog* pDialog = static_cast<CDialog*>(CUIManager::GetInstance()->GetUI(UI_DIALOG));
	if (pDialog == nullptr)
		return;

	switch (m_iScene)
	{
	case 0:
		for (auto pObj : pOM->GetList()[OBJECT_ROCK])
		{
			CRock* pRock = static_cast<CRock*>(pObj);
			if (!pRock->GetTouch())
				continue;

			pRock->ClearTouch();
			if (pPlayer->Has_Item(ITEM_DRILL))
				continue;

			CNPC* pNPC = static_cast<CNPC*>(CAbstractFactory<CNPC>::Create_Object(0.f, NPC_WAIT_Y));
			pNPC->SetScript(PUZZLE);
			pNPC->MoveTo(NPC_WAIT_X, NPC_WAIT_Y, true);
			pOM->Add_Object(OBJECT_NPC, pNPC);

			m_iScene = 1;
			break;
		}
		break;

	case 1:
		if (pDialog->GetActive())
			m_iScene = 2;
		break;

	case 2:
		if (!pDialog->GetActive())
		{
			pOM->Add_Object(OBJECT_ITEM,
				CAbstractFactory<CItem>::Create_Item(DRILL_DROP_X, DRILL_DROP_Y, ITEM_DRILL));

			if (!pOM->GetList()[OBJECT_NPC].empty())
				static_cast<CNPC*>(pOM->GetList()[OBJECT_NPC].front())->SetScript(SCRIPT_END);

			m_iScene = 3;
		}
		break;
	}
}