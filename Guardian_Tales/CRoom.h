#pragma once
#include "Define.h"
#include "CTile.h"
class CRoom
{
protected:
	CRoom();

public:
	virtual ~CRoom() = default;

	virtual		void	Initialize()	PURE;
	virtual		int		Update()		PURE;
	virtual		void	LateUpdate()	PURE;
	virtual		void	Render(HDC hDC)	PURE;
	virtual		void	Release()		PURE;
	
public:

public:
	virtual		void	Enter()			PURE;
	virtual		void	Exit()			PURE;

	std::vector<CTile*>		m_vecTile;
};

