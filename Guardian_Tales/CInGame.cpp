#include "pch.h"
#include "CInGame.h"

#include "CSceneManager.h"
#include "CBmpManager.h"
#include "CObjectManager.h"
#include "CScrollManager.h"
#include "CRoomManager.h"
#include "CUIManager.h"
#include "CKeyManager.h"
#include "CTileManager.h"
#include "CQuestManager.h"
#include "CSoundManager.h"
#include "CScoreManager.h"

CInGame::CInGame() : m_eState(Mod::NORMAL)
{}

CInGame::~CInGame()		{ Release(); }

void CInGame::Initialize()
{
	 CQuestManager::GetInstance()->Reset();
	CObjectManager::GetInstance()->Initialize();
	 CSoundManager::GetInstance()->StopSound(SOUND_BGM);
	 CSoundManager::GetInstance()->PlayBGM(L"InGame.ogg", 0.05f);
	  CTileManager::GetInstance()->SetRoom(ROOM_TUTORIAL);
	  CTileManager::GetInstance()->LoadTile();
	  CRoomManager::GetInstance()->Initialize();
	    CUIManager::GetInstance()->Initialize();
}

void CInGame::Update()
{
	CObjectManager::GetInstance()->Update();
	  CRoomManager::GetInstance()->Update();
	    CUIManager::GetInstance()->Update();
}

void CInGame::LateUpdate()
{
	InputKey();

	CObjectManager::GetInstance()->LateUpdate();
	  CRoomManager::GetInstance()->LateUpdate();
	    CUIManager::GetInstance()->LateUpdate();

}

void CInGame::Render(HDC hDC)
{
	  CRoomManager::GetInstance()->Render(hDC);
	CObjectManager::GetInstance()->Render(hDC);

	if (m_eState == Mod::DEBUG)
	{
		CTileManager::GetInstance()->Render(hDC);
	}
	if (m_eState == Mod::NORMAL)
	{
		CUIManager::GetInstance()->Render(hDC);
	}
}

void CInGame::Release()
{
	if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
	{
		CPlayer* pPlayer = static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front());
		CScoreManager::GetInstance()->Set(pPlayer->GetItemCount(ITEM_STAR_PIECE), pPlayer->GetItemCount(ITEM_PURPLE_COIN));
	}

	CObjectManager::GetInstance()->Delete_Object();
	CObjectManager::GetInstance()->Delete_Object(OBJECT_PLAYER);
}

int CInGame::GetMod()
{
	switch (m_eState)
	{
	case Mod::NORMAL:
		return 0;

	case Mod::DEBUG:
		return 1;
	}
}

void CInGame::InputKey()
{
	if (CKeyManager::GetInstance()->KeyDown(VK_OEM_COMMA))
	{
		switch (m_eState)
		{
		case Mod::NORMAL:
			m_eState = Mod::SCREENSHOT;
			break;

		case Mod::SCREENSHOT:
			m_eState = Mod::NORMAL;
			break;
		}
	}
	if (CKeyManager::GetInstance()->KeyDown(VK_TAB))
	{
		if (m_eState != Mod::DEBUG)
		{
			m_eState = Mod::DEBUG;
		}
		else
		{
			m_eState = Mod::NORMAL;
		}
	}
}
