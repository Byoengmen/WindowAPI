#include "pch.h"
#include "COver.h"
#include "CBmpManager.h"
#include "CKeyManager.h"
#include "CSceneManager.h"
#include "CSoundManager.h"


COver::COver()
{}

COver::~COver()			{ Release(); }

void COver::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/GAME_OVER.bmp", L"Game_Over");
	CSoundManager::GetInstance()->StopAll();
	CSoundManager::GetInstance()->PlaySound(L"Game_Over.wav", SOUND_SYSTEM, 0.1f);
}

void COver::Update()
{
	if (CKeyManager::GetInstance()->KeyDown(VK_RETURN) ||
		CKeyManager::GetInstance()->KeyDown(VK_RBUTTON) ||
		CKeyManager::GetInstance()->KeyDown(VK_LBUTTON))
	{
		CSceneManager::GetInstance()->RequestSceneChange(SCENE_TITLE);
		return;
	}
}

void COver::LateUpdate()
{}

void COver::Render(HDC hDC)
{
	HDC hClear = CBmpManager::GetInstance()->FindImage(L"Game_Over");

	GdiTransparentBlt(
		hDC,
		WINCX / 2 - 344 / 2,
		WINCY / 2 - 64 / 2,
		344, 64,
		hClear,
		0, 0,
		344, 64,
		RGB(255, 0, 255)
	);
}

void COver::Release()
{}
