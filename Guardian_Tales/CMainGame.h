#pragma once
#include "CSingleton.h"

class CMainGame
{
public:
	CMainGame();
	~CMainGame();

public:
	void	Initialize();
	void	Update();
	void	LateUpdate();
	void	Render();
	void	Release();

private:
	HDC			m_hDC;

	LONGLONG	m_dwTime;
	int			m_iFPS;
	TCHAR		m_szFPS[32];
};

