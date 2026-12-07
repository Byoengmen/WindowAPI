#pragma once
#include "CSingleton.h"
class CScrollManager : public CSingleton<CScrollManager>
{
	enum class Scroll_State
	{
		// 에디터에 쓸 스크롤값
		// 인게임에 쓸 스크롤값
		// 똥쌀때 쓸 스크롥밧

	};
	friend CSingleton<CScrollManager>;
private:
	CScrollManager();
	~CScrollManager() = default;

public:
	float	GetScrollX()			{return m_fScrollX;}
	float	GetScrollY()			{return m_fScrollY;}

public:
	void	SetScrollX(float fX)	{ m_fScrollX += fX; }
	void	SetScrollY(float fY)	{ m_fScrollY += fY; }

public:
	void	Initialize(float fPosX, float fPosY)		{ m_fScrollX = fPosX; m_fScrollY = fPosY; }

public:
	void	ScrollLock();

private:
	float	m_fScrollX;
	float	m_fScrollY;


};