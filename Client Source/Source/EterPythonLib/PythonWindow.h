#pragma once

#include "../EterBase/Utils.h"
#include "../UserInterface/Locale_inc.h"

namespace UI
{
	class CWindow
	{
	public:
		typedef std::list<CWindow*> TWindowContainer;

		static DWORD Type();
		BOOL IsType(DWORD dwType);

		enum EHorizontalAlign
		{
			HORIZONTAL_ALIGN_LEFT = 0,
			HORIZONTAL_ALIGN_CENTER = 1,
			HORIZONTAL_ALIGN_RIGHT = 2,
		};

		enum EVerticalAlign
		{
			VERTICAL_ALIGN_TOP = 0,
			VERTICAL_ALIGN_CENTER = 1,
			VERTICAL_ALIGN_BOTTOM = 2,
		};

		enum EFlags
		{
			FLAG_MOVABLE = (1 << 0),
			FLAG_LIMIT = (1 << 1),
			FLAG_SNAP = (1 << 2),
			FLAG_DRAGABLE = (1 << 3),
			FLAG_ATTACH = (1 << 4),
			FLAG_RESTRICT_X = (1 << 5),
			FLAG_RESTRICT_Y = (1 << 6),
			FLAG_NOT_CAPTURE = (1 << 7),
			FLAG_FLOAT = (1 << 8),
			FLAG_NOT_PICK = (1 << 9),
			FLAG_IGNORE_SIZE = (1 << 10),
			FLAG_RTL = (1 << 11), // Right-to-left
		};

	public:
		CWindow(PyObject* ppyObject);
		virtual ~CWindow();

		void AddChild(CWindow* pWin);

		void Clear();
		void DestroyHandle();
		void Update();
		void Render();

		void SetName(const char* c_szName);
		const char* GetName() { return m_strName.c_str(); }
		void SetSize(long width, long height);
		long GetWidth() { return m_lWidth; }
		long GetHeight() { return m_lHeight; }

		void SetHorizontalAlign(DWORD dwAlign);
		void SetVerticalAlign(DWORD dwAlign);
		void SetPosition(long x, long y);
		void GetPosition(long* plx, long* ply);
		long GetPositionX(void) const { return m_x; }
		long GetPositionY(void) const { return m_y; }
		RECT& GetRect() { return m_rect; }
		void GetLocalPosition(long& rlx, long& rly);
		void GetMouseLocalPosition(long& rlx, long& rly);
		long UpdateRect();

		RECT& GetLimitBias() { return m_limitBiasRect; }
		void SetLimitBias(long l, long r, long t, long b) { m_limitBiasRect.left = l, m_limitBiasRect.right = r, m_limitBiasRect.top = t, m_limitBiasRect.bottom = b; }

		void Show();
		void Hide();
		bool IsShow() { return m_bShow; }
		bool IsRendering();

		bool HasParent() { return m_pParent ? true : false; }
		bool HasChild() { return m_pChildList.empty() ? false : true; }
		int GetChildCount() { return m_pChildList.size(); }

		CWindow* GetRoot();
		CWindow* GetParent();
		bool IsChild(CWindow* pWin);
		void DeleteChild(CWindow* pWin);
		void SetTop(CWindow* pWin);

		bool IsIn(long x, long y);
		bool IsIn();
		CWindow* PickWindow(long x, long y);
		CWindow* PickTopWindow(long x, long y);

		void __RemoveReserveChildren();

		void AddFlag(DWORD flag) { SET_BIT(m_dwFlag, flag); }
		void RemoveFlag(DWORD flag) { REMOVE_BIT(m_dwFlag, flag); }
		bool IsFlag(DWORD flag) { return (m_dwFlag & flag) ? true : false; }
		/////////////////////////////////////

		virtual void OnRender();
		virtual void OnUpdate();
		virtual void OnChangePosition() {}

		virtual void OnSetFocus();
		virtual void OnKillFocus();

		virtual void OnMouseDrag(long lx, long ly);
		virtual void OnMouseOverIn();
		virtual void OnMouseOverOut();
		virtual void OnMouseOver();
		virtual void OnDrop();
		virtual void OnTop();
		virtual void OnIMEUpdate();

		virtual void OnMoveWindow(long x, long y);

		///////////////////////////////////////

		BOOL RunIMETabEvent();
		BOOL RunIMEReturnEvent();
		BOOL RunIMEKeyDownEvent(int ikey);

		CWindow* RunKeyDownEvent(int ikey);
		BOOL RunKeyUpEvent(int ikey);
		BOOL RunPressEscapeKeyEvent();
		BOOL RunPressExitKeyEvent();

		virtual BOOL OnIMETabEvent();
		virtual BOOL OnIMEReturnEvent();
		virtual BOOL OnIMEKeyDownEvent(int ikey);

		virtual BOOL OnIMEChangeCodePage();
		virtual BOOL OnIMEOpenCandidateListEvent();
		virtual BOOL OnIMECloseCandidateListEvent();
		virtual BOOL OnIMEOpenReadingWndEvent();
		virtual BOOL OnIMECloseReadingWndEvent();

		virtual BOOL OnMouseLeftButtonDown();
		virtual BOOL OnMouseLeftButtonUp();
		virtual BOOL OnMouseLeftButtonDoubleClick();
		virtual BOOL OnMouseRightButtonDown();
		virtual BOOL OnMouseRightButtonUp();
		virtual BOOL OnMouseRightButtonDoubleClick();
		virtual BOOL OnMouseMiddleButtonDown();
		virtual BOOL OnMouseMiddleButtonUp();
		virtual BOOL RunMouseWheelEvent(long nLen);

		virtual BOOL OnKeyDown(int ikey);
		virtual BOOL OnKeyUp(int ikey);
		virtual BOOL OnPressEscapeKey();
		virtual BOOL OnPressExitKey();
		///////////////////////////////////////

		virtual void SetColor(DWORD dwColor) {}
		virtual BOOL OnIsType(DWORD dwType);
		/////////////////////////////////////

		virtual BOOL IsWindow() { return TRUE; }
		/////////////////////////////////////

#if defined(ENABLE_CLIP_MASK)
		virtual void SetClippingMaskRect(const RECT& rMask);
		virtual void SetClippingMaskWindow(CWindow* pMaskWindow);
		/////////////////////////////////////
#endif

#if defined(ENABLE_MOUSE_WHEEL_TOP_WINDOW)
		virtual bool OnMouseWheelButtonUp();
		virtual bool OnMouseWheelButtonDown();
		/////////////////////////////////////
#endif

	protected:
		std::string m_strName;

		EHorizontalAlign m_HorizontalAlign;
		EVerticalAlign m_VerticalAlign;
		long m_x, m_y;
		long m_lWidth, m_lHeight;
		RECT m_rect;
		RECT m_limitBiasRect;

		bool m_bMovable;
		bool m_bShow;

		DWORD m_dwFlag;

		PyObject* m_poHandler;

		CWindow* m_pParent;
		TWindowContainer m_pChildList;

		BOOL m_isUpdatingChildren;
		TWindowContainer m_pReserveChildList;

#if defined(ENABLE_CLIP_MASK)
		bool m_bEnableMask;
		CWindow* m_pMaskWindow;
		RECT m_rMaskRect;
#endif

#ifdef _DEBUG
	public:
		DWORD DEBUG_dwCounter;
#endif
	};

	class CLayer : public CWindow
	{
	public:
		CLayer(PyObject* ppyObject) : CWindow(ppyObject) {}
		virtual ~CLayer() {}

		BOOL IsWindow() { return FALSE; }
	};

#if defined(RENDER_TARGET)
	class CRenderTarget : public CWindow
	{
	public:
		CRenderTarget(PyObject* ppyObject);
		virtual ~CRenderTarget();

		bool SetRenderTarget(uint8_t index);

	protected:
		DWORD m_dwIndex;
		void OnRender();
	};
#endif

	class CBox : public CWindow
	{
	public:
		CBox(PyObject* ppyObject);
		virtual ~CBox();

		void SetColor(DWORD dwColor);

	protected:
		void OnRender();

	protected:
		DWORD m_dwColor;
	};

	class CBar : public CWindow
	{
	public:
		CBar(PyObject* ppyObject);
		virtual ~CBar();

		void SetColor(DWORD dwColor);

	protected:
		void OnRender();
#if defined(ENABLE_CLIP_MASK)
		void OnUpdate();
#endif

	protected:
		DWORD m_dwColor;
	};

	class CLine : public CWindow
	{
	public:
		CLine(PyObject* ppyObject);
		virtual ~CLine();

		void SetColor(DWORD dwColor);

	protected:
		void OnRender();

	protected:
		DWORD m_dwColor;
	};

	class CBar3D : public CWindow
	{
	public:
		static DWORD Type();

	public:
		CBar3D(PyObject* ppyObject);
		virtual ~CBar3D();

		void SetColor(DWORD dwLeft, DWORD dwRight, DWORD dwCenter);
		BOOL OnIsType(DWORD dwType) override;

	protected:
#if defined(ENABLE_CLIP_MASK)
		void OnUpdate();
#endif
		void OnRender();

	protected:
		DWORD m_dwLeftColor;
		DWORD m_dwRightColor;
		DWORD m_dwCenterColor;
	};

	// Text
	class CTextLine : public CWindow
	{
	public:
		CTextLine(PyObject* ppyObject);
		virtual ~CTextLine();

		void SetMax(int iMax);
		void SetHorizontalAlign(int iType);
		void SetVerticalAlign(int iType);
		void SetSecret(BOOL bFlag);
		void SetOutline(BOOL bFlag);
		void SetOutlineColor(float fRed, float fGreen, float fBlue, float fAlpha = 1.0f);
		void SetOutlineColor(DWORD dwColor);
		void SetFeather(BOOL bFlag);
		void SetMultiLine(BOOL bFlag);
		WORD GetTextLineCount();
		WORD GetLineHeight();
		void SetLineHeight(int iHeight);
#if defined(WJ_MULTI_TEXTLINE)
		void DisableEnterToken();
#endif
		void SetFontName(const char* c_szFontName);
		void SetFontColor(DWORD dwColor);
		void SetLimitWidth(float fWidth);

		void ShowCursor();
		void HideCursor();
		int GetCursorPosition();

		void SetText(const char* c_szText);
		const char* GetText();

		void GetTextSize(int* pnWidth, int* pnHeight);
	protected:
		void OnUpdate();
		void OnRender();
		void OnChangePosition();

		virtual void OnSetText(const char* c_szText);

	protected:
		CGraphicTextInstance m_TextInstance;
	};

	class CNumberLine : public CWindow
	{
	public:
		CNumberLine(PyObject* ppyObject);
		CNumberLine(CWindow* pParent);
		virtual ~CNumberLine();

		void SetPath(const char* c_szPath);
		void SetHorizontalAlign(int iType);
		void SetNumber(const char* c_szNumber);
#if defined(WJ_ENABLE_PICKUP_ITEM_EFFECT)
		const std::vector<CGraphicImageInstance*>& GetImageVector() const { return m_ImageInstanceVector; };
#endif

	protected:
		void ClearNumber();
#if defined(ENABLE_CLIP_MASK)
		void OnUpdate();
#endif
		void OnRender();
		void OnChangePosition();

	protected:
		std::string m_strPath;
		std::string m_strNumber;
		std::vector<CGraphicImageInstance*> m_ImageInstanceVector;

		int m_iHorizontalAlign;
		DWORD m_dwWidthSummary;
	};

	// Image
	class CImageBox : public CWindow
	{
	public:
		CImageBox(PyObject* ppyObject);
		virtual ~CImageBox();

		BOOL LoadImage(const char* c_szFileName);
		void SetDiffuseColor(float fr, float fg, float fb, float fa);

		int GetWidth();
		int GetHeight();

#if defined(ENABLE_IMAGE_SCALE) || defined(ENABLE_GROWTH_PET_SYSTEM)
		void SetScale(float sx, float sy);
#endif

		void SetCoolTime(float fCoolTime);
		void SetCoolTimeStart(float fCoolTimeStart);

		void LeftRightReverse();

	protected:
		virtual void OnCreateInstance();
		virtual void OnDestroyInstance();

		virtual void OnUpdate();
		virtual void OnRender();
		void OnChangePosition();

	protected:
		CGraphicImageInstance* m_pImageInstance;
		float m_fCoolTime;
		float m_fCoolTimeStart;
	};
	class CMarkBox : public CWindow
	{
	public:
		CMarkBox(PyObject* ppyObject);
		virtual ~CMarkBox();

		void LoadImage(const char* c_szFilename);
		void SetDiffuseColor(float fr, float fg, float fb, float fa);
		void SetIndex(UINT uIndex);
		void SetScale(FLOAT fScale);

	protected:
		virtual void OnCreateInstance();
		virtual void OnDestroyInstance();

		virtual void OnUpdate();
		virtual void OnRender();
		void OnChangePosition();
	protected:
		CGraphicMarkInstance* m_pMarkInstance;
	};
	class CExpandedImageBox : public CImageBox
	{
	public:
		static DWORD Type();

	public:
		CExpandedImageBox(PyObject* ppyObject);
		virtual ~CExpandedImageBox();

		void SetScale(float fx, float fy);
		void SetOrigin(float fx, float fy);
		void SetRotation(float fRotation);
		void SetRenderingRect(float fLeft, float fTop, float fRight, float fBottom);
#if defined(ENABLE_GROWTH_PET_SYSTEM)
		void SetRenderingRectWithScale(float fLeft, float fTop, float fRight, float fBottom);
#endif
		void SetRenderingMode(int iMode);
#if defined(ENABLE_IMAGE_CLIP_RECT)
		void SetImageClipRect(float fLeft, float fTop, float fRight, float fBottom, bool bIsVertical = false);
#endif

	protected:
		void OnCreateInstance();
		void OnDestroyInstance();

		virtual void OnUpdate();
		virtual void OnRender();

		BOOL OnIsType(DWORD dwType);
	};
	class CAniImageBox : public CWindow
	{
	public:
		static DWORD Type();

	public:
		CAniImageBox(PyObject* ppyObject);
		virtual ~CAniImageBox();

		void SetDelay(int iDelay);
		void AppendImage(const char* c_szFileName);
#if defined(ENABLE_IMAGE_SCALE)
		void AppendImageScale(const char* c_szFileName, float scale_x, float scale_y);
#endif
		void SetRenderingRect(float fLeft, float fTop, float fRight, float fBottom);
#if defined(ENABLE_GROWTH_PET_SYSTEM)
		void SetRenderingRectWithScale(float fLeft, float fTop, float fRight, float fBottom);
		void SetScale(float fx, float fy);
#endif
		void SetRenderingMode(int iMode);
		void SetAniImgScale(float x, float y);
		void ResetFrame();
		void SetRotation(float fRotation);
#if defined(WJ_ENABLE_PICKUP_ITEM_EFFECT)
		const std::vector<CGraphicExpandedImageInstance*>& GetImageVector() const { return m_ImageVector; };
#endif

	protected:
		void OnUpdate();
		void OnRender();
		void OnChangePosition();
		virtual void OnEndFrame();

		BOOL OnIsType(DWORD dwType);

	protected:
		BYTE m_bycurDelay;
		BYTE m_byDelay;
		BYTE m_bycurIndex;
		std::vector<CGraphicExpandedImageInstance*> m_ImageVector;
		float m_fScaleX;
		float m_fScaleY;
	};

	// Button
	class CButton : public CWindow
	{
	public:
		CButton(PyObject* ppyObject);
		virtual ~CButton();

		BOOL SetUpVisual(const char* c_szFileName);
		BOOL SetOverVisual(const char* c_szFileName);
		BOOL SetDownVisual(const char* c_szFileName);
		BOOL SetDisableVisual(const char* c_szFileName);
		
		void SetDiffuseColor(float fr, float fg, float fb, float fa);

		const char* GetUpVisualFileName();
		const char* GetOverVisualFileName();
		const char* GetDownVisualFileName();

#if defined(ENABLE_GROWTH_PET_SYSTEM)
		void SetScale(float fx, float fy);
#endif

		void Flash();
		void EnableFlash();
		void DisableFlash();
		void Enable();
		void Disable();

		void SetUp();
		void Up();
		void Over();
		void Down();

		BOOL IsDisable();
		BOOL IsPressed();

		void LeftRightReverse();

	protected:
		void OnUpdate();
		void OnRender();
		void OnChangePosition();

		BOOL OnMouseLeftButtonDown();
		BOOL OnMouseLeftButtonDoubleClick();
		BOOL OnMouseLeftButtonUp();
		void OnMouseOverIn();
		void OnMouseOverOut();

		BOOL IsEnable();

		void SetCurrentVisual(CGraphicImageInstance* pVisual);

	protected:
		BOOL m_bEnable;
		BOOL m_isPressed;
		BOOL m_isFlash;
		BOOL m_isFlashing;
		CGraphicImageInstance* m_pcurVisual;
		CGraphicImageInstance m_upVisual;
		CGraphicImageInstance m_overVisual;
		CGraphicImageInstance m_downVisual;
		CGraphicImageInstance m_disableVisual;
		
#if defined(ENABLE_GROWTH_PET_SYSTEM)
		BOOL m_bScale = FALSE;
		float m_pScaleX = 1.0;
		float m_pScaleY = 1.0;
#endif
	};
	class CRadioButton : public CButton
	{
	public:
		CRadioButton(PyObject* ppyObject);
		virtual ~CRadioButton();

	protected:
		BOOL OnMouseLeftButtonDown();
		BOOL OnMouseLeftButtonUp();
		void OnMouseOverIn();
		void OnMouseOverOut();
	};
	class CToggleButton : public CButton
	{
	public:
		CToggleButton(PyObject* ppyObject);
		virtual ~CToggleButton();

	protected:
		BOOL OnMouseLeftButtonDown();
		BOOL OnMouseLeftButtonUp();
		void OnMouseOverIn();
		void OnMouseOverOut();
	};
	class CDragButton : public CButton
	{
	public:
		CDragButton(PyObject* ppyObject);
		virtual ~CDragButton();

		void SetRestrictMovementArea(int ix, int iy, int iwidth, int iheight);

	protected:
		void OnChangePosition();
		void OnMouseOverIn();
		void OnMouseOverOut();

	protected:
		RECT m_restrictArea;
	};
};

extern BOOL g_bOutlineBoxEnable;
