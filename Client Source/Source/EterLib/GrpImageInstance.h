#pragma once

#include "GrpImage.h"
#include "GrpIndexBuffer.h"
#include "GrpVertexBufferDynamic.h"
#include "Pool.h"
#include "../UserInterface/Locale_inc.h"

class CGraphicImageInstance
{
public:
	static DWORD Type();
	BOOL IsType(DWORD dwType);

public:
	CGraphicImageInstance();
	virtual ~CGraphicImageInstance();

	void Destroy();

#if defined(ENABLE_CLIP_MASK)
	void Render(RECT* pClipRect = NULL);
#else
	void Render();
#endif
	void RenderCoolTime(float fCoolTime);

	void SetDiffuseColor(float fr, float fg, float fb, float fa);
	void SetPosition(float fx, float fy);
	void SetImagePointer(CGraphicImage* pImage);
	void ReloadImagePointer(CGraphicImage* pImage);
	bool IsEmpty() const;

	int GetWidth();
	int GetHeight();

	CGraphicTexture* GetTexturePointer();
	const CGraphicTexture& GetTextureReference() const;
	CGraphicImage* GetGraphicImagePointer();

	bool operator == (const CGraphicImageInstance& rhs) const;

#if defined(ENABLE_GROWTH_PET_SYSTEM)
	void SetScale(float fx, float fy);
	void SetScale(D3DXVECTOR2 v2Scale);
	const D3DXVECTOR2& GetScale() const;
	void SetScalePercent(uint8_t byPercent);
	void SetScalePivotCenter(bool bScalePivotCenter);
#endif
	void LeftRightReverse();

protected:
	void Initialize();

#if defined(ENABLE_CLIP_MASK)
	virtual void OnRender(RECT* pClipRect);
#else
	virtual void OnRender();
#endif
	virtual void OnSetImagePointer();
	virtual void OnRenderCoolTime(float fCoolTime);

	virtual BOOL OnIsType(DWORD dwType);

protected:
	D3DXCOLOR m_DiffuseColor;
	D3DXVECTOR2 m_v2Position;
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	D3DXVECTOR2 m_v2Scale;
	bool m_bScalePivotCenter;
#endif
	bool m_bLeftRightReverse;
	CGraphicImage::TRef m_roImage;

public:
	static void CreateSystem(UINT uCapacity);
	static void DestroySystem();

	static CGraphicImageInstance* New();
	static void Delete(CGraphicImageInstance* pkImgInst);

	static CDynamicPool<CGraphicImageInstance> ms_kPool;
};
