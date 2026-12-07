#pragma once
#include "CSingleton.h"

class CRoom;

class CRoomManager : public CSingleton<CRoomManager>
{
	friend CSingleton<CRoomManager>;

private:
	CRoomManager();
	~CRoomManager();

public:
	void		Initialize();
	void		Update();
	void		LateUpdate();
	void		Render(HDC hDC);
	void		Release();

public:
	void		ChangeRoom()			{ m_bChangeRoom = true; }

private:
	std::vector<CRoom*>		m_vecRoom;

	Room_ID					m_eNowRoom;

	bool					m_bChangeRoom;
};

