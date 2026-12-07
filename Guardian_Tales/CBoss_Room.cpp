#include "pch.h"
#include "CBoss_Room.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CSoundManager.h"
#include "CObjectManager.h"
#include "CAbstractFactory.h"


CBoss_Room::CBoss_Room()  : m_bSpawn_Boss(false)
{}

CBoss_Room::~CBoss_Room()
{ Release(); }

void CBoss_Room::Initialize()
{
    CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/InGame/Boss.bmp", L"Boss"); 
}

int CBoss_Room::Update()
{
	if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
	{

		POINT ptPlayerPos;
		ptPlayerPos.x = CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->GetInfo()->fPosX;
		ptPlayerPos.y = CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->GetInfo()->fPosY;


		float remDist = sqrt(((ptPlayerPos.y - SCREEN_MAX_Y / 2) * (ptPlayerPos.y - SCREEN_MAX_Y / 2)) +
			((SCREEN_MAX_X / 2 - ptPlayerPos.x) * (SCREEN_MAX_X / 2 - ptPlayerPos.x)));


		if (m_bSpawn_Boss == false)
		{
			if (remDist <= 150)
			{
				m_bSpawn_Boss = true;

				CObjectManager::GetInstance()->Add_Object(OBJECT_BOSS,
					CAbstractFactory<CBoss>::
						Create_Object(SCREEN_MAX_X / 2 + 500, SCREEN_MAX_Y / 2));
			}
		}
	}



    return 0;
}

void CBoss_Room::LateUpdate()
{}

void CBoss_Room::Render(HDC hDC)
{
	HDC		hTileDC = CBmpManager::GetInstance()->FindImage(L"Boss");
	int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

	BitBlt(hDC, iScrollX, iScrollY, SCREEN_MAX_X, SCREEN_MAX_Y, hTileDC, 0, 0, SRCCOPY);
}

void CBoss_Room::Release()
{}

void CBoss_Room::Enter()
{
	if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
	{
		static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front())->Recovery();
	}
	CSoundManager::GetInstance()->StopSound(SOUND_BGM);
	CSoundManager::GetInstance()->PlayBGM(L"Boss.wav", 0.1f);
}

void CBoss_Room::Exit()
{}
