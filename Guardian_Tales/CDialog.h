#pragma once
#include "CUI.h"
class CDialog : public CUI
{
	struct DialogLine
	{
		const WCHAR* pSpeaker;
		const WCHAR* pText;
	};

public:
	CDialog();
	virtual ~CDialog();

public:
	void Initialize() override;

	void Update() override;

	void LateUpdate() override;

	void Render(HDC hDC) override;

	void Release() override;

public:
	void	Open(SCRIPT_ID eID);
	void	Close();

public:
	bool	GetActive()		{return m_bActive;}
	
private:
	bool					m_bActive;
	SCRIPT_ID				m_eID;
	int						m_iNowScriptNum;
	int						m_iCharCount;
	ULONGLONG				m_tLastTime;

	std::vector<DialogLine>	m_vecLines;

	HFONT					m_hFont;
	HFONT					m_hNameFont;

	static const int		CHAR_TERM = 40;
};

