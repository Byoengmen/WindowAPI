#pragma once
#include "CScene.h"
#include "CUI.h"
class CTitle : public CScene
{
public:
	CTitle();
	virtual ~CTitle();

public:
	void	Initialize()		override;
	void	Update()			override;
	void	LateUpdate()		override;
	void	Render(HDC hDC)		override;
	void	Release()			override;

private:
	CUI*	m_UI[3];
};

