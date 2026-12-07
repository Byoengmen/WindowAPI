#pragma once
#include "CSingleton.h"

class CTile;

class CTileManager : public CSingleton<CTileManager>
{
	friend CSingleton<CTileManager>;

private:
	CTileManager();
	~CTileManager();

public:
	void		Initialize();
	void		Update();
	void		LateUpdate();
	void		Render(HDC hDC);
	void		Release();

public:
	std::vector<CTile*>&		GetTileVector()			{ return m_vecTile[m_eNowRoom]; }

public:
	void						SetRoom(Room_ID eID)	{ m_eNowRoom = eID; }

public:
	void		PickingTile(POINT ptMouse, int iOption);

	void		SaveTile();
	void		LoadTile();

private:
	std::vector<CTile*>		m_vecTile[ROOM_END];

	Room_ID					m_eNowRoom;
};

