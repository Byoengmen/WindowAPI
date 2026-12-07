#pragma once
#include "CInteractable_Object.h"
class CRock : public CInteractable_Object
{
public:
	CRock();
	virtual ~CRock();

public:
	void Update_HitBox() override;
	void Initialize() override;
	int Update() override;
	void LateUpdate() override;
	void Render(HDC hDC) override;
	void Release() override;
	void Interact(Direction eDir) override;

public:
	bool	GetTouch() { return m_bTouch; }
	void	ClearTouch() { m_bTouch = false; }

private:
	bool	m_bTouch;
};

