#pragma once
#include "CRoom.h"
class CPuzzle_1 : public CRoom
{
public:
	CPuzzle_1();
	virtual ~CPuzzle_1();

public:
	void		Initialize()		override;
	int			Update()			override;
	void		LateUpdate()		override;
	void		Render(HDC hDC)		override;
	void		Release()			override;

public:
	void		Enter()		override;
	void		Exit()		override;

private:
	void		Set_Object();

	void		Update_Scene();

private:
	int			m_iScene;

	const float NPC_WAIT_X	 = 64 * 20 + 32;
	const float NPC_WAIT_Y	 = SCREEN_MAX_Y / 2;
	const float DRILL_DROP_X = NPC_WAIT_X + 100.f;
	const float DRILL_DROP_Y = NPC_WAIT_Y;
};


// 1. TileManager의 vecTile을 ROOM 사이즈만큼 배열로 가지게 하고, 룸마다 타일 vec 나누기.				-
// 2. Puzzle_1 맵 통맵 만들기 + 씬전환 구현하기.		
// 3. 에디터 Tab키로 방마다 타일 깔 수 있게 제어하기 + LoadTile시 모든 Room의 타일 불러들이기.
// 4. Puzzle_1방이지만, 우선적으로 몬스터와의 전투로직 구현하기 ( 공격 시 충돌, 피격 시 무적, 플레이어 or 몬스터 죽음. )