#pragma once
#include "CScene.h"
class CLogo :public CScene
{
public:
    CLogo() = default;
    virtual ~CLogo();

public:
    void    Initialize()        override;
    void    Update()            override;
    void    LateUpdate()        override;
    void    Render(HDC hDC)     override;
    void    Release()           override;
};

