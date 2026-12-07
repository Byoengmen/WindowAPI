#include "pch.h"
#include "CRoomManager.h"
#include "CAbstractFactory.h"
#include "CSceneManager.h"
#include "CTileManager.h"
#include "CScrollManager.h"
#include "CObjectManager.h"
#include "CPlayer.h"
#include "CSoundManager.h"
#include "CRoom.h"
#include "CTutorial.h"
#include "CPuzzle_1.h"
#include "CPuzzle_2.h"
#include "CFight.h"
#include "CBoss_Room.h"


CRoomManager::CRoomManager() : m_eNowRoom(ROOM_TUTORIAL), m_bChangeRoom(false)
{
	m_vecRoom.reserve(ROOM_END);
}

CRoomManager::~CRoomManager()			{ Release(); }

void CRoomManager::Initialize()
{
	m_bChangeRoom = false;
	m_eNowRoom = ROOM_TUTORIAL;
	Release();

	for (int i = 0; i < ROOM_END; ++i)
	{
		switch ((Room_ID)i)
		{
		case ROOM_TUTORIAL:
			m_vecRoom.push_back(CAbstractFactory<CTutorial>::Create_Room());
			break;

		case ROOM_PUZZLE_1:
			m_vecRoom.push_back(CAbstractFactory<CPuzzle_1>::Create_Room());
			break;

		case ROOM_PUZZLE_2:
			m_vecRoom.push_back(CAbstractFactory<CPuzzle_2>::Create_Room());
			break;

		case ROOM_FIGHT:
			m_vecRoom.push_back(CAbstractFactory<CFight>::Create_Room());
			break;

		case ROOM_BOSS:
			m_vecRoom.push_back(CAbstractFactory<CBoss_Room>::Create_Room());
			break;
		}
	}
	m_vecRoom[m_eNowRoom]->Enter();
}

void CRoomManager::Update()
{
	if (m_bChangeRoom)
	{
		if (m_eNowRoom == ROOM_BOSS)
		{
			m_bChangeRoom = false;
			CSceneManager::GetInstance()->RequestSceneChange(SCENE_CLEAR);
			return;
		}
		m_vecRoom[m_eNowRoom]->Exit();
		CObjectManager::GetInstance()->Delete_Object();
		if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
		{
			static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front())->SetAction(false, ACT_END, nullptr);
		}
		switch (m_eNowRoom)
		{
		case ROOM_TUTORIAL:
			m_eNowRoom = ROOM_PUZZLE_1;
			CTileManager::GetInstance()->SetRoom(ROOM_PUZZLE_1);
			break;

		case ROOM_PUZZLE_1:
			m_eNowRoom = ROOM_PUZZLE_2;
			CTileManager::GetInstance()->SetRoom(ROOM_PUZZLE_2);
			break;

		case ROOM_PUZZLE_2:
			m_eNowRoom = ROOM_FIGHT;
			CTileManager::GetInstance()->SetRoom(ROOM_FIGHT);
			break;

		case ROOM_FIGHT:
			m_eNowRoom = ROOM_BOSS;
			CTileManager::GetInstance()->SetRoom(ROOM_BOSS);
			break;
		}
		m_bChangeRoom = false;
		CSoundManager::GetInstance()->PlaySound(L"Room_Change.wav", SOUND_SYSTEM, 0.1f);
		m_vecRoom[m_eNowRoom]->Enter();
		if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
		{
			CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->SetInfo_Pos(64, SCREEN_MAX_Y / 2);
			CScrollManager::GetInstance()->Initialize((WINCX / 2) - CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->GetInfo()->fPosX,
				(WINCY / 2) - CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->GetInfo()->fPosY);
		}
	}

	m_vecRoom[m_eNowRoom]->Update();
	CTileManager::GetInstance()->Update();


}

void CRoomManager::LateUpdate()
{
	m_vecRoom[m_eNowRoom]->LateUpdate();
	CTileManager::GetInstance()->LateUpdate();
}

void CRoomManager::Render(HDC hDC)
{
	m_vecRoom[m_eNowRoom]->Render(hDC);
}

void CRoomManager::Release()
{
	std::for_each(m_vecRoom.begin(), m_vecRoom.end(), tagDelete());
	m_vecRoom.clear();
}
