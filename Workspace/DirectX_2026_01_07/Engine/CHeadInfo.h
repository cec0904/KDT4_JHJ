#pragma once
#include "CUserWidget.h"
#include "CTextBlock.h"

BEGIN(Engine)
class CHeadInfo : public CUserWidget
{
    friend class CSceneUIManager;

public:
    CHeadInfo();
    virtual ~CHeadInfo();

protected:
    CSharedPtr<CTextBlock> mNameText;

public:
    virtual bool Init() override;
    virtual void Render(float DeltaTime) override;
    virtual void Render(const FVector3D& Pos) override;

};
END
