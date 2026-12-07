#pragma once
#include "CSingleton.h"
class CUI;

class CUIManager : public CSingleton<CUIManager>
{
	friend CSingleton<CUIManager>;

private:
	CUIManager();
	~CUIManager();

public:
	void		Initialize();
	void		Update();
	void		LateUpdate();
	void		Render(HDC hDC);
	void		Release();

public:
	void		Add_UI(UI_ID eID, CUI* pUI);

public:
	CUI*		GetUI(UI_ID eID);

private:
	std::vector<CUI*>		m_vecUI[UI_END];

	
};

