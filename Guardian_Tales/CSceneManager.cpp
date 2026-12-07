#include "pch.h"
#include "CSceneManager.h"
#include "CScene.h"
#include "CLogo.h"
#include "CTitle.h"
#include "CInGame.h"
#include "CEdit.h"
#include "CClear.h"
#include "COver.h"

CSceneManager::CSceneManager() : m_pScene(nullptr), m_eCurScene(SCENE_END), m_ePreScene(SCENE_END), m_eNextScene(SCENE_END)
{}

CSceneManager::~CSceneManager()		{ Release(); }

void CSceneManager::Initialize()
{

}

void CSceneManager::Update()
{
	m_pScene->Update();
}

void CSceneManager::LateUpdate()
{
	m_pScene->LateUpdate();
}

void CSceneManager::Render(HDC hDC)
{
	m_pScene->Render(hDC);
}

void CSceneManager::Release()
{
	Safe_Delete<CScene*>(m_pScene);
}

void CSceneManager::SceneChange(Scene_ID eID)
{
	if (m_eCurScene == eID)
	{
		return;
	}
	Safe_Delete<CScene*>(m_pScene);

	switch (eID)
	{
	case Scene_ID::SCENE_LOGO:
		m_pScene = new CLogo;
		break;
	case Scene_ID::SCENE_TITLE:
		m_pScene = new CTitle;
		break;

	case Scene_ID::SCENE_EDIT:
		m_pScene = new CEdit;
		break;

	case Scene_ID::SCENE_INGAME:
		m_pScene = new CInGame;
		break;

	case Scene_ID::SCENE_CLEAR:
		m_pScene = new CClear;
		break;

	case Scene_ID::SCENE_OVER:
		m_pScene = new COver;
		break;

	}

	if (m_pScene == nullptr)
	{
		return;
	}

	m_eCurScene = eID;
	m_pScene->Initialize();
}

void CSceneManager::ApplySceneChange()
{
	if (m_eNextScene != SCENE_END)
	{
		Scene_ID	Temp	=	m_eNextScene;
		m_eNextScene = SCENE_END;
		SceneChange(Temp);
	}
}
