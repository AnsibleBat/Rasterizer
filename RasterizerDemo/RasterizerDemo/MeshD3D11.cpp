#include "MeshD3D11.h"


void MeshD3D11::Initialize(ID3D11Device* device, const MeshData& meshInfo)
{
	vertexBuffer.Initialize(device, meshInfo.vertexInfo.sizeOfVertex,
		meshInfo.vertexInfo.nrOfVerticesInBuffer, meshInfo.vertexInfo.vertexData);

	indexBuffer.Initialize(device, meshInfo.indexInfo.nrOfIndicesInBuffer,
		meshInfo.indexInfo.indexData);

	for (int x = 0; x < meshInfo.subMeshInfo.size(); x++)
	{
		{
			SubMeshD3D11 SMD3D11;
			SMD3D11.Initialize
			(
				meshInfo.subMeshInfo[x].startIndexValue,
				meshInfo.subMeshInfo[x].nrOfIndicesInSubMesh,
				meshInfo.subMeshInfo[x].ambientTextureSRV.Get(),
				meshInfo.subMeshInfo[x].diffuseTextureSRV.Get(),
				meshInfo.subMeshInfo[x].specularTextureSRV.Get()
			);
			subMeshes.push_back(SMD3D11);
		}
	}
}

void MeshD3D11::BindMeshBuffers(ID3D11DeviceContext* context) const
{
	UINT stride = sizeof(VecVetertax::VertaxOBJ);
	UINT Offset = 0;
	ID3D11Buffer* VertaxBuffer = vertexBuffer.GetBuffer();

	context->IASetVertexBuffers(0, 1, &VertaxBuffer, &stride, &Offset);

	context->IASetIndexBuffer(indexBuffer.GetBuffer(), DXGI_FORMAT_R32_UINT, Offset);
}

void MeshD3D11::PerformSubMeshDrawCall(ID3D11DeviceContext* context, size_t subMeshIndex) const
{
	subMeshes[subMeshIndex].PerformDrawCall(context);
}

size_t MeshD3D11::GetNrOfSubMeshes() const
{
	return subMeshes.size();
}

ID3D11ShaderResourceView* MeshD3D11::GetAmbientSRV(size_t subMeshIndex) const
{
	return subMeshes[subMeshIndex].GetAmbientSRV();
}

ID3D11ShaderResourceView* MeshD3D11::GetDiffuseSRV(size_t subMeshIndex) const
{
	return subMeshes[subMeshIndex].GetDiffuseSRV();
}

ID3D11ShaderResourceView* MeshD3D11::GetSpecularSRV(size_t subMeshIndex) const
{
	return subMeshes[subMeshIndex].GetSpecularSRV();
}

SubMeshD3D11& MeshD3D11::GetSubMesh(size_t subMeshIndex)
{
    if (subMeshIndex >= subMeshes.size())
    {
        throw std::out_of_range("out of range");
    }
    return subMeshes[subMeshIndex];
}

const UINT MeshD3D11::GetVertexNr()
{
    return vertexBuffer.GetNrOfVertices();
}

const ID3D11Buffer* MeshD3D11::GetVertexData()
{
    return vertexBuffer.GetBuffer();
}
 



