#pragma once
#include "CTile.h"
class CInteraction_Tile : public CTile
{
public:
	CInteraction_Tile() = default;
	virtual ~CInteraction_Tile();

public:
	void		Initialize()		override;
	void		Update()			override;
	void		LateUpdate()		override;
	void		Render(HDC hDC)		override;
	void		Release()			override;
};

