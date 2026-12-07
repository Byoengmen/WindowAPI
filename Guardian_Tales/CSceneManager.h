#pragma once
#include "CSingleton.h"

class CScene;

class CSceneManager : public CSingleton<CSceneManager>
{
	friend CSingleton<CSceneManager>;

private:
	CSceneManager();
	~CSceneManager();

public:
	void		Initialize();
	void		Update();
	void		LateUpdate();
	void		Render(HDC hDC);
	void		Release();

public:
	void		SceneChange(Scene_ID eID);

	void		RequestSceneChange(Scene_ID eID)	{ m_eNextScene = eID; }
	void		ApplySceneChange();

	CScene*		GetScene()		{return m_pScene;}

private:
	CScene*		m_pScene;

	Scene_ID	m_eCurScene;
	Scene_ID	m_ePreScene;
	Scene_ID	m_eNextScene;
};

