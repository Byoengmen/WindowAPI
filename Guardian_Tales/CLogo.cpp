#include "pch.h"
#include "CLogo.h"
#include "CBmpManager.h"
#include "CSceneManager.h"
#include "CKeyManager.h"

CLogo::~CLogo()			{ Release(); }

void CLogo::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/Logo.bmp", L"Logo");

}

void CLogo::Update()
{
	if (CKeyManager::GetInstance()->KeyDown(VK_NUMPAD0))
	{
		CSceneManager::GetInstance()->RequestSceneChange(SCENE_TITLE);
		return;
	}
}

void CLogo::LateUpdate()
{}

void CLogo::Render(HDC hDC)
{
	HDC	mLogoDC	=	CBmpManager::GetInstance()->FindImage(L"Logo");
	
	BitBlt(hDC, 0, 0, WINCX, WINCY, mLogoDC, 0, 0, SRCCOPY);
}

void CLogo::Release()
{}
