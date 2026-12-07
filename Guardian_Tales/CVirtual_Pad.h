#pragma once
#include "CUI.h"
class CVirtual_Pad : public CUI
{
	enum PadType { DIR_PAD, SKILL_KEY, ATTACK_KEY, RUN_KEY, PAD_END};
public:
	CVirtual_Pad() ;
	virtual ~CVirtual_Pad();

public:
	void		Initialize()		override;
	void		Update()			override;
	void		LateUpdate()		override;
	void		Render(HDC hDC)		override;
	void		Release()			override;

private:
	void		InputKey();

private:
	const	INFO	m_tButton_Pos[PAD_END]
	{
		{40,	400,	300,	300},		// DIR
		{910,	300,	200,	200},     // SKILL
		{850,	470,	200,	200},    // ATTACK
		{1050,	480,	200,	200}		// RUN
	};

	RECT	m_tVritual_Pad;

	int		m_iFrameKey[PAD_END];
};

