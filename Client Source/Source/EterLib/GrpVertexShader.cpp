#include "StdAfx.h"
#include "GrpVertexShader.h"
#include "GrpD3DXBuffer.h"
#include "StateManager.h"

CVertexShader::CVertexShader()
{
	Initialize();
}

CVertexShader::~CVertexShader()
{
	Destroy();
}

void CVertexShader::Initialize()
{
	m_handle = NULL;
	m_lpVertexDecl = NULL;
}

void CVertexShader::Destroy()
{
	if (m_lpVertexDecl) { m_lpVertexDecl->Release(); m_lpVertexDecl = NULL; }
	if (m_handle) { m_handle->Release(); m_handle = NULL; }
}

bool CVertexShader::CreateFromDiskFile(const char* c_szFileName, const D3DVERTEXELEMENT9* pVertexElements)
{
	Destroy();

	LPD3DXBUFFER lpd3dxShaderBuffer;
	LPD3DXBUFFER lpd3dxErrorBuffer;

	if (FAILED(
		D3DXAssembleShaderFromFileA(c_szFileName, NULL, NULL, 0, &lpd3dxShaderBuffer, &lpd3dxErrorBuffer)
	)) return false;

	CDirect3DXBuffer shaderBuffer(lpd3dxShaderBuffer);
	CDirect3DXBuffer errorBuffer(lpd3dxErrorBuffer);

	if (pVertexElements)
	{
		if (FAILED(ms_lpd3dDevice->CreateVertexDeclaration(pVertexElements, &m_lpVertexDecl)))
			return false;
	}

	if (FAILED(
		ms_lpd3dDevice->CreateVertexShader((DWORD*)shaderBuffer.GetPointer(), &m_handle)
	))
		return false;

	return true;
}

void CVertexShader::Set()
{
	if (m_lpVertexDecl)
		STATEMANAGER.SetVertexDeclaration(m_lpVertexDecl);
	STATEMANAGER.SetVertexShader(m_handle);
}
