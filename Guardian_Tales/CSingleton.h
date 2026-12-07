#pragma once
#include "Define.h"

template <typename T>
class CSingleton
{
protected:
	CSingleton() = default;

public:
	virtual ~CSingleton() = default;
	CSingleton(const CSingleton& rhs) = delete;
	CSingleton(CSingleton&& rhs) = delete;
	CSingleton& operator=(const CSingleton& rhs) = delete;
	CSingleton& operator=(CSingleton&& rhs) = delete;

public:
	static	T*	GetInstance()
	{
		if (m_pInstance == nullptr)
		{
			m_pInstance = new T;
		}
		return m_pInstance;
	}

	static	void	DestroyInstance()
	{
		if (m_pInstance != nullptr)
		{
			delete m_pInstance;
			m_pInstance = nullptr;
		}
	}

private:
	static	inline	T*	m_pInstance = nullptr;
};

