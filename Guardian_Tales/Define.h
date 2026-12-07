#pragma once
#include "pch.h"

#pragma region define

#define		WINCX			1280
#define		WINCY			720

#define		SCREEN_MAX_X	(TILE_SCALE_X * TILE_MAX_X)
#define		SCREEN_MAX_Y	(TILE_SCALE_Y * TILE_MAX_Y)

#define		VK_MAX			0xff

#define		PI				3.141592f
#define		g				9.8f

#define		PURE			= 0

#define		NOEVENT			0
#define		DEAD			1

#define		TILE_SCALE_X	64
#define		TILE_SCALE_Y	64

#define		TILE_MAX_X		32
#define		TILE_MAX_Y		32

#pragma endregion

#pragma region extern

extern HWND g_hWnd;
	
#pragma endregion

#pragma region Enum

enum Object_ID
{
	OBJECT_PLAYER,
	OBJECT_MONSTER,
	OBJECT_NPC,
	OBJECT_BOSS,

	OBJECT_BLOCK,
	OBJECT_ROCK,
	OBJECT_BUTTON,
	OBJECT_GATE,
	OBJECT_MONUMENT,

	OBJECT_BOMB,
	OBJECT_ARROW,

	OBJECT_ITEM,
	OBJECT_EFFECT,
	OBJECT_UI,

	OBJECT_END
};

enum Item_ID
{
	ITEM_BOW,
	ITEM_DRILL,
	ITEM_STAR_PIECE,
	ITEM_PURPLE_COIN,
	ITEM_COSTUME,
	ITEM_SWORD,
	ITEM_RIFLE,
	
	ITEM_END
};

enum Render_ID
{
	RENDER_BACKGROUND,
	RENDER_OBJECT,
	RENDER_EFFECT,
	RENDER_UI,

	RENDER_END
};

enum Scene_ID
{
	SCENE_LOGO,
	SCENE_TITLE,
	SCENE_EDIT,
	SCENE_INGAME,
	SCENE_CLEAR,
	SCENE_OVER,

	SCENE_END
};

enum Room_ID 
{
	ROOM_TUTORIAL,
	ROOM_PUZZLE_1,
	ROOM_PUZZLE_2,
	ROOM_FIGHT,
	ROOM_BOSS,

	ROOM_END
};

enum Effect_ID
{
	FX_DUST,
	FX_DEBRIS,
	FX_SPARKLE,

	FX_DAMAGE,

	FX_SLASH_1,
	FX_SLASH_2,
	FX_THRUST,

	FX_SPAWN,
	FX_EXPLOSION,

	FX_END
};

enum UI_ID
{
	UI_MAP,
	UI_VIRTUAL_PAD,
	UI_ITEM_COUNT,
	UI_PLAYER_HP,
	UI_PLAYER_PROFILE,
	UI_MONSTER_HP,
	UI_BOSS_HP,
	UI_INVENTORY,
	UI_WAVE,
	UI_DIALOG,
	UI_QUEST,

	UI_END
};

enum SCRIPT_ID 
{ 
	TEST, 
	TEST2, 

	TUTORIAL,
	PUZZLE, 
	QUEST, 
	QUEST_CLEAR, 
	BOSS_DOOR, 
	ENDING_1, 
	ENDING_2, 
	ENDING_3, 

	SCRIPT_END
};

enum CHANNELID 
{ 
	SOUND_BGM,
	SOUND_PLAYER_EFFECT,
	SOUND_MONSTER_EFFECT,
	SOUND_INTERACT_EFFECT,
	SOUND_ITEM,

	SOUND_PLAYER_MOVE,
	SOUND_UI,
	SOUND_NPC,
	SOUND_SIREN,
	SOUND_SYSTEM,

	SOUND_END
};

enum ActionType 
{ 
	CRUSH,
	PUSH,
	TALK,

	ACT_END
};

enum class Direction
{
	FRONT,
	BACK,
	LEFT,
	RIGHT
};


#pragma endregion

#pragma region struct

typedef struct tagINFO
{
	float	fPosX,		fPosY;
	float	fScaleX,	fScaleY;
}INFO;

typedef struct tagFRAME
{
	int		iStart;
	int		iEnd;
	int		iMotion_Number;

	ULONGLONG	dwMotion_Speed;
	ULONGLONG	dwTime;
}FRAME;

typedef	struct tagSTATUSSTATE_END
{
	float	fHP;
	float	fMaxHP;
	float	fAtk;
	float	fSpeed;
}STAT;

typedef struct tagWAVEINFO
{
	int			iMonster_Count;
	int			iSpawn_Count;

	ULONGLONG	dwSpawn_Term;
	ULONGLONG	dwWave_Term;
}WAVE;

#pragma endregion

#pragma region Utility_Function

template <typename T>
void	Safe_Delete(T& p)
{
	if (p)
	{
		delete p;
		p = nullptr;
	}
}

static void Rectangle_Brush(HDC hDC, RECT rc, int Red, int Green, int Blue, int iScrollX = 0, int iScrollY = 0)
{
	HBRUSH Brush = CreateSolidBrush(RGB(Red, Green, Blue));

	auto Old_Brush = SelectObject(hDC, Brush);

	Rectangle(hDC, rc.left + iScrollX, rc.top + iScrollY, rc.right + iScrollX, rc.bottom + iScrollY);

	SelectObject(hDC, Old_Brush);

	DeleteObject(Brush);
}

static void Ellipse_Brush(HDC hDC, RECT rc, int Red, int Green, int Blue, int iScrollX = 0, int iScrollY = 0)
{
	HBRUSH Brush = CreateSolidBrush(RGB(Red, Green, Blue));

	auto Old_Brush = SelectObject(hDC, Brush);

	Ellipse(hDC, rc.left + iScrollX, rc.top + iScrollY, rc.right + iScrollX, rc.bottom + iScrollY);

	SelectObject(hDC, Old_Brush);

	DeleteObject(Brush);
}


#pragma endregion

#pragma region Functor

struct tagDelete
{
	template<typename T>
	void	operator()(T& p)
	{
		if (p)
		{
			delete p;
			p = nullptr;
		}
	}
};

struct tagDeleteMap
{
	template<typename T>
	void operator()(T& MyPair)
	{
		if (MyPair.second)
		{
			delete MyPair.second;
			MyPair.second = nullptr;
		}
	}
};

struct tagFinder
{
	tagFinder(const TCHAR* pString) : m_pString(pString) {}

	template<typename T>
	bool operator()(T& rObj)
	{
		return !lstrcmp(m_pString, rObj.first);
	}

	const TCHAR* m_pString;
};

#pragma endregion
