#pragma once

#include "CObject.h"
#include "CTile.h"

class CPlayer;
class CInteractable_Object;

using namespace std;

class CCollisionManager 
{
public:
	static	void	CollisionTile(list<CObject*>& pObject, vector<CTile*>& pTile);

	static	void	InteractionTile(list<CObject*>& pObject, vector<CTile*>& pTile);

	static	void	CollisionHitBox(list<CObject*>& pObject_1, list<CObject*>& pObject_2);
	
	static	void	InteractionObject(list<CObject*>& pObject, list<CObject*>& pInter);

	static	bool	CollisionTargetPos(vector<CTile*>& pTile, RECT tTarget);

	static	void	CollisionPush(list<CObject*>& pPlayer, list<CObject*>& pBoss);


private:
	static	bool	CheckRect(CObject* pObject, CTile* pTile, float* pWidth, float* pHeight);

	static	bool	CheckRect(CObject* pObject, CObject* pTile, float* pWidth, float* pHeight);

	static	bool	CheckInteractedRect(CPlayer* pPlayer, CInteractable_Object* pInter);

};

