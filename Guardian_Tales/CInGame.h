#pragma once
#include "CScene.h"
class CInGame : public CScene
{
	enum class Mod {NORMAL, SCREENSHOT, DEBUG, MOD_END};
public:
	CInGame();
	virtual ~CInGame();

	void	Initialize()		override;
	void	Update()			override;
	void	LateUpdate()		override;
	void	Render(HDC hDC)		override;
	void	Release()			override;

public:
	int		GetMod();

private:
	void	InputKey();

private:
	Mod		m_eState;
};

