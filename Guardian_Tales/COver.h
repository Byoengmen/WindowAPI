#pragma once
#include "CScene.h"
class COver :
    public CScene
{
public:
    COver();
    virtual ~COver();

public:
    void Initialize() override;
    void Update() override;
    void LateUpdate() override;
    void Render(HDC hDC) override;
    void Release() override;
};

