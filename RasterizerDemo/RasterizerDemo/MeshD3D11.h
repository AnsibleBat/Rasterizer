#pragma once

#include <vector>

#include <d3d11_4.h>

#include "SubMeshD3D11.h"
#include "VertexBufferD3D11.h"
#include "IndexBufferD3D11.h"
#include "cameraSetting.h"

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

//detta kan skapa en error. testa det om det inte fungerar .lägg det i objObject igen.
// jag menar detta funktionen GetVertexElementOBJ
struct VecVetertax {
    struct VertaxOBJ
    {
        DirectX::XMFLOAT3 pos;
        DirectX::XMFLOAT3 nor;
        DirectX::XMFLOAT2 UV;
    };

    std::vector<VertaxOBJ> VertaxObjVec;
};

struct MeshData
{
	struct VertexInfo
	{
		size_t sizeOfVertex;
		size_t nrOfVerticesInBuffer;
		void* vertexData;
	} vertexInfo;

	struct IndexInfo
	{
		size_t nrOfIndicesInBuffer;
		uint32_t* indexData;
	} indexInfo;

	struct SubMeshInfo
	{
		size_t startIndexValue;
		size_t nrOfIndicesInSubMesh;
		//ID3D11ShaderResourceView* ambientTextureSRV;
		//ID3D11ShaderResourceView* diffuseTextureSRV;
		//ID3D11ShaderResourceView* specularTextureSRV;

        ComPtr<ID3D11ShaderResourceView> ambientTextureSRV;
        ComPtr<ID3D11ShaderResourceView> diffuseTextureSRV;
        ComPtr<ID3D11ShaderResourceView> specularTextureSRV;
	};

	std::vector<SubMeshInfo> subMeshInfo;
};

class MeshD3D11
{
private:
	//They are Initialized 
	std::vector<SubMeshD3D11> subMeshes{};
	VertexBufferD3D11 vertexBuffer{};
	IndexBufferD3D11 indexBuffer{};

public:
	MeshD3D11() = default;
    ~MeshD3D11() = default;
	MeshD3D11(const MeshD3D11& other) = delete;
	MeshD3D11& operator=(const MeshD3D11& other) = delete;
	MeshD3D11(MeshD3D11&& other) = delete;
	MeshD3D11& operator=(MeshD3D11&& other) = delete;

	void Initialize(ID3D11Device* device, const MeshData& meshInfo/*, const VecVetertax& VertexVec*/);

	void BindMeshBuffers(ID3D11DeviceContext* context) const;
	void PerformSubMeshDrawCall(ID3D11DeviceContext* context, size_t subMeshIndex) const;

	size_t GetNrOfSubMeshes() const;
	ID3D11ShaderResourceView* GetAmbientSRV(size_t subMeshIndex) const;
	ID3D11ShaderResourceView* GetDiffuseSRV(size_t subMeshIndex) const;
	ID3D11ShaderResourceView* GetSpecularSRV(size_t subMeshIndex) const;

    SubMeshD3D11& GetSubMesh(size_t subMeshIndex);
    const UINT GetVertexNr();
    const ID3D11Buffer* GetVertexData();
};