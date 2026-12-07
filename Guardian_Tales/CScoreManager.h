#pragma once
#include "CSingleton.h"

class CScoreManager : public CSingleton<CScoreManager>
{
	friend CSingleton<CScoreManager>;

private:
	CScoreManager() : m_iStar(0), m_iCoin(0) {}
	~CScoreManager() = default;

public:
	static constexpr int STAR_MAX = 3;
	static constexpr int COIN_MAX = 7;
	static constexpr int STAR_SCORE = 1000;
	static constexpr int COIN_SCORE = 100;

	void	Set(int iStar, int iCoin) { m_iStar = iStar; m_iCoin = iCoin; }

	int		GetStar()		const { return m_iStar; }
	int		GetCoin()		const { return m_iCoin; }
	int		GetStarScore()	const { return m_iStar * STAR_SCORE; }
	int		GetCoinScore()	const { return m_iCoin * COIN_SCORE; }
	int		GetTotal()		const { return GetStarScore() + GetCoinScore(); }

	wchar_t	GetGrade() const
	{
		int iTotal = GetTotal();

		if (iTotal >= STAR_MAX * STAR_SCORE + COIN_MAX * COIN_SCORE)	return L'S';
		if (iTotal >= 3000)												return L'A';
		if (iTotal >= 2000)												return L'B';
		return L'C';
	}

private:
	int		m_iStar;
	int		m_iCoin;
};