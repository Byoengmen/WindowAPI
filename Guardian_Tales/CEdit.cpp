#include "pch.h"
#include "CEdit.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CKeyManager.h"
#include "CTileManager.h"
#include "CAbstractFactory.h"
#include "CSceneManager.h"
#include "CSoundManager.h"

CEdit::CEdit() : m_fSpeed(m_FNORMAL_SPEED), m_eBrush_State(Brush_Type::COLLISION), m_pScreenKey(nullptr), m_iNowRoom((int)ROOM_TUTORIAL)
{
}

CEdit::~CEdit()			{ Release(); }

void CEdit::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/Edit/Tutorial.bmp",	L"Edit_Tutorial");
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/Edit/Puzzle_1.bmp",	L"Edit_Puzzle_1");
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/Edit/Puzzle_2.bmp",	L"Edit_Puzzle_2");
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/Edit/Fight.bmp",		L"Edit_Fight");
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/Edit/Boss.bmp",		L"Edit_Boss");

	CSoundManager::GetInstance()->StopSound(SOUND_BGM);

	
	CTileManager::GetInstance()->LoadTile();
	ChangeScreen();
}

void CEdit::Update()
{
	ChangeScreen();
	InputKey();

	CTileManager::GetInstance()->Update();
}

void CEdit::LateUpdate()
{
	CTileManager::GetInstance()->LateUpdate();
}

void CEdit::Render(HDC hDC)
{
	HDC		hTileDC = CBmpManager::GetInstance()->FindImage(m_pScreenKey);
	int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

	BitBlt(hDC, iScrollX, iScrollY, SCREEN_MAX_X, SCREEN_MAX_Y, hTileDC, 0, 0, SRCCOPY);

	CTileManager::GetInstance()->Render(hDC);

}

void CEdit::Release()
{
}

void CEdit::InputKey()
{
	if (CKeyManager::GetInstance()->KeyDown(VK_BACK))
	{
		CSceneManager::GetInstance()->RequestSceneChange(SCENE_TITLE);
	}

	if (CKeyManager::GetInstance()->KeyPressing(VK_SHIFT))
	{
		m_fSpeed = m_FFAST_SPEED;
	}
	else
	{
		m_fSpeed = m_FNORMAL_SPEED;
	}

	if (CKeyManager::GetInstance()->KeyPressing('W'))
	{
		CScrollManager::GetInstance()->SetScrollY(m_fSpeed);
	}

	if (CKeyManager::GetInstance()->KeyPressing('S'))
	{
		CScrollManager::GetInstance()->SetScrollY(-m_fSpeed);
	}

	if (CKeyManager::GetInstance()->KeyPressing('A'))
	{
		CScrollManager::GetInstance()->SetScrollX(m_fSpeed);
	}

	if (CKeyManager::GetInstance()->KeyPressing('D'))
	{
		CScrollManager::GetInstance()->SetScrollX(-m_fSpeed);
	}

	if (CKeyManager::GetInstance()->KeyDown('V'))
	{
		CTileManager::GetInstance()->SaveTile();
	}

	if (CKeyManager::GetInstance()->KeyDown('B'))
	{
		CTileManager::GetInstance()->LoadTile();
	}

	if (CKeyManager::GetInstance()->KeyDown(VK_TAB))
	{
		m_iNowRoom = (m_iNowRoom +1 ) % ROOM_END;
	}

	if (CKeyManager::GetInstance()->KeyDown(VK_F1))
	{
		m_eBrush_State = Brush_Type::COLLISION;
	}
	if (CKeyManager::GetInstance()->KeyDown(VK_F2))
	{
		m_eBrush_State = Brush_Type::INTERACTION;
	}
	if (CKeyManager::GetInstance()->KeyPressing(VK_RBUTTON))
	{
		POINT pt{};
		GetCursorPos(&pt);
		ScreenToClient(g_hWnd, &pt);

		pt.x -= (int)CScrollManager::GetInstance()->GetScrollX();
		pt.y -= (int)CScrollManager::GetInstance()->GetScrollY();

		CTileManager::GetInstance()->PickingTile(pt, 0);
	}


	if (CKeyManager::GetInstance()->KeyPressing(VK_LBUTTON))
	{
		POINT pt{};
		int iOption = (int)m_eBrush_State;
		GetCursorPos(&pt);
		ScreenToClient(g_hWnd, &pt);

		pt.x	-=		(int)CScrollManager::GetInstance()->GetScrollX();
		pt.y	-=		(int)CScrollManager::GetInstance()->GetScrollY();

		CTileManager::GetInstance()->PickingTile(pt, iOption);
	}
}

void CEdit::ChangeScreen()
{
	switch (m_iNowRoom)
	{
	case (int)ROOM_TUTORIAL:
		m_pScreenKey = L"Edit_Tutorial";
		break;

	case (int)ROOM_PUZZLE_1:
		m_pScreenKey = L"Edit_Puzzle_1";
		break;

	case (int)ROOM_PUZZLE_2:
		m_pScreenKey = L"Edit_Puzzle_2";
		break;

	case (int)ROOM_FIGHT:
		m_pScreenKey = L"Edit_Fight";
		break;

	case (int)ROOM_BOSS:
		m_pScreenKey = L"Edit_Boss";
		break;
	}
	CTileManager::GetInstance()->SetRoom((Room_ID)m_iNowRoom);
}
