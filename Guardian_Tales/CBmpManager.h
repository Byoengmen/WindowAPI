#pragma once
#include "CSingleton.h"
#include "CMyBmp.h"

class CBmpManager : public CSingleton<CBmpManager>
{
	friend CSingleton<CBmpManager>;
private:
	CBmpManager() = default;
	~CBmpManager();

public:
	void	InserBmp(const TCHAR* pFilePath, const TCHAR* pImageKey);
	HDC		FindImage(const TCHAR* pImageKey);
	void	Release();

private:
	std::map<const TCHAR*, CMyBmp*>		m_mapBit;
};

