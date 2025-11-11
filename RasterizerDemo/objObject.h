#pragma once
#ifndef HeaderGuardForOBJ
#define HeaderGuardForOBJ

#include <DirectXMath.h> 
#include <vector>
#include <fstream>
#include <DirectXCollision.h>
#include <map>

#include "MeshD3D11.h"
#include "TextureSrvRtv.h"
#include "OBJ_Loader.h"
#include "particleSystem.h"

#define NAME_DXGI_OBJECT(object, name) object->SetPrivateData(WKPDID_D3DDebugObjectName, sizeof(char) * _countof(name), name)
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "dxgi.lib")
#include <dxgidebug.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

struct ColorInformation 
{
    ID3D11ShaderResourceView* ambient;
    ID3D11ShaderResourceView* diffuse;
    ID3D11ShaderResourceView* specular;

    //ComPtr<ID3D11ShaderResourceView*> ambient;
    //ComPtr<ID3D11ShaderResourceView*> diffuse;
    //ComPtr<ID3D11ShaderResourceView*> specular;
};

struct colorMaterial
{
    DirectX::XMVECTOR ambient;
    DirectX::XMVECTOR diffuse;
    DirectX::XMVECTOR specular;
    float CangetToColor;
};

//struct worldmatrix
//{
//    DirectX::XMMATRIX worldmatrix{};
//};

class objObject
{
private:
    //VecVetertax VertexVector{};
    objl::Loader LoadOBJ{};
    std::vector<objl::Loader> LoaderObj;
    //ColorInformation CI;

    DirectX::XMFLOAT3 translation = { 0.0f, 0.0f, 0.0f };

    //std::map<int, ConstantBufferD3D11*> constantBufferMaterial;

    //TextureSrvRtv* GetSrvOBJ(ID3D11Device* device, TextureSrvRtv* sendColorInformation,
    //    ColorInformation& CI, UINT index = 0);

public:
    std::vector<ConstantBufferD3D11> constantMaterial;

    std::vector<colorMaterial> CM;
public:
    objObject() = default;
    objObject(ID3D11Device* device, MeshD3D11* mesh, TextureSrvRtv* sendColorInformation,
        /*std::vector<ConstantBufferD3D11*>& constantBufferMaterial,*/ UINT sizeOfFile,
        std::string fileName, UINT INDEX);
    ~objObject() = default;
    // Fix for NAME_DXGI_OBJECT macro to work with std::string and char*
    void CreatingTextureSrvMesh(TextureSrvRtv* sendColorInformation, ID3D11Device* device,
        std::string fileName);

    bool CheckFiles(std::string& LoadOBJString, ID3D11Device* device, MeshD3D11* mesh,
        TextureSrvRtv* sendColorInformation,/* std::vector<ConstantBufferD3D11*>& constantBufferMaterial,*/
        UINT sizeOfFile, std::string fileName, UINT INDEX);

    void Initialize(ID3D11Device* device, MeshD3D11* mesh, TextureSrvRtv* sendColorInformation,
        /*std::vector<ConstantBufferD3D11*>& constantBufferMaterial,*/ UINT sizeOfFile,
        std::string fileName, UINT INDEX);
    void removeMaterial(int& INDEX);

    void GetSrvOBJ(ID3D11Device* device, TextureSrvRtv* sendColorInformation,
        ColorInformation& CI, std::string fileName, UINT INDEX);

    void creatingSrv(ID3D11Device* device, TextureSrvRtv* sendColorInformation,
        MeshData& MeshForVERTAXandINDEXandMESH, std::string fileName, UINT INDEX);

    objl::Loader GetloaderObj(int index, objl::Loader& LoadOBJ);
    std::vector<objl::Mesh> GetVertexElementOBJ(std::vector<objl::Mesh>& frustumCulling, UINT INDEX,
        objl::Loader& LoadOBJ);

    //void SetPositionX(float translationIndeX);
    //void SetPositionY(float translationIndeY);
    //void SetPositionZ(float translationIndeZ);

    //DirectX::XMFLOAT3 GetPosition();

};
#endif