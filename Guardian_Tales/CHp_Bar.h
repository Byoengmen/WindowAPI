#pragma once
#include "CUI.h"

class CObject;

class CHp_Bar : public CUI 
{
public:
	CHp_Bar();
	CHp_Bar(UI_ID eID);
	virtual ~CHp_Bar();

public:
	void	Initialize()	override;
	void	Update()		override;
	void	LateUpdate()	override;
	void	Render(HDC hDC) override;
	void	Release()		override;

private:
	UI_ID		m_eID;

	float		m_fPrevRatio;
	float		m_fDelayRatio;
	ULONGLONG	m_tHitTime;
	HFONT		m_hFont;
};

