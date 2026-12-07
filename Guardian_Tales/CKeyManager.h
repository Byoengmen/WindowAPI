#pragma once
#include "CSingleton.h"
#include "Define.h"
class CKeyManager : public CSingleton<CKeyManager>
{
	friend CSingleton<CKeyManager>;
private:
	CKeyManager();
	~CKeyManager() = default;

public:
	bool	KeyPressing(int iKey);
	bool	KeyDown(int iKey);
	bool	KeyUp(int iKey);

public:
	void	KeyUpdate();

private:
	bool	m_bKeyState[VK_MAX];
};

