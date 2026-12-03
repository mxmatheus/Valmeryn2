#include "stdafx.h"
#include "../EterBase/Stl.h"
#include "SkyBox.h"
#include "Camera.h"
#include "StateManager.h"
#include "ResourceManager.h"

#include "../EterBase/Timer.h"

//////////////////////////////////////////////////////////////////////////
// CSkyObjectQuad
//////////////////////////////////////////////////////////////////////////

CSkyObjectQuad::CSkyObjectQuad()
{
	// Index buffer
	m_Indices[0] = 0;
	m_Indices[1] = 2;
	m_Indices[2] = 1;
	m_Indices[3] = 3;

	for (unsigned char uci = 0; uci < 4; ++uci)
	{
		memset(&m_Vertex[uci], 0, sizeof(TPDTVertex));
	}
}

CSkyObjectQuad::~CSkyObjectQuad()
{
}

void CSkyObjectQuad::Clear(const unsigned char& c_rucNumVertex,
	const float& c_rfRed,
	const float& c_rfGreen,
	const float& c_rfBlue,
	const float& c_rfAlpha)
{
	if (c_rucNumVertex > 3)
		return;

	m_Helper[c_rucNumVertex].Clear(c_rfRed, c_rfGreen, c_rfBlue, c_rfAlpha);
}

void CSkyObjectQuad::SetSrcColor(const unsigned char& c_rucNumVertex,
	const float& c_rfRed,
	const float& c_rfGreen,
	const float& c_rfBlue,
	const float& c_rfAlpha)
{
	if (c_rucNumVertex > 3)
		return;
	m_Helper[c_rucNumVertex].SetSrcColor(c_rfRed, c_rfGreen, c_rfBlue, c_rfAlpha);
}

void CSkyObjectQuad::SetTransition(const unsigned char& c_rucNumVertex,
	const float& c_rfRed,
	const float& c_rfGreen,
	const float& c_rfBlue,
	const float& c_rfAlpha,
	DWORD dwDuration)
{
	if (c_rucNumVertex > 3)
		return;

	m_Helper[c_rucNumVertex].SetTransition(c_rfRed, c_rfGreen, c_rfBlue, c_rfAlpha, dwDuration);
}

void CSkyObjectQuad::SetVertex(const unsigned char& c_rucNumVertex, const TPDTVertex& c_rPDTVertex)
{
	if (c_rucNumVertex > 3)
		return;

	memcpy(&m_Vertex[m_Indices[c_rucNumVertex]], &c_rPDTVertex, sizeof(TPDTVertex));
}

void CSkyObjectQuad::StartTransition()
{
	for (unsigned char uci = 0; uci < 4; ++uci)
	{
		m_Helper[uci].StartTransition();
	}
}

bool CSkyObjectQuad::Update()
{
	bool bResult = false;
	for (unsigned char uci = 0; uci < 4; ++uci)
	{
		bResult = m_Helper[uci].Update() || bResult;
		m_Vertex[m_Indices[uci]].diffuse = m_Helper[uci].GetCurColor();
	}
	return bResult;
}

void CSkyObjectQuad::Render()
{
	if (CGraphicBase::SetPDTStream(m_Vertex, 4))
		STATEMANAGER.DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
	//STATEMANAGER.DrawIndexedPrimitiveUP(D3DPT_TRIANGLESTRIP, 0, 4, 2, m_Indices, D3DFMT_INDEX16, &m_Vertex, sizeof(TPDTVertex));
}

//////////////////////////////////////////////////////////////////////////
// CSkyObject
/////////////////////////////////////////////////////////////////////////

CSkyObject::CSkyObject() :
	m_v3Position(0.0f, 0.0f, 0.0f),
	m_fScaleX(1.0f),
	m_fScaleY(1.0f),
	m_fScaleZ(1.0f)
{
	D3DXMatrixIdentity(&m_matWorld);
	D3DXMatrixIdentity(&m_matTranslation);
	D3DXMatrixIdentity(&m_matTextureCloud);

	m_dwlastTime = CTimer::Instance().GetCurrentMillisecond();

	m_fCloudPositionU = 0.0f;
	m_fCloudPositionV = 0.0f;

	m_bTransitionStarted = false;
	m_bSkyMatrixUpdated = false;
}

CSkyObject::~CSkyObject()
{
	Destroy();
}

void CSkyObject::Destroy()
{
}

void CSkyObject::Update()
{
	D3DXVECTOR3 v3Eye = CCameraManager::Instance().GetCurrentCamera()->GetEye();

	if (m_v3Position == v3Eye)
		if (m_bSkyMatrixUpdated == false)
			return;

	m_v3Position = v3Eye;

	m_matWorld._41 = m_v3Position.x;
	m_matWorld._42 = m_v3Position.y;
	m_matWorld._43 = m_v3Position.z;

	m_matWorldCloud._41 = m_v3Position.x;
	m_matWorldCloud._42 = m_v3Position.y;
	m_matWorldCloud._43 = m_v3Position.z + m_fCloudHeight;

	if (m_bSkyMatrixUpdated)
		m_bSkyMatrixUpdated = false;
}

void CSkyObject::Render()
{
}

CGraphicImageInstance* CSkyObject::GenerateTexture(const char* szfilename)
{
	assert(szfilename != NULL);

	if (strlen(szfilename) <= 0)
		assert(false);

	CResource* pResource = CResourceManager::Instance().GetResourcePointer(szfilename);

	if (!pResource->IsType(CGraphicImage::Type()))
	{
		assert(false);
		return NULL;
	}

	CGraphicImageInstance* pImageInstance = CGraphicImageInstance::New();
	pImageInstance->SetImagePointer(static_cast<CGraphicImage*>(pResource));
	return (pImageInstance);
}

void CSkyObject::DeleteTexture(CGraphicImageInstance* pImageInstance)
{
	if (pImageInstance)
		CGraphicImageInstance::Delete(pImageInstance);
}

void CSkyObject::StartTransition()
{
}

//////////////////////////////////////////////////////////////////////////
// CSkyObject::TSkyObjectFace
//////////////////////////////////////////////////////////////////////////

void CSkyObject::TSkyObjectFace::StartTransition()
{
	for (unsigned char uci = 0; uci < m_SkyObjectQuadVector.size(); ++uci)
	{
		m_SkyObjectQuadVector[uci].StartTransition();
	}
}

bool CSkyObject::TSkyObjectFace::Update()
{
	bool bResult = false;
	for (DWORD dwi = 0; dwi < m_SkyObjectQuadVector.size(); ++dwi)
		bResult = m_SkyObjectQuadVector[dwi].Update() || bResult;
	return bResult;
}

void CSkyObject::TSkyObjectFace::Render()
{
	for (unsigned char uci = 0; uci < m_SkyObjectQuadVector.size(); ++uci)
	{
		m_SkyObjectQuadVector[uci].Render();
	}
}

//////////////////////////////////////////////////////////////////////////
// CSkyBox
//////////////////////////////////////////////////////////////////////////

CSkyBox::CSkyBox()
	: m_lpSkyVS(NULL)
	, m_lpSkyPS(NULL)
	, m_bSkyShaderTried(false)
{
	m_ucVirticalGradientLevelUpper = 0;
	m_ucVirticalGradientLevelLower = 0;
}

CSkyBox::~CSkyBox()
{
	Destroy();
}

void CSkyBox::Destroy()
{
	safe_release(m_lpSkyVS);
	safe_release(m_lpSkyPS);
	m_bSkyShaderTried = false;
	Unload();
}

void CSkyBox::SetSkyBoxScale(const D3DXVECTOR3& c_rv3Scale)
{
	m_fScaleX = c_rv3Scale.x;
	m_fScaleY = c_rv3Scale.y;
	m_fScaleZ = c_rv3Scale.z;

	m_bSkyMatrixUpdated = true;
	D3DXMatrixScaling(&m_matWorld, m_fScaleX, m_fScaleY, m_fScaleZ);
}

void CSkyBox::SetGradientLevel(BYTE byUpper, BYTE byLower)
{
	m_ucVirticalGradientLevelUpper = byUpper;
	m_ucVirticalGradientLevelLower = byLower;
}

void CSkyBox::SetFaceTexture(const char* c_szFileName, int iFaceIndex)
{
	if (iFaceIndex < 0 || iFaceIndex > 5)
		return;

	TGraphicImageInstanceMap::iterator itor = m_GraphicImageInstanceMap.find(c_szFileName);
	if (m_GraphicImageInstanceMap.end() != itor)
		return;

	m_Faces[iFaceIndex].m_strFaceTextureFileName = c_szFileName;

	CGraphicImageInstance* pGraphicImageInstance = GenerateTexture(c_szFileName);
	m_GraphicImageInstanceMap.insert(TGraphicImageInstanceMap::value_type(c_szFileName, pGraphicImageInstance));
}

void CSkyBox::SetCloudTexture(const char* c_szFileName)
{
	TGraphicImageInstanceMap::iterator itor = m_GraphicImageInstanceMap.find(c_szFileName);
	if (m_GraphicImageInstanceMap.end() != itor)
		return;

	m_FaceCloud.m_strfacename = c_szFileName;
	CGraphicImageInstance* pGraphicImageInstance = GenerateTexture(c_szFileName);
	m_GraphicImageInstanceMap.insert(TGraphicImageInstanceMap::value_type(m_FaceCloud.m_strfacename, pGraphicImageInstance));

	// 이거 안쓰는거 같은데요? [cronan]
	//CGraphicImage* pImage = (CGraphicImage*)CResourceManager::Instance().GetResourcePointer("D:\\Ymir Work\\special/cloudalpha.tga");
	//m_CloudAlphaImageInstance.SetImagePointer(pImage);
}

void CSkyBox::SetCloudScale(const D3DXVECTOR2& c_rv2CloudScale)
{
	m_fCloudScaleX = c_rv2CloudScale.x;
	m_fCloudScaleY = c_rv2CloudScale.y;

	D3DXMatrixScaling(&m_matWorldCloud, m_fCloudScaleX, m_fCloudScaleY, 1.0f);
}

void CSkyBox::SetCloudHeight(float fHeight)
{
	m_fCloudHeight = fHeight;
}

void CSkyBox::SetCloudTextureScale(const D3DXVECTOR2& c_rv2CloudTextureScale)
{
	m_fCloudTextureScaleX = c_rv2CloudTextureScale.x;
	m_fCloudTextureScaleY = c_rv2CloudTextureScale.y;

	m_matTextureCloud._11 = m_fCloudTextureScaleX;
	m_matTextureCloud._22 = m_fCloudTextureScaleY;
}

void CSkyBox::SetCloudScrollSpeed(const D3DXVECTOR2& c_rv2CloudScrollSpeed)
{
	m_fCloudScrollSpeedU = c_rv2CloudScrollSpeed.x;
	m_fCloudScrollSpeedV = c_rv2CloudScrollSpeed.y;
}

void CSkyBox::Unload()
{
	TGraphicImageInstanceMap::iterator itor = m_GraphicImageInstanceMap.begin();

	while (itor != m_GraphicImageInstanceMap.end())
	{
		DeleteTexture(itor->second);
		++itor;
	}

	m_GraphicImageInstanceMap.clear();
}

void CSkyBox::SetSkyObjectQuadVertical(TSkyObjectQuadVector* pSkyObjectQuadVector, const D3DXVECTOR2* c_pv2QuadPoints)
{
	TPDTVertex aPDTVertex;

	DWORD dwIndex = 0;

	pSkyObjectQuadVector->clear();
	pSkyObjectQuadVector->resize(m_ucVirticalGradientLevelUpper + m_ucVirticalGradientLevelLower);

	unsigned char ucY;
	for (ucY = 0; ucY < m_ucVirticalGradientLevelUpper; ++ucY)
	{
		CSkyObjectQuad& rSkyObjectQuad = pSkyObjectQuadVector->at(dwIndex++);

		aPDTVertex.position.x = c_pv2QuadPoints[0].x;
		aPDTVertex.position.y = c_pv2QuadPoints[0].y;
		aPDTVertex.position.z = 1.0f - (float)(ucY + 1) / (float)(m_ucVirticalGradientLevelUpper);
		aPDTVertex.texCoord.x = 0.0f;
		aPDTVertex.texCoord.y = (float)(ucY + 1) / (float)(m_ucVirticalGradientLevelUpper) * 0.5f;
		rSkyObjectQuad.SetVertex(0, aPDTVertex);
		aPDTVertex.position.x = c_pv2QuadPoints[0].x;
		aPDTVertex.position.y = c_pv2QuadPoints[0].y;
		aPDTVertex.position.z = 1.0f - (float)(ucY) / (float)(m_ucVirticalGradientLevelUpper);
		aPDTVertex.texCoord.x = 0.0f;
		aPDTVertex.texCoord.y = (float)(ucY) / (float)(m_ucVirticalGradientLevelUpper) * 0.5f;
		rSkyObjectQuad.SetVertex(1, aPDTVertex);
		aPDTVertex.position.x = c_pv2QuadPoints[1].x;
		aPDTVertex.position.y = c_pv2QuadPoints[1].y;
		aPDTVertex.position.z = 1.0f - (float)(ucY + 1) / (float)(m_ucVirticalGradientLevelUpper);
		aPDTVertex.texCoord.x = 1.0f;
		aPDTVertex.texCoord.y = (float)(ucY + 1) / (float)(m_ucVirticalGradientLevelUpper) * 0.5f;
		rSkyObjectQuad.SetVertex(2, aPDTVertex);
		aPDTVertex.position.x = c_pv2QuadPoints[1].x;
		aPDTVertex.position.y = c_pv2QuadPoints[1].y;
		aPDTVertex.position.z = 1.0f - (float)(ucY) / (float)(m_ucVirticalGradientLevelUpper);
		aPDTVertex.texCoord.x = 1.0f;
		aPDTVertex.texCoord.y = (float)(ucY) / (float)(m_ucVirticalGradientLevelUpper) * 0.5f;
		rSkyObjectQuad.SetVertex(3, aPDTVertex);
	}
	for (ucY = 0; ucY < m_ucVirticalGradientLevelLower; ++ucY)
	{
		CSkyObjectQuad& rSkyObjectQuad = pSkyObjectQuadVector->at(dwIndex++);

		aPDTVertex.position.x = c_pv2QuadPoints[0].x;
		aPDTVertex.position.y = c_pv2QuadPoints[0].y;
		aPDTVertex.position.z = -(float)(ucY + 1) / (float)(m_ucVirticalGradientLevelLower);
		aPDTVertex.texCoord.x = 0.0f;
		aPDTVertex.texCoord.y = 0.5f + (float)(ucY + 1) / (float)(m_ucVirticalGradientLevelUpper) * 0.5f;
		rSkyObjectQuad.SetVertex(0, aPDTVertex);
		aPDTVertex.position.x = c_pv2QuadPoints[0].x;
		aPDTVertex.position.y = c_pv2QuadPoints[0].y;
		aPDTVertex.position.z = -(float)(ucY) / (float)(m_ucVirticalGradientLevelLower);
		aPDTVertex.texCoord.x = 0.0f;
		aPDTVertex.texCoord.y = 0.5f + (float)(ucY) / (float)(m_ucVirticalGradientLevelUpper) * 0.5f;
		rSkyObjectQuad.SetVertex(1, aPDTVertex);
		aPDTVertex.position.x = c_pv2QuadPoints[1].x;
		aPDTVertex.position.y = c_pv2QuadPoints[1].y;
		aPDTVertex.position.z = -(float)(ucY + 1) / (float)(m_ucVirticalGradientLevelLower);
		aPDTVertex.texCoord.x = 1.0f;
		aPDTVertex.texCoord.y = 0.5f + (float)(ucY + 1) / (float)(m_ucVirticalGradientLevelUpper) * 0.5f;
		rSkyObjectQuad.SetVertex(2, aPDTVertex);
		aPDTVertex.position.x = c_pv2QuadPoints[1].x;
		aPDTVertex.position.y = c_pv2QuadPoints[1].y;
		aPDTVertex.position.z = -(float)(ucY) / (float)(m_ucVirticalGradientLevelLower);
		aPDTVertex.texCoord.x = 1.0f;
		aPDTVertex.texCoord.y = 0.5f + (float)(ucY) / (float)(m_ucVirticalGradientLevelUpper) * 0.5f;
		rSkyObjectQuad.SetVertex(3, aPDTVertex);
	}
}

/*
void CSkyBox::UpdateSkyFaceQuadTransform(D3DXVECTOR3* c_pv3QuadPoints)
{
	for (int i = 0; i < 4; ++i)
	{
		c_pv3QuadPoints[i].x *= m_fScaleX;
		c_pv3QuadPoints[i].y *= m_fScaleY;
		c_pv3QuadPoints[i].z *= m_fScaleZ;

		c_pv3QuadPoints[i] += m_v3Position;
	}
}
*/

void CSkyBox::SetSkyObjectQuadHorizon(TSkyObjectQuadVector* pSkyObjectQuadVector, const D3DXVECTOR3* c_pv3QuadPoints)
{
	pSkyObjectQuadVector->clear();
	pSkyObjectQuadVector->resize(1);
	CSkyObjectQuad& rSkyObjectQuad = pSkyObjectQuadVector->at(0);

	TPDTVertex aPDTVertex;
	aPDTVertex.position = c_pv3QuadPoints[0];
	aPDTVertex.texCoord.x = 0.0f;
	aPDTVertex.texCoord.y = 1.0f;
	rSkyObjectQuad.SetVertex(0, aPDTVertex);

	aPDTVertex.position = c_pv3QuadPoints[1];
	aPDTVertex.texCoord.x = 0.0f;
	aPDTVertex.texCoord.y = 0.0f;
	rSkyObjectQuad.SetVertex(1, aPDTVertex);

	aPDTVertex.position = c_pv3QuadPoints[2];
	aPDTVertex.texCoord.x = 1.0f;
	aPDTVertex.texCoord.y = 1.0f;
	rSkyObjectQuad.SetVertex(2, aPDTVertex);

	aPDTVertex.position = c_pv3QuadPoints[3];
	aPDTVertex.texCoord.x = 1.0f;
	aPDTVertex.texCoord.y = 0.0f;
	rSkyObjectQuad.SetVertex(3, aPDTVertex);
}

void CSkyBox::Refresh()
{
	D3DXVECTOR3 v3QuadPoints[4];

	if (m_ucRenderMode == CSkyObject::SKY_RENDER_MODE_DEFAULT || m_ucRenderMode == CSkyObject::SKY_RENDER_MODE_DIFFUSE)
	{
		if (m_ucVirticalGradientLevelUpper + m_ucVirticalGradientLevelLower <= 0)
			return;

		D3DXVECTOR2 v2QuadPoints[2];

		//// Face 0: FRONT
		v2QuadPoints[0] = D3DXVECTOR2(1.0f, -1.0f);
		v2QuadPoints[1] = D3DXVECTOR2(-1.0f, -1.0f);
		SetSkyObjectQuadVertical(&m_Faces[0].m_SkyObjectQuadVector, v2QuadPoints);
		m_Faces[0].m_strfacename = "front";

		//// Face 1: BACK
		v2QuadPoints[0] = D3DXVECTOR2(-1.0f, 1.0f);
		v2QuadPoints[1] = D3DXVECTOR2(1.0f, 1.0f);
		SetSkyObjectQuadVertical(&m_Faces[1].m_SkyObjectQuadVector, v2QuadPoints);
		m_Faces[1].m_strfacename = "back";

		//// Face 2: LEFT
		v2QuadPoints[0] = D3DXVECTOR2(-1.0f, -1.0f);
		v2QuadPoints[1] = D3DXVECTOR2(-1.0f, 1.0f);
		SetSkyObjectQuadVertical(&m_Faces[2].m_SkyObjectQuadVector, v2QuadPoints);
		m_Faces[2].m_strfacename = "left";

		//// Face 3: RIGHT
		v2QuadPoints[0] = D3DXVECTOR2(1.0f, 1.0f);
		v2QuadPoints[1] = D3DXVECTOR2(1.0f, -1.0f);
		SetSkyObjectQuadVertical(&m_Faces[3].m_SkyObjectQuadVector, v2QuadPoints);
		m_Faces[3].m_strfacename = "right";

		//// Face 4: TOP
		v3QuadPoints[0] = D3DXVECTOR3(1.0f, 1.0f, 1.0f);
		v3QuadPoints[1] = D3DXVECTOR3(-1.0f, 1.0f, 1.0f);
		v3QuadPoints[2] = D3DXVECTOR3(1.0f, -1.0f, 1.0f);
		v3QuadPoints[3] = D3DXVECTOR3(-1.0f, -1.0f, 1.0f);
		SetSkyObjectQuadHorizon(&m_Faces[4].m_SkyObjectQuadVector, v3QuadPoints);
		m_Faces[4].m_strfacename = "top";

		//// Face 5: BOTTOM
		v3QuadPoints[0] = D3DXVECTOR3(-1.0f, 1.0f, -1.0f);
		v3QuadPoints[1] = D3DXVECTOR3(1.0f, 1.0f, -1.0f);
		v3QuadPoints[2] = D3DXVECTOR3(-1.0f, -1.0f, -1.0f);
		v3QuadPoints[3] = D3DXVECTOR3(1.0f, -1.0f, -1.0f);
		SetSkyObjectQuadHorizon(&m_Faces[5].m_SkyObjectQuadVector, v3QuadPoints);
		m_Faces[5].m_strfacename = "bottom";

	}
	else if (m_ucRenderMode == CSkyObject::SKY_RENDER_MODE_TEXTURE)
	{
		// Face 0: FRONT
		v3QuadPoints[0] = D3DXVECTOR3(1.0f, -1.0f, -1.0f);
		v3QuadPoints[1] = D3DXVECTOR3(1.0f, -1.0f, 1.0f);
		v3QuadPoints[2] = D3DXVECTOR3(-1.0f, -1.0f, -1.0f);
		v3QuadPoints[3] = D3DXVECTOR3(-1.0f, -1.0f, 1.0f);

		//UpdateSkyFaceQuadTransform(v3QuadPoints);

		SetSkyObjectQuadHorizon(&m_Faces[0].m_SkyObjectQuadVector, v3QuadPoints);
		m_Faces[0].m_strfacename = "front";

		//// Face 1: BACK
		v3QuadPoints[0] = D3DXVECTOR3(-1.0f, 1.0f, -1.0f);
		v3QuadPoints[1] = D3DXVECTOR3(-1.0f, 1.0f, 1.0f);
		v3QuadPoints[2] = D3DXVECTOR3(1.0f, 1.0f, -1.0f);
		v3QuadPoints[3] = D3DXVECTOR3(1.0f, 1.0f, 1.0f);

		//UpdateSkyFaceQuadTransform(v3QuadPoints);

		SetSkyObjectQuadHorizon(&m_Faces[1].m_SkyObjectQuadVector, v3QuadPoints);
		m_Faces[1].m_strfacename = "back";

		// Face 2: LEFT
		v3QuadPoints[0] = D3DXVECTOR3(1.0f, 1.0f, -1.0f);
		v3QuadPoints[1] = D3DXVECTOR3(1.0f, 1.0f, 1.0f);
		v3QuadPoints[2] = D3DXVECTOR3(1.0f, -1.0f, -1.0f);
		v3QuadPoints[3] = D3DXVECTOR3(1.0f, -1.0f, 1.0f);

		//UpdateSkyFaceQuadTransform(v3QuadPoints);

		SetSkyObjectQuadHorizon(&m_Faces[2].m_SkyObjectQuadVector, v3QuadPoints);
		m_Faces[2].m_strfacename = "left";

		// Face 3: RIGHT
		v3QuadPoints[0] = D3DXVECTOR3(-1.0f, -1.0f, -1.0f);
		v3QuadPoints[1] = D3DXVECTOR3(-1.0f, -1.0f, 1.0f);
		v3QuadPoints[2] = D3DXVECTOR3(-1.0f, 1.0f, -1.0f);
		v3QuadPoints[3] = D3DXVECTOR3(-1.0f, 1.0f, 1.0f);

		//UpdateSkyFaceQuadTransform(v3QuadPoints);

		SetSkyObjectQuadHorizon(&m_Faces[3].m_SkyObjectQuadVector, v3QuadPoints);
		m_Faces[3].m_strfacename = "right";

		// Face 4: TOP
		v3QuadPoints[0] = D3DXVECTOR3(1.0f, -1.0f, 1.0f);
		v3QuadPoints[1] = D3DXVECTOR3(1.0f, 1.0f, 1.0f);
		v3QuadPoints[2] = D3DXVECTOR3(-1.0f, -1.0f, 1.0f);
		v3QuadPoints[3] = D3DXVECTOR3(-1.0f, 1.0f, 1.0f);

		//UpdateSkyFaceQuadTransform(v3QuadPoints);

		SetSkyObjectQuadHorizon(&m_Faces[4].m_SkyObjectQuadVector, v3QuadPoints);
		m_Faces[4].m_strfacename = "top";

		////// Face 5: BOTTOM
		//v3QuadPoints[0] = D3DXVECTOR3(1.0f, -1.0f, -1.0f);
		//v3QuadPoints[1] = D3DXVECTOR3(1.0f, 1.0f, -1.0f);
		//v3QuadPoints[2] = D3DXVECTOR3(-1.0f, -1.0f, -1.0f);
		//v3QuadPoints[3] = D3DXVECTOR3(-1.0f, 1.0f, -1.0f);
		v3QuadPoints[0] = D3DXVECTOR3(1.0f, 1.0f, -1.0f);
		v3QuadPoints[1] = D3DXVECTOR3(1.0f, -1.0f, -1.0f);
		v3QuadPoints[2] = D3DXVECTOR3(-1.0f, 1.0f, -1.0f);
		v3QuadPoints[3] = D3DXVECTOR3(-1.0f, -1.0f, -1.0f);

		//UpdateSkyFaceQuadTransform(v3QuadPoints);

		SetSkyObjectQuadHorizon(&m_Faces[5].m_SkyObjectQuadVector, v3QuadPoints);
		m_Faces[5].m_strfacename = "bottom";
	}

	//// Clouds..
	v3QuadPoints[0] = D3DXVECTOR3(1.0f, 1.0f, 0.0f);
	v3QuadPoints[1] = D3DXVECTOR3(-1.0f, 1.0f, 0.0f);
	v3QuadPoints[2] = D3DXVECTOR3(1.0f, -1.0f, 0.0f);
	v3QuadPoints[3] = D3DXVECTOR3(-1.0f, -1.0f, 0.0f);
	SetSkyObjectQuadHorizon(&m_FaceCloud.m_SkyObjectQuadVector, v3QuadPoints);
}

void CSkyBox::SetCloudColor(const TGradientColor& c_rColor, const TGradientColor& c_rNextColor, const DWORD& dwTransitionTime)
{
	TSkyObjectFace& aFaceCloud = m_FaceCloud;
	for (DWORD dwk = 0; dwk < aFaceCloud.m_SkyObjectQuadVector.size(); ++dwk)
	{
		CSkyObjectQuad& aSkyObjectQuad = aFaceCloud.m_SkyObjectQuadVector[dwk];

		aSkyObjectQuad.SetSrcColor(0,
			c_rColor.m_FirstColor.r,
			c_rColor.m_FirstColor.g,
			c_rColor.m_FirstColor.b,
			c_rColor.m_FirstColor.a);
		aSkyObjectQuad.SetTransition(0,
			c_rNextColor.m_FirstColor.r,
			c_rNextColor.m_FirstColor.g,
			c_rNextColor.m_FirstColor.b,
			c_rNextColor.m_FirstColor.a,
			dwTransitionTime);
		aSkyObjectQuad.SetSrcColor(1,
			c_rColor.m_FirstColor.r,
			c_rColor.m_FirstColor.g,
			c_rColor.m_FirstColor.b,
			c_rColor.m_FirstColor.a);
		aSkyObjectQuad.SetTransition(1,
			c_rNextColor.m_FirstColor.r,
			c_rNextColor.m_FirstColor.g,
			c_rNextColor.m_FirstColor.b,
			c_rNextColor.m_FirstColor.a,
			dwTransitionTime);
		aSkyObjectQuad.SetSrcColor(2,
			c_rColor.m_FirstColor.r,
			c_rColor.m_FirstColor.g,
			c_rColor.m_FirstColor.b,
			c_rColor.m_FirstColor.a);
		aSkyObjectQuad.SetTransition(2,
			c_rNextColor.m_FirstColor.r,
			c_rNextColor.m_FirstColor.g,
			c_rNextColor.m_FirstColor.b,
			c_rNextColor.m_FirstColor.a,
			dwTransitionTime);
		aSkyObjectQuad.SetSrcColor(3,
			c_rColor.m_FirstColor.r,
			c_rColor.m_FirstColor.g,
			c_rColor.m_FirstColor.b,
			c_rColor.m_FirstColor.a);
		aSkyObjectQuad.SetTransition(3,
			c_rNextColor.m_FirstColor.r,
			c_rNextColor.m_FirstColor.g,
			c_rNextColor.m_FirstColor.b,
			c_rNextColor.m_FirstColor.a,
			dwTransitionTime);
	}
}

void CSkyBox::SetSkyColor(const TVectorGradientColor& c_rColorVector, const TVectorGradientColor& c_rNextColorVector, long lTransitionTime)
{
	unsigned long ulVectorGradientColornum = 0;
	unsigned long uck;
	for (unsigned char ucj = 0; ucj < 4; ++ucj)
	{
		TSkyObjectFace& aFace = m_Faces[ucj];
		ulVectorGradientColornum = 0;
		for (uck = 0; uck < aFace.m_SkyObjectQuadVector.size(); ++uck)
		{
			CSkyObjectQuad& aSkyObjectQuad = aFace.m_SkyObjectQuadVector[uck];

			aSkyObjectQuad.SetSrcColor(0,
				c_rColorVector[ulVectorGradientColornum].m_SecondColor.r,
				c_rColorVector[ulVectorGradientColornum].m_SecondColor.g,
				c_rColorVector[ulVectorGradientColornum].m_SecondColor.b,
				c_rColorVector[ulVectorGradientColornum].m_SecondColor.a);
			aSkyObjectQuad.SetTransition(0,
				c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.r,
				c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.g,
				c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.b,
				c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.a,
				lTransitionTime);
			aSkyObjectQuad.SetSrcColor(1,
				c_rColorVector[ulVectorGradientColornum].m_FirstColor.r,
				c_rColorVector[ulVectorGradientColornum].m_FirstColor.g,
				c_rColorVector[ulVectorGradientColornum].m_FirstColor.b,
				c_rColorVector[ulVectorGradientColornum].m_FirstColor.a);
			aSkyObjectQuad.SetTransition(1,
				c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.r,
				c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.g,
				c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.b,
				c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.a,
				lTransitionTime);
			aSkyObjectQuad.SetSrcColor(2,
				c_rColorVector[ulVectorGradientColornum].m_SecondColor.r,
				c_rColorVector[ulVectorGradientColornum].m_SecondColor.g,
				c_rColorVector[ulVectorGradientColornum].m_SecondColor.b,
				c_rColorVector[ulVectorGradientColornum].m_SecondColor.a);
			aSkyObjectQuad.SetTransition(2,
				c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.r,
				c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.g,
				c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.b,
				c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.a,
				lTransitionTime);
			aSkyObjectQuad.SetSrcColor(3,
				c_rColorVector[ulVectorGradientColornum].m_FirstColor.r,
				c_rColorVector[ulVectorGradientColornum].m_FirstColor.g,
				c_rColorVector[ulVectorGradientColornum].m_FirstColor.b,
				c_rColorVector[ulVectorGradientColornum].m_FirstColor.a);
			aSkyObjectQuad.SetTransition(3,
				c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.r,
				c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.g,
				c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.b,
				c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.a,
				lTransitionTime);

			ulVectorGradientColornum++;
		}
	}

	/////

	TSkyObjectFace& aFaceTop = m_Faces[4];
	ulVectorGradientColornum = 0;
	for (uck = 0; uck < aFaceTop.m_SkyObjectQuadVector.size(); ++uck)
	{
		CSkyObjectQuad& aSkyObjectQuad = aFaceTop.m_SkyObjectQuadVector[uck];

		aSkyObjectQuad.SetSrcColor(0,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.r,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.g,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.b,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.a);
		aSkyObjectQuad.SetTransition(0,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.r,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.g,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.b,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.a,
			lTransitionTime);
		aSkyObjectQuad.SetSrcColor(1,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.r,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.g,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.b,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.a);
		aSkyObjectQuad.SetTransition(1,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.r,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.g,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.b,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.a,
			lTransitionTime);
		aSkyObjectQuad.SetSrcColor(2,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.r,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.g,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.b,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.a);
		aSkyObjectQuad.SetTransition(2,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.r,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.g,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.b,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.a,
			lTransitionTime);
		aSkyObjectQuad.SetSrcColor(3,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.r,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.g,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.b,
			c_rColorVector[ulVectorGradientColornum].m_FirstColor.a);
		aSkyObjectQuad.SetTransition(3,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.r,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.g,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.b,
			c_rNextColorVector[ulVectorGradientColornum].m_FirstColor.a,
			lTransitionTime);
	}
	TSkyObjectFace& aFaceBottom = m_Faces[5];
	ulVectorGradientColornum = c_rColorVector.size() - 1;
	for (uck = 0; uck < aFaceBottom.m_SkyObjectQuadVector.size(); ++uck)
	{
		CSkyObjectQuad& aSkyObjectQuad = aFaceBottom.m_SkyObjectQuadVector[uck];

		aSkyObjectQuad.SetSrcColor(0,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.r,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.g,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.b,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.a);
		aSkyObjectQuad.SetTransition(0,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.r,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.g,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.b,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.a,
			lTransitionTime);
		aSkyObjectQuad.SetSrcColor(1,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.r,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.g,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.b,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.a);
		aSkyObjectQuad.SetTransition(1,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.r,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.g,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.b,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.a,
			lTransitionTime);
		aSkyObjectQuad.SetSrcColor(2,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.r,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.g,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.b,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.a);
		aSkyObjectQuad.SetTransition(2,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.r,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.g,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.b,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.a,
			lTransitionTime);
		aSkyObjectQuad.SetSrcColor(3,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.r,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.g,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.b,
			c_rColorVector[ulVectorGradientColornum].m_SecondColor.a);
		aSkyObjectQuad.SetTransition(3,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.r,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.g,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.b,
			c_rNextColorVector[ulVectorGradientColornum].m_SecondColor.a,
			lTransitionTime);
	}
}

void CSkyBox::StartTransition()
{
	m_bTransitionStarted = true;
	for (unsigned char ucj = 0; ucj < 6; ++ucj)
		m_Faces[ucj].StartTransition();
	m_FaceCloud.StartTransition();
}

void CSkyBox::Update()
{
	CSkyObject::Update();

	if (!m_bTransitionStarted)
		return;

	bool bResult = false;
	for (unsigned char uci = 0; uci < 6; ++uci)
		bResult = m_Faces[uci].Update() || bResult;
	bResult = m_FaceCloud.Update() || bResult;

	m_bTransitionStarted = bResult;
}

void CSkyBox::Render()
{
	// 2004.01.25 myevan 처리를 렌더링 후반으로 옮기고, DepthTest 처리
	STATEMANAGER.SaveRenderState(D3DRS_ZENABLE, true);
	STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, false);
	STATEMANAGER.SaveRenderState(D3DRS_LIGHTING, false);
	STATEMANAGER.SaveRenderState(D3DRS_FOGENABLE, false);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, false);

	STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);

	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	STATEMANAGER.SetTexture(1, NULL);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	STATEMANAGER.SetFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);

	STATEMANAGER.SetTransform(D3DTS_WORLD, &m_matWorld);

	// Render Face
	if (m_ucRenderMode == CSkyObject::SKY_RENDER_MODE_TEXTURE)
	{
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
		STATEMANAGER.SaveSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		STATEMANAGER.SaveSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

		for (unsigned int i = 0; i < 6; ++i)
		{
			CGraphicImageInstance* pFaceImageInstance = m_GraphicImageInstanceMap[m_Faces[i].m_strFaceTextureFileName];
			if (!pFaceImageInstance)
				break;

			STATEMANAGER.SetTexture(0, pFaceImageInstance->GetTextureReference().GetD3DTexture());

			m_Faces[i].Render();
		}

		//STATEMANAGER.SetTexture(0, NULL);

		STATEMANAGER.RestoreSamplerState(0, D3DSAMP_ADDRESSU);
		STATEMANAGER.RestoreSamplerState(0, D3DSAMP_ADDRESSV);
	}
	else
	{
		for (unsigned int i = 0; i < 6; ++i)
		{
			m_Faces[i].Render();
		}

		// Subtle warm atmospheric horizon glow
		STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
		STATEMANAGER.SaveRenderState(D3DRS_TEXTUREFACTOR, 0x1AFFC278);
		STATEMANAGER.SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TFACTOR);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TFACTOR);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);

		for (unsigned int i = 0; i < 4; ++i)
		{
			m_Faces[i].Render();
		}

		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		STATEMANAGER.RestoreRenderState(D3DRS_TEXTUREFACTOR);
		STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
		STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
	}

	STATEMANAGER.RestoreRenderState(D3DRS_LIGHTING);
	STATEMANAGER.RestoreRenderState(D3DRS_ZENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_FOGENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);

	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLOROP);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG1);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG2);
}

void CSkyBox::RenderSun(const D3DXVECTOR3& c_rv3SunDir, const D3DXCOLOR& c_rkSunColor)
{
	const float fSunLuma = c_rkSunColor.r * 0.299f + c_rkSunColor.g * 0.587f + c_rkSunColor.b * 0.114f;
	if (fSunLuma < 0.02f)
		return;

	CCamera* pCam = CCameraManager::Instance().GetCurrentCamera();
	if (!pCam)
		return;

	D3DXVECTOR3 v3SunDir = c_rv3SunDir;
	if (D3DXVec3LengthSq(&v3SunDir) < 0.0001f)
		v3SunDir = D3DXVECTOR3(-0.577f, -0.408f, -0.707f);
	else
		D3DXVec3Normalize(&v3SunDir, &v3SunDir);

	const D3DXVECTOR3 v3SunPos = pCam->GetEye() - v3SunDir * 8000.0f;
	const D3DXMATRIX& matInvView = pCam->GetInverseViewMatrix();
	const D3DXVECTOR3 v3Right(matInvView._11, matInvView._12, matInvView._13);
	const D3DXVECTOR3 v3Up(matInvView._21, matInvView._22, matInvView._23);

	const BYTE byR = (BYTE)min(255, max(0, (int)(min(1.0f, c_rkSunColor.r * 1.15f + 0.20f) * 255.0f)));
	const BYTE byG = (BYTE)min(255, max(0, (int)(min(1.0f, c_rkSunColor.g * 1.05f + 0.12f) * 255.0f)));
	const BYTE byB = (BYTE)min(255, max(0, (int)(min(1.0f, c_rkSunColor.b * 0.85f + 0.05f) * 255.0f)));
	const DWORD dwCoreColor   = D3DCOLOR_ARGB(255, 255, 252, 235);
	const DWORD dwInnerColor  = D3DCOLOR_ARGB(220, byR, byG, byB);
	const DWORD dwOuterColor  = D3DCOLOR_ARGB(0, byR, byG, byB);

	struct SSunVertex
	{
		float x, y, z;
		DWORD diffuse;
	};

	const int SEGMENTS = 24;
	const float fCoreRadius = 320.0f;
	const float fCoronaRadius = 1500.0f;

	SSunVertex aCoreFan[SEGMENTS + 2];
	aCoreFan[0] = { v3SunPos.x, v3SunPos.y, v3SunPos.z, dwCoreColor };
	for (int i = 0; i <= SEGMENTS; ++i)
	{
		const float fAngle = (float)i * (D3DX_PI * 2.0f / (float)SEGMENTS);
		const D3DXVECTOR3 vOff = (v3Right * cosf(fAngle) + v3Up * sinf(fAngle)) * fCoreRadius;
		aCoreFan[i + 1] = { v3SunPos.x + vOff.x, v3SunPos.y + vOff.y, v3SunPos.z + vOff.z, dwInnerColor };
	}

	SSunVertex aCoronaStrip[(SEGMENTS + 1) * 2];
	for (int i = 0; i <= SEGMENTS; ++i)
	{
		const float fAngle = (float)i * (D3DX_PI * 2.0f / (float)SEGMENTS);
		const D3DXVECTOR3 vDir = v3Right * cosf(fAngle) + v3Up * sinf(fAngle);
		const D3DXVECTOR3 vIn = v3SunPos + vDir * (fCoreRadius * 0.7f);
		const D3DXVECTOR3 vOut = v3SunPos + vDir * fCoronaRadius;
		aCoronaStrip[i * 2 + 0] = { vIn.x, vIn.y, vIn.z, dwInnerColor };
		aCoronaStrip[i * 2 + 1] = { vOut.x, vOut.y, vOut.z, dwOuterColor };
	}

	D3DXMATRIX matIdentity;
	D3DXMatrixIdentity(&matIdentity);
	STATEMANAGER.SaveTransform(D3DTS_WORLD, &matIdentity);

	STATEMANAGER.SaveRenderState(D3DRS_ZENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_LIGHTING, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_FOGENABLE, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
	STATEMANAGER.SaveFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE);

	STATEMANAGER.SetTexture(0, NULL);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);

	STATEMANAGER.DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, SEGMENTS * 2, aCoronaStrip, sizeof(SSunVertex));
	STATEMANAGER.DrawPrimitiveUP(D3DPT_TRIANGLEFAN, SEGMENTS, aCoreFan, sizeof(SSunVertex));

	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLOROP);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG1);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_ALPHAOP);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_ALPHAARG1);
	STATEMANAGER.RestoreFVF();
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
	STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
	STATEMANAGER.RestoreRenderState(D3DRS_CULLMODE);
	STATEMANAGER.RestoreRenderState(D3DRS_FOGENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_LIGHTING);
	STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ZENABLE);
	STATEMANAGER.RestoreTransform(D3DTS_WORLD);
}

static const char* s_szSkyVS = R"(
float4x4 g_matWorldViewProj : register(c0);

struct VS_INPUT
{
    float3 Position : POSITION0;
};

struct VS_OUTPUT
{
    float4 Position : POSITION0;
    float3 LocalDir : TEXCOORD0;
};

VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT output;
    output.Position = mul(float4(input.Position, 1.0f), g_matWorldViewProj);
    output.LocalDir = input.Position;
    return output;
}
)";

static const char* s_szSkyPS = R"(
float4 g_vSunDir       : register(c0); // xyz = sun light dir (pointing from sun)
float4 g_vSunColor     : register(c1); // rgb = sun/moon color
float4 g_vZenithColor  : register(c2); // rgb = zenith color
float4 g_vHorizonColor : register(c3); // rgb = horizon color
float4 g_vTimeStars    : register(c4); // x = timeSec, y = starsIntensity

struct VS_OUTPUT
{
    float4 Position : POSITION0;
    float3 LocalDir : TEXCOORD0;
};

float Hash21(float2 p)
{
    p = frac(p * float2(123.34f, 456.21f));
    p += dot(p, p + 45.32f);
    return frac(p.x * p.y);
}

float ValueNoise(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    f = f * f * (3.0f - 2.0f * f);
    float a = Hash21(i);
    float b = Hash21(i + float2(1.0f, 0.0f));
    float c = Hash21(i + float2(0.0f, 1.0f));
    float d = Hash21(i + float2(1.0f, 1.0f));
    return lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y);
}

float FBM(float2 p)
{
    float v = 0.0f;
    float a = 0.5f;
    for (int i = 0; i < 4; ++i)
    {
        v += a * ValueNoise(p);
        p = p * 2.03f + float2(17.1f, 31.7f);
        a *= 0.5f;
    }
    return v;
}

float4 ps_main(VS_OUTPUT input) : COLOR0
{
    float3 dir = normalize(input.LocalDir);
    float elev = saturate(dir.z);

    // Rayleigh-like zenith-to-horizon gradient (no cube seams)
    float3 sky = lerp(g_vHorizonColor.rgb, g_vZenithColor.rgb, pow(elev, 0.52f));

    // Mie forward scattering & sun/moon disc
    float3 L = normalize(-g_vSunDir.xyz);
    float cosTheta = dot(dir, L);
    float sunDot = saturate(cosTheta);

    float mieWide  = pow(sunDot, 8.0f) * 0.25f;
    float mieTight = pow(sunDot, 64.0f) * 0.40f;
    float disc     = smoothstep(0.9994f, 0.99985f, cosTheta) * 1.15f;
    sky += g_vSunColor.rgb * (mieWide + mieTight + disc) * g_vTimeStars.z;

    // Night & Full Moon Sky: Milky Way Band + Async Twinkling Stars + Shooting Stars + Moon Corona
    if (g_vTimeStars.y > 0.01f && dir.z > 0.02f)
    {
        float nightAlpha = g_vTimeStars.y * smoothstep(0.02f, 0.20f, dir.z);

        // 1. Milky Way Galaxy Band (diagonal nebula dust + dark dust lanes)
        float bandCoord = dir.x * 0.62f + dir.y * 0.55f - dir.z * 0.56f;
        float bandMask = exp(-bandCoord * bandCoord * 10.0f);
        float2 mwUV = float2(dir.x - dir.y, dir.z * 1.6f + dir.x * 0.4f) * 2.4f;
        float mwNebula = FBM(mwUV);
        float mwDust = smoothstep(0.42f, 0.72f, FBM(mwUV * 2.4f + float2(5.2f, 8.7f)));
        float3 mwColor = lerp(float3(0.06f, 0.12f, 0.30f), float3(0.16f, 0.09f, 0.32f), mwNebula);
        mwColor = lerp(mwColor, float3(0.36f, 0.25f, 0.14f), smoothstep(0.55f, 0.85f, mwNebula) * 0.55f);
        sky += mwColor * bandMask * (1.0f - mwDust * 0.65f) * nightAlpha * 0.85f;

        // 2. Asynchronous Twinkling Stars (2 layers with per-star phase/frequency & color temperature)
        float2 starUV1 = dir.xy / (dir.z + 0.32f) * 78.0f;
        float2 cell1 = floor(starUV1);
        float2 local1 = frac(starUV1) - 0.5f;
        float rnd1 = Hash21(cell1);
        if (rnd1 > 0.962f)
        {
            float d1 = length(local1);
            float freq1 = 1.6f + Hash21(cell1 + float2(19.3f, 4.1f)) * 4.4f;
            float phase1 = Hash21(cell1 + float2(7.1f, 13.7f)) * 6.2831f;
            float twinkle1 = 0.55f + 0.45f * sin(g_vTimeStars.x * freq1 + phase1);
            float3 tint1 = lerp(float3(0.75f, 0.86f, 1.0f), float3(1.0f, 0.91f, 0.72f), Hash21(cell1 + float2(3.7f, 9.2f)));
            sky += tint1 * smoothstep(0.22f, 0.02f, d1) * twinkle1 * nightAlpha;
        }

        float2 starUV2 = dir.xy / (dir.z + 0.38f) * 145.0f + float2(11.3f, 27.9f);
        float2 cell2 = floor(starUV2);
        float2 local2 = frac(starUV2) - 0.5f;
        float rnd2 = Hash21(cell2);
        if (rnd2 > 0.972f)
        {
            float d2 = length(local2);
            float freq2 = 2.0f + Hash21(cell2 + float2(5.1f, 23.4f)) * 5.0f;
            float phase2 = Hash21(cell2 + float2(14.9f, 2.3f)) * 6.2831f;
            float twinkle2 = 0.50f + 0.50f * sin(g_vTimeStars.x * freq2 + phase2);
            float3 tint2 = lerp(float3(0.80f, 0.88f, 1.0f), float3(1.0f, 0.94f, 0.80f), Hash21(cell2 + float2(8.1f, 6.4f)));
            sky += tint2 * smoothstep(0.20f, 0.02f, d2) * twinkle2 * nightAlpha * 0.75f;
        }

        // 3. Shooting Stars (every 8 seconds, thin bright meteor streak)
        float meteorSlot = floor(g_vTimeStars.x / 8.0f);
        float meteorT = frac(g_vTimeStars.x / 8.0f);
        if (meteorT < 0.16f)
        {
            float life = meteorT / 0.16f;
            float fade = sin(life * 3.14159f);
            float2 mStart = float2(Hash21(float2(meteorSlot, 1.3f)) - 0.5f, Hash21(float2(meteorSlot, 4.7f)) - 0.5f) * 1.3f;
            float2 mDir = normalize(float2(Hash21(float2(meteorSlot, 9.1f)) - 0.5f, Hash21(float2(meteorSlot, 13.7f)) - 0.5f));
            float2 mHead = mStart + mDir * (life * 0.55f);
            float2 mTail = mHead - mDir * 0.16f;
            float2 skyProj = dir.xy / (dir.z + 0.35f);
            float2 seg = mHead - mTail;
            float proj = saturate(dot(skyProj - mTail, seg) / max(dot(seg, seg), 0.0001f));
            float distSeg = length(skyProj - (mTail + seg * proj));
            float streak = exp(-distSeg * 180.0f) * proj * fade;
            sky += float3(0.85f, 0.94f, 1.0f) * streak * 2.2f * nightAlpha;
        }

        // 4. Moon Corona glow in night/full-moon direction
        float moonCorona = pow(sunDot, 16.0f) * 0.22f + pow(sunDot, 128.0f) * 0.45f;
        sky += float3(0.75f, 0.84f, 0.98f) * moonCorona * nightAlpha;
    }

    // Soft moving procedural clouds
    // Multi-layered procedural clouds with horizon haze blend
    if (dir.z > 0.01f)
    {
        float2 cloudUV1 = dir.xy / (dir.z + 0.16f) * 1.15f + float2(g_vTimeStars.x * 0.012f, g_vTimeStars.x * 0.007f);
        float2 cloudUV2 = dir.xy / (dir.z + 0.32f) * 2.10f - float2(g_vTimeStars.x * 0.008f, g_vTimeStars.x * 0.011f);
        float n1 = FBM(cloudUV1);
        float n2 = FBM(cloudUV2);
        float cloudMask1 = smoothstep(0.46f, 0.78f, n1) * smoothstep(0.01f, 0.22f, dir.z);
        float cloudMask2 = smoothstep(0.52f, 0.82f, n2) * smoothstep(0.05f, 0.30f, dir.z) * 0.45f;
        float3 cloudCol1 = lerp(g_vHorizonColor.rgb * 1.05f, g_vSunColor.rgb * 1.15f + float3(0.25f, 0.25f, 0.25f), 0.45f + 0.55f * pow(sunDot, 3.0f));
        float3 cloudCol2 = lerp(g_vZenithColor.rgb * 0.9f, g_vSunColor.rgb + float3(0.30f, 0.30f, 0.30f), 0.50f + 0.50f * pow(sunDot, 4.0f));
        sky = lerp(sky, cloudCol2, cloudMask2);
        sky = lerp(sky, cloudCol1, cloudMask1 * 0.65f);
    }

    // Smooth atmospheric horizon haze
    float horizonHaze = pow(1.0f - saturate(dir.z), 6.0f);
    sky = lerp(sky, g_vHorizonColor.rgb * 1.08f, horizonHaze * 0.45f);

    return float4(sky, 1.0f);
}
)";

static bool CompileEmbeddedSkyShader(LPDIRECT3DDEVICE9EX lpDevice, const char* c_szEntry, const char* c_szProfile, LPDIRECT3DVERTEXSHADER9* ppVS, LPDIRECT3DPIXELSHADER9* ppPS)
{
	LPD3DXBUFFER lpCode = NULL;
	LPD3DXBUFFER lpErr = NULL;
	const char* szSrc = ppVS ? s_szSkyVS : s_szSkyPS;
	HRESULT hr = D3DXCompileShader(szSrc, (UINT)strlen(szSrc), NULL, NULL, c_szEntry, c_szProfile, 0, &lpCode, &lpErr, NULL);
	if (FAILED(hr))
	{
		if (lpErr)
		{
			TraceError("SkyBox HLSL compile error (%s): %s", c_szEntry, (const char*)lpErr->GetBufferPointer());
			lpErr->Release();
		}
		safe_release(lpCode);
		return false;
	}
	safe_release(lpErr);
	if (ppVS)
		hr = lpDevice->CreateVertexShader((const DWORD*)lpCode->GetBufferPointer(), ppVS);
	else if (ppPS)
		hr = lpDevice->CreatePixelShader((const DWORD*)lpCode->GetBufferPointer(), ppPS);
	safe_release(lpCode);
	return SUCCEEDED(hr);
}

void CSkyBox::RenderAtmospheric(const D3DXVECTOR3& c_rv3SunDir, const D3DXCOLOR& c_rkSunColor, const D3DXCOLOR& c_rkZenithColor, const D3DXCOLOR& c_rkHorizonColor, float fStarsIntensity, float fGlareScale)
{
	if (!m_bSkyShaderTried && ms_lpd3dDevice)
	{
		m_bSkyShaderTried = true;
		CompileEmbeddedSkyShader(ms_lpd3dDevice, "vs_main", "vs_3_0", &m_lpSkyVS, NULL);
		CompileEmbeddedSkyShader(ms_lpd3dDevice, "ps_main", "ps_3_0", NULL, &m_lpSkyPS);
		if (!m_lpSkyVS || !m_lpSkyPS)
		{
			safe_release(m_lpSkyVS);
			safe_release(m_lpSkyPS);
		}
	}

	if (!m_lpSkyVS || !m_lpSkyPS)
	{
		Render();
		RenderSun(c_rv3SunDir, c_rkSunColor);
		return;
	}

	D3DXMATRIX matWVP;
	D3DXMatrixMultiply(&matWVP, &m_matWorld, &ms_matView);
	D3DXMatrixMultiply(&matWVP, &matWVP, &ms_matProj);
	D3DXMatrixTranspose(&matWVP, &matWVP);

	const float vfSunDir[4]   = { c_rv3SunDir.x, c_rv3SunDir.y, c_rv3SunDir.z, 0.0f };
	const float vfSunCol[4]   = { c_rkSunColor.r, c_rkSunColor.g, c_rkSunColor.b, 1.0f };
	const float vfZenith[4]   = { c_rkZenithColor.r, c_rkZenithColor.g, c_rkZenithColor.b, 1.0f };
	const float vfHorizon[4]  = { c_rkHorizonColor.r, c_rkHorizonColor.g, c_rkHorizonColor.b, 1.0f };
	const float vfTimeStars[4]= { ELTimer_GetMSec() * 0.001f, fStarsIntensity, fGlareScale, 0.0f };

	STATEMANAGER.SaveRenderState(D3DRS_ZENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_LIGHTING, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_FOGENABLE, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	STATEMANAGER.SaveFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);

	STATEMANAGER.SetVertexShader(m_lpSkyVS);
	STATEMANAGER.SetPixelShader(m_lpSkyPS);
	STATEMANAGER.SetVertexShaderConstant(0, (const float*)&matWVP, 4);
	STATEMANAGER.SetPixelShaderConstant(0, vfSunDir, 1);
	STATEMANAGER.SetPixelShaderConstant(1, vfSunCol, 1);
	STATEMANAGER.SetPixelShaderConstant(2, vfZenith, 1);
	STATEMANAGER.SetPixelShaderConstant(3, vfHorizon, 1);
	STATEMANAGER.SetPixelShaderConstant(4, vfTimeStars, 1);

	for (unsigned int i = 0; i < 6; ++i)
		m_Faces[i].Render();

	STATEMANAGER.SetVertexShader(NULL);
	STATEMANAGER.SetPixelShader(NULL);
	STATEMANAGER.RestoreFVF();
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_FOGENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_LIGHTING);
	STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ZENABLE);
}

void CSkyBox::RenderCloud()
{
	CGraphicImageInstance* pCloudGraphicImageInstance = m_GraphicImageInstanceMap[m_FaceCloud.m_strfacename];
	if (!pCloudGraphicImageInstance)
		return;

	// 2004.01.25 myevan 처리를 렌더링 후반으로 옮기고, DepthTest 처리
	STATEMANAGER.SaveRenderState(D3DRS_ZENABLE, true);
	STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, false);
	STATEMANAGER.SaveRenderState(D3DRS_LIGHTING, false);
	STATEMANAGER.SaveRenderState(D3DRS_FOGENABLE, false);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, true);
	STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
	STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR);

	STATEMANAGER.SaveTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);

	m_matTextureCloud._31 = m_fCloudPositionU;
	m_matTextureCloud._32 = m_fCloudPositionV;

	DWORD dwCurTime = CTimer::Instance().GetCurrentMillisecond();

	m_fCloudPositionU += m_fCloudScrollSpeedU * (float)(dwCurTime - m_dwlastTime) * 0.001f;
	if (m_fCloudPositionU >= 1.0f)
		m_fCloudPositionU = 0.0f;

	m_fCloudPositionV += m_fCloudScrollSpeedV * (float)(dwCurTime - m_dwlastTime) * 0.001f;
	if (m_fCloudPositionV >= 1.0f)
		m_fCloudPositionV = 0.0f;

	m_dwlastTime = dwCurTime;

	STATEMANAGER.SaveTransform(D3DTS_TEXTURE0, &m_matTextureCloud);

	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATEINVALPHA_ADDCOLOR);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);

	D3DXMATRIX matProjCloud;
	D3DXMatrixPerspectiveFovRH(&matProjCloud, D3DX_PI * 0.25f, 1.33333f, 50.0f, 999999.0f);
	STATEMANAGER.SetTransform(D3DTS_WORLD, &m_matWorldCloud);
	STATEMANAGER.SaveTransform(D3DTS_PROJECTION, &matProjCloud);
	STATEMANAGER.SetTexture(0, pCloudGraphicImageInstance->GetTexturePointer()->GetD3DTexture());
	m_FaceCloud.Render();
	STATEMANAGER.RestoreTransform(D3DTS_PROJECTION);

	STATEMANAGER.RestoreTransform(D3DTS_TEXTURE0);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS);

	STATEMANAGER.RestoreRenderState(D3DRS_LIGHTING);
	STATEMANAGER.RestoreRenderState(D3DRS_ZENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_FOGENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
	STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
}
