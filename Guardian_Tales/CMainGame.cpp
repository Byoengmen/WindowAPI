#include "pch.h"
#include "CMainGame.h"
#include "Define.h"
#include "CKeyManager.h"
#include "CBmpManager.h"
#include "CObjectManager.h"
#include "CScrollManager.h"
#include "CRoomManager.h"
#include "CSceneManager.h"
#include "CTileManager.h"
#include "CUIManager.h"
#include "CSoundManager.h"
#include "CQuestManager.h"

CMainGame::CMainGame() : m_dwTime(GetTickCount64()), m_iFPS(0), m_hDC(nullptr)
{
	ZeroMemory(&m_szFPS, sizeof(m_szFPS));
}

CMainGame::~CMainGame()			{ Release(); }

void CMainGame::Initialize()	
{ 
	m_hDC = GetDC(g_hWnd); 

	srand(unsigned(time(NULL)));

	CBmpManager::GetInstance()->InserBmp(L"../Resource/BackGround.bmp", L"Back");
	CSoundManager::GetInstance()->Initialize();
	CSceneManager::GetInstance()->SceneChange(SCENE_LOGO);
}

void CMainGame::Update()
{
	CSceneManager::GetInstance()->ApplySceneChange();
	CSceneManager::GetInstance()->Update();
}

void CMainGame::LateUpdate()
{
	CSceneManager::GetInstance()->LateUpdate();
	CKeyManager::GetInstance()->KeyUpdate();
	CScrollManager::GetInstance()->ScrollLock();
}

void CMainGame::Render()
{
	++m_iFPS;

	//if (m_dwTime + 1000 < GetTickCount64())
	//{
	//	std::cout << "FPS : " << m_iFPS << std::endl;

	//	m_dwTime = GetTickCount64();
	//	m_iFPS = 0;
	//}
	//if (m_dwTime + 1000 < GetTickCount64())
	//{
	//	swprintf_s(m_szFPS, L"FPS : %d", m_iFPS);
	//	/*TextOut(m_hDC, 100, 100, m_szFPS, lstrlen(m_szFPS));*/
	//	SetWindowText(g_hWnd, m_szFPS);

	//	m_dwTime = GetTickCount64();
	//	m_iFPS = 0;
	//}

	HDC	hBackGroundDC	=	CBmpManager::GetInstance()->FindImage(L"Back");

	CSceneManager::GetInstance()->Render(hBackGroundDC);

	BitBlt(m_hDC, 0, 0, WINCX, WINCY, hBackGroundDC, 0, 0, SRCCOPY);

}

void CMainGame::Release()
{

	CKeyManager::DestroyInstance();
	CSceneManager::DestroyInstance();
	CObjectManager::DestroyInstance();
	CRoomManager::DestroyInstance();
	CScrollManager::DestroyInstance();
	CBmpManager::DestroyInstance();
	CTileManager::DestroyInstance();
	CUIManager::DestroyInstance();
	CSoundManager::DestroyInstance();
	CQuestManager::DestroyInstance();

	ReleaseDC(g_hWnd, m_hDC);
}
