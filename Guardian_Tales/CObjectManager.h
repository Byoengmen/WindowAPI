#pragma once
#include "CSingleton.h"
#include "Define.h"

#include "CPlayer.h"

#include "CMonster.h"
#include "CGoblin.h"
#include "CBoss.h"

#include "CInteractable_Object.h"
#include "CBlock.h"

class CObject;

class CObjectManager : public CSingleton<CObjectManager>
{
	friend CSingleton<CObjectManager>;

private:
	CObjectManager() = default;
	~CObjectManager();

public:
	void	Initialize();
	void	Update();
	void	LateUpdate();
	void	Render(HDC hDC);
	void	Release();
	
public:
	void	Add_Object(Object_ID eID, CObject* pObject); // ID에 Object push.back
	void	Delete_Object();
	void	Delete_Object(Object_ID eID); // ID 입력시 Object_list에 해당 ID 오브젝트 전체 삭제.

public:
	std::list<CObject*>*	GetList()	{ return m_Object_list; }

private:
	std::list<CObject*>		m_Object_list[OBJECT_END];	// 오브젝트별로 보관
	std::list<CObject*>		m_Render_list[RENDER_END];	// 렌더 순서대로 랜더

};

