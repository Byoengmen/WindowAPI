#include "pch.h"
#include "CMenu_Button.h"
#include "CBmpManager.h"
#include "CSceneManager.h"
#include "CKeyManager.h"

CMenu_Button::CMenu_Button() : m_iDrawID(0), m_pFrameKey(nullptr)
{

}

CMenu_Button::~CMenu_Button()		{ Release(); }

void CMenu_Button::Initialize()
{
	m_tInfo.fScaleX = 188.f;
	m_tInfo.fScaleY = 32.f;

	
}

void CMenu_Button::Update()
{
	m_tRect.left	= long(m_tInfo.fPosX - (m_tInfo.fScaleX / 2.f));
	m_tRect.top		= long(m_tInfo.fPosY - (m_tInfo.fScaleY / 2.f));
	m_tRect.right	= long(m_tInfo.fPosX + (m_tInfo.fScaleX / 2.f));
	m_tRect.bottom	= long(m_tInfo.fPosY + (m_tInfo.fScaleY / 2.f));
}

void CMenu_Button::LateUpdate()
{
	POINT ptMouse{};
	GetCursorPos(&ptMouse);

	ScreenToClient(g_hWnd, &ptMouse);

	if (PtInRect(&m_tRect, ptMouse))
	{
		if (CKeyManager::GetInstance()->KeyDown(VK_LBUTTON))
		{
			if (!lstrcmp(L"Game_Start", m_pFrameKey))
			{
				CSceneManager::GetInstance()->RequestSceneChange(SCENE_INGAME);
			}
			else if (!lstrcmp(L"Editor", m_pFrameKey))
			{
				CSceneManager::GetInstance()->RequestSceneChange(SCENE_EDIT);
			}
			else if (!lstrcmp(L"Exit", m_pFrameKey))
			{
				DestroyWindow(g_hWnd);
			}
			return;
		}

		m_iDrawID = 1;
	}

	else
		m_iDrawID = 0;
}

void CMenu_Button::Render(HDC hDC)
{
	HDC hMemDC = CBmpManager::GetInstance()->FindImage(m_pFrameKey);

	GdiTransparentBlt(hDC,
		(int)m_tRect.left,
		(int)m_tRect.top,
		(int)m_tInfo.fScaleX,
		(int)m_tInfo.fScaleY,
		hMemDC,
		0,
		m_iDrawID * (INT)m_tInfo.fScaleY,
		(INT)m_tInfo.fScaleX,
		(INT)m_tInfo.fScaleY, // 복사할 이미지의 가로, 세로 사이즈
		RGB(255, 0, 255));
}

void CMenu_Button::Release()
{}
