#pragma once

#include "CObject.h"
#include "CBlock.h"
#include "CTile.h"
#include "CUI.h"
#include "CRoom.h"
#include "CHp_Bar.h"
#include "CItem.h"
#include "CEffect.h"


template<typename T>
class CAbstractFactory
{
public:
	CAbstractFactory() {}
	~CAbstractFactory() {}

public:
	static CObject* Create_Object()
	{
		CObject* pObj = new T;
		pObj->Initialize();
		return pObj;
	}

	static CObject* Create_Object(float fPosX, float fPosY, float fAngle = 0.f)
	{
		CObject* pObj = new T;
		pObj->Initialize();
		pObj->SetInfo_Pos(fPosX, fPosY);
		return pObj;
	}

	static CInteractable_Object* Create_Interactable_Object(float fPosX, float fPosY, int iOption = -1)
	{
		CInteractable_Object* pObj = new T;
		pObj->Initialize();
		pObj->SetInfo_Pos(fPosX, fPosY);
		if (iOption != -1)
		{
			static_cast<CBlock*>(pObj)->SetOption(iOption);
		}
		return pObj;
	}

	static CItem* Create_Item(float fPosX, float fPosY, Item_ID eID)
	{
		CItem* pObj = new T;
		pObj->Initialize();
		pObj->SetInfo_Pos(fPosX, fPosY);
		pObj->SetID(eID);
		return pObj;
	}

	static CTile* Create_Tile(float fPosX, float fPosY)
	{
		CTile* pTile	=	new T;
		pTile->Initialize();
		pTile->SetInfo_Pos(fPosX, fPosY);
		return pTile;
	}

	static CUI* Create_UI(UI_ID eID = UI_END ,float fPosX = NULL, float fPosY = NULL)
	{
		CUI* pUI = nullptr;

		if (eID != UI_END)
		{
			pUI = new CHp_Bar(eID);
		}
		else
		{
			pUI = new T;
		}
		pUI->Initialize();
		if (!(fPosX == NULL && fPosY == NULL))
		{
			pUI->SetPos(fPosX, fPosY);
		}
		return pUI;
	}

	static CRoom* Create_Room()
	{
		CRoom* pRoom = new T;
		pRoom->Initialize();
		return pRoom;
	}

	static CEffect* Create_FX(Effect_ID eID, float fPosX = NULL, float fPosY = NULL)
	{
		CEffect* pFX = new T;
		pFX->Initialize();
		pFX->SetID(eID);
		if (!(fPosX == NULL && fPosY == NULL))
		{
			pFX->SetInfo_Pos(fPosX, fPosY);
		}
		return pFX;
	}

};

