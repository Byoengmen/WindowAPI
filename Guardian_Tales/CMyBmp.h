#pragma once
#include "Define.h"
class CMyBmp
{
public:
	CMyBmp() = default;
	~CMyBmp();

public:
	HDC			GetMemDC()	{return m_hMemDC;}

public:
	void		LoadBmp(const TCHAR* pFilePath);
	void		Release();

private:
	HDC			m_hMemDC;
	HBITMAP		m_hBitmap;
	HBITMAP		m_hOldBmp;
};

