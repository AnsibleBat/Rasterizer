#include <array>
#include <d3d11.h>
#include <iostream>
#include <DirectXMath.h> 
#include <Windows.h>
#include <vector>
#include <fstream>
#include <string>
#include <stdio.h>
#include <map>

#include "CameraD3D11.h"
#include "VertexBufferD3D11.h"
#include "IndexBufferD3D11.h"
#include "ConstantBufferD3D11.h"
#include "DepthBufferD3D11.h"
#include "TextureSrvRtv.h"
#include "WindowHelper.h"
#include "D3D11Helper.h"
#include "PipelineHelper.h"
#include "cameraSetting.h"
#include "TextureHelper.h"
#include "SpotLightCollectionD3D11.h"
#include "SamplerD3D11.h"
#include "ParticleSystemObjekt.h"
#include "InputLayoutD3D11.h"
#include "ShaderD3D11.h"
#include "MeshD3D11.h"
#include "SubMeshD3D11.h"

#include "RenderDeferendRendering.h"
#include "ShadowMapping.h"
#include "renderShadowMapping.h"
#include "ParticleSystem.h"
#include "renderParticleSystem.h"
#include "CubeMapping.h"
#include "RenderCubeMapping.h"
#include "CreatingTessellation.h"
#include "RenderTessellation.h"
#include "frustumCulling.h"
//#include "renderFrustumCulling.h"
#include "QuadtreeClass.h"
#include "unbindFunction.h"
#include "objObject.h"
#include "visualization.h"
#include "constantBuffer.h"
#include "RenderlightCalulation.h"
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

#define NAME_DXGI_OBJECT(object, name) object->SetPrivateData(WKPDID_D3DDebugObjectName, sizeof(char) * _countof(name), name)
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "dxgi.lib")
#include <dxgidebug.h>

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow){
    //Sent the error to an textfile
    const char* fileName = "ReadError.txt";
    std::ofstream fileStream(fileName);
    std::cerr.rdbuf(fileStream.rdbuf());

    const UINT WIDTH = 1024;
    const UINT HEIGHT = 576;
    HWND window;

    std::ofstream ErrorFile;
    ErrorFile.open("ReadError.txt");
    std::streambuf* back = std::cerr.rdbuf();
    std::streambuf* CerrBuffer = ErrorFile.rdbuf();
    std::cerr.rdbuf(CerrBuffer);
    std::cerr << "the list of Error" << std::endl;

    if (!SetupWindow(hInstance, WIDTH, HEIGHT, nCmdShow, window))
    {
        std::cerr << "Failed to setup window!" << std::endl;
        return -1;
    }

    //WNDCLASSEXW wc = { sizeof(wc), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"ImGui Example", nullptr };

    //classes

    ID3D11Device* device = {};
    ID3D11DeviceContext* immediateContext;
    IDXGISwapChain* swapChain = {};
    ID3D11Texture2D* dsTexture;
    D3D11_VIEWPORT viewport;

    ShaderD3D11* vshader = new ShaderD3D11;
    ShaderD3D11* pshader = new ShaderD3D11;
    ShaderD3D11* cshader = new ShaderD3D11;

    ShaderD3D11* particleVshader = new ShaderD3D11;
    ShaderD3D11* particlePshader = new ShaderD3D11;
    ShaderD3D11* particleCshader = new ShaderD3D11;
    ShaderD3D11* particleGshader = new ShaderD3D11;
    TextureSrvRtv* particleTextureRtv = new TextureSrvRtv;

    SamplerD3D11* samplerState = new SamplerD3D11;
    ID3D11UnorderedAccessView* backBufferUAV;
    //ID3D11RenderTargetView* RTVCupemaping;
    ConstantBufferD3D11* constantBuffer = new ConstantBufferD3D11;
    SpotLightCollectionD3D11* shadowConstantBuffer = new SpotLightCollectionD3D11;

    CameraD3D11* cam = new CameraD3D11;
    CameraD3D11* secondCam = new CameraD3D11;
    ID3D11DepthStencilView* dsView;

    std::vector<CameraD3D11*> camLight {new CameraD3D11,new CameraD3D11,new CameraD3D11,new CameraD3D11};

    std::ifstream meshFile("uploadingMeshes.txt", std::ios_base::in);
    std::string selectMesh;
    std::vector<std::string> StringObJ = {};
    std::vector<std::string> textureForMesh;
    while (true)
    {
        if (meshFile >> selectMesh)
        {
            StringObJ.push_back({ selectMesh });
            if ("plane.obj" == selectMesh)
            {
                textureForMesh.push_back({ "fotboll.jpg" });
            }
            else if (("cube.obj" == selectMesh) && (textureForMesh.size() >= 9))
            {
                textureForMesh.push_back({ "white.jpg" });
            }
            else if ("cube.obj" == selectMesh)
            {
                textureForMesh.push_back({ "R.jpg" });
            }
            else if ("cylinder.obj" == selectMesh)
            {
                textureForMesh.push_back({ "flower.jpg" });
            }
            else if ("cylinderLeg.obj" == selectMesh)
            {
                textureForMesh.push_back({ "jorden_nasa.jpg" });
            }
            else
            {
                textureForMesh.push_back({ "smile.jpg" });
            }
        }

        if (meshFile.eof()) {
            break;
        }
    }
    std::vector<float>tessellationValues;

    std::vector<MeshD3D11*> mesh;
    for (int x = 0; x < StringObJ.size(); x++)
    {
        mesh.push_back(new MeshD3D11);
        if ("ball.obj" == StringObJ[x])
        {
            tessellationValues.push_back(1.0f);
        }
        else
        {
            tessellationValues.push_back(0.1f);
        }

    }

    std::vector<MeshD3D11*> meshSecond;
    std::vector<ConstantBufferD3D11*> constantBufferTessellationMesh;
    for (int x = 0; x < StringObJ.size() - 1; x++)
    {
        constantBufferTessellationMesh.push_back(new ConstantBufferD3D11);
    }

    InputLayoutD3D11* inputLayout = new InputLayoutD3D11;

    //ComPtr<SpotLightCollectionD3D11> lightSource;
    SpotLightCollectionD3D11* lightSource = new SpotLightCollectionD3D11;

    ParticleSystem* particleStruduredSrvUav = new ParticleSystem;

    TextureSrvRtv* sendColorInformation = new TextureSrvRtv;

    TextureSrvRtv* rtvBackBUffer = new TextureSrvRtv;
    TextureSrvRtv* shaderResourseView = new TextureSrvRtv;
    TextureSrvRtv* LoadPicture = new TextureSrvRtv;

    std::vector<TextureSrvRtv*> gbuffer;
    for (int x = 0; x < 5; x++)
    {
        gbuffer.push_back(new TextureSrvRtv);
    }

    std::vector<TextureSrvRtv*> gbuffer1;
    for (int x = 0; x < 5; x++)
    {
        gbuffer1.push_back(new TextureSrvRtv);
    }

    D3D11_VIEWPORT shadowViewport{};
    SamplerD3D11* shadowSamplerState = new SamplerD3D11;

    CameraD3D11* camParticle = new CameraD3D11;
    ConstantBufferD3D11* cameraPosition = new ConstantBufferD3D11;
    InputLayoutD3D11* inputLayoutParticle = new InputLayoutD3D11;

    TextureSrvRtv* textureSrvRtvCubeMapping = new TextureSrvRtv;
    TextureSrvRtv* textureDsvCubeMapping = new TextureSrvRtv;

    std::vector<CameraD3D11*> cameraVector;
    cameraVector.resize(6);
    cameraVector[POSITIVE_X] = new CameraD3D11;
    cameraVector[NEGATIVE_X] = new CameraD3D11;
    cameraVector[POSITIVE_Y] = new CameraD3D11;
    cameraVector[NEGATIVE_Y] = new CameraD3D11;
    cameraVector[POSITIVE_Z] = new CameraD3D11;
    cameraVector[NEGATIVE_Z] = new CameraD3D11;

    std::vector<ConstantBufferD3D11*> constantBufferCubeCamera;
    constantBufferCubeCamera.push_back(new ConstantBufferD3D11);
    constantBufferCubeCamera.push_back(new ConstantBufferD3D11);
    constantBufferCubeCamera.push_back(new ConstantBufferD3D11);
    constantBufferCubeCamera.push_back(new ConstantBufferD3D11);
    constantBufferCubeCamera.push_back(new ConstantBufferD3D11);
    constantBufferCubeCamera.push_back(new ConstantBufferD3D11);

    D3D11_VIEWPORT cubeMappingViewport{};
    SamplerD3D11* cubeMappingSampler = new SamplerD3D11;
    InputLayoutD3D11* inputLayoutCubeMapping = new InputLayoutD3D11;
    ShaderD3D11* cubeMappingVshader = new ShaderD3D11;
    ShaderD3D11* cubeMappingVshaderTwo = new ShaderD3D11;
    ShaderD3D11* cubeMappingPshader = new ShaderD3D11;
    ShaderD3D11* cubeMappingPshaderTwo = new ShaderD3D11;
    ConstantBufferD3D11* lightConstantCube = new ConstantBufferD3D11;

    std::vector<ConstantBufferD3D11*> constantBufferCube;
    constantBufferCube.push_back(new ConstantBufferD3D11);
    constantBufferCube.push_back(new ConstantBufferD3D11);
    constantBufferCube.push_back(new ConstantBufferD3D11);
    constantBufferCube.push_back(new ConstantBufferD3D11);
    constantBufferCube.push_back(new ConstantBufferD3D11);
    constantBufferCube.push_back(new ConstantBufferD3D11);

    InputLayoutD3D11* inputLayoutTessellation = new InputLayoutD3D11;
    ShaderD3D11* tesseletationHshader = new ShaderD3D11;
    ShaderD3D11* tesseletationDshader = new ShaderD3D11;
    ID3D11RasterizerState* rasterState{};

    ConstantBufferD3D11* constantBufferTREE = new ConstantBufferD3D11;

    objObject* creatingObj = new objObject;
    ConstantBufferD3D11* constantOBJ = new ConstantBufferD3D11;
    ParticleSystem* structuredBufferOBJ = new ParticleSystem;

    QuadTree< DirectX::BoundingBox>* tree = new QuadTree< DirectX::BoundingBox>;

    std::vector<ConstantBufferD3D11*> centerPosition;
    for (int x = 0; x < StringObJ.size(); x++)
    {
        if (x >= 9 && x <= 13)
            continue;
        centerPosition.push_back(new ConstantBufferD3D11);
    }
    std::vector<std::vector<std::vector<DirectX::XMMATRIX>>> WMOBJ;

    objObject* gettingTranslation = new objObject;

    ID3D11RenderTargetView* nullumgil = nullptr;

    objObject* materialLoading = new objObject;
    std::vector<ConstantBufferD3D11*> constantBufferMaterial;

    std::vector<DirectX::XMFLOAT3> translationChaninger;
    std::vector<DirectX::XMFLOAT3> translationObject;

    ConstantBufferD3D11* gBuffertestChanger = new ConstantBufferD3D11;

    ShaderD3D11* shadowPshader = new ShaderD3D11;
    ShaderD3D11* shadowVshader = new ShaderD3D11;
    InputLayoutD3D11* shadowInputLayout = new InputLayoutD3D11;
    ConstantBufferD3D11* constantbufferShadow = new ConstantBufferD3D11;
    ConstantBufferD3D11* constantbufferSecondCamera = new ConstantBufferD3D11;

    translationChaninger.resize(StringObJ.size());

    //that open the files and can't write to it 
    std::ifstream myfile("currentPos.txt", std::ios_base::in);
    float posx, posy, posz;
    for (int q = 0; q < StringObJ.size(); q++)
    {
        if (myfile >> posx >> posy >> posz)
        {
            translationObject.push_back({ posx, posy, posz });
        }
        translationChaninger[q] = translationObject[q];
    }


    std::ifstream lightFile("lightPos.txt", std::ios_base::in);

    float lightx, lighty, lightz;

    std::vector<DirectX::XMFLOAT3> translationLightChaninger{ 4 };
    std::vector<DirectX::XMFLOAT3> translationLight;

    int meshIndexCopingLight = 9;
    //light are 9 10 and 11
    for (int x = 0; x < translationLightChaninger.size(); x++)
    {
        if (lightFile >> lightx >> lighty >> lightz)
        {
            translationLight.push_back({ lightx, lighty, lightz });
        }
        translationLightChaninger[x] = translationLight[x];
        translationChaninger[meshIndexCopingLight++] = translationLightChaninger[x];
    }

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Platform/Renderer backends

    if (!SetupD3D11(WIDTH, HEIGHT, window, device, immediateContext, swapChain,
        rtvBackBUffer, dsTexture, dsView, viewport, backBufferUAV))
    {
        std::cerr << "Failed to setup d3d11!" << std::endl;
        return -1;
    }
    NAME_DXGI_OBJECT(device, "MyDevice");
    NAME_DXGI_OBJECT(immediateContext, "MyImmediateContext");
    NAME_DXGI_OBJECT(swapChain, "MySwapChain");
    NAME_DXGI_OBJECT(rtvBackBUffer->GetRTV(), "MyRTVBackBuffer");
    NAME_DXGI_OBJECT(dsTexture, "dsTexture");
    NAME_DXGI_OBJECT(dsView, "MyDSV");
    NAME_DXGI_OBJECT(backBufferUAV, "MyBackBufferUAV");


    ImGui_ImplWin32_Init(window);
    ImGui_ImplDX11_Init(device, immediateContext);

    if (!SetupPipeline(device, vshader, pshader, inputLayout, cshader))
    {
        std::cerr << "Failed to setup pipeline!" << std::endl;
        return -1;
    }

    UINT index = 0;
    if (!visualization(creatingObj, device, mesh,
        sendColorInformation, StringObJ, /*constantBufferMaterial,*/
        index, textureForMesh))
    {
        std::cerr << "Failed to setup Texture!" << std::endl;
        return -1;
    }

    //(sendColorInformation->GetTexture(), "MySendColorInformationTexture");
    if (sendColorInformation != nullptr)
    {
        if (sendColorInformation->GetTexture() != nullptr)
            NAME_DXGI_OBJECT(sendColorInformation->GetTexture() , "MySendColorInformationTexture");

        if (sendColorInformation->GetSRV() != nullptr)
            NAME_DXGI_OBJECT(sendColorInformation->GetSRV(), "MySendColorInformationSRV");

        //if (sendColorInformation->GetRTV() != nullptr)
        //    NAME_DXGI_OBJECT(sendColorInformation->GetRTV(), "MySendColorInformationRTV");

        //if (sendColorInformation->GetDSVOneElement() != nullptr)
        //    NAME_DXGI_OBJECT(sendColorInformation->GetDSVOneElement(), "MySendColorInformationDSV");

    }

    for (MeshD3D11*& relaseMesh : mesh)
    {
        for(int x = 0; x < relaseMesh->GetNrOfSubMeshes(); x++)
        {
            if (relaseMesh->GetAmbientSRV(x) != nullptr)
                NAME_DXGI_OBJECT(relaseMesh->GetAmbientSRV(x), "MyMeshA");
            if (relaseMesh->GetDiffuseSRV(x) != nullptr)
                NAME_DXGI_OBJECT(relaseMesh->GetDiffuseSRV(x), "MyMeshD");
            if (relaseMesh->GetSpecularSRV(x) != nullptr)
                NAME_DXGI_OBJECT(relaseMesh->GetSpecularSRV(x), "MyMeshS");
        }
    }

    if (!CameraSetting(device, cam, cameraVector, translationObject, camLight, translationLightChaninger,
        secondCam))
    {
        std::cerr << "Failed to create camera setting!" << std::endl;
        return -1;
    }
    NAME_DXGI_OBJECT(cam->GetConstantBuffer(), "MyCameraBuffer");
    NAME_DXGI_OBJECT(cameraVector[0]->GetConstantBuffer(), "MyCameraBufferPositiveX");


    if (!ConstantBuffer(device, constantBuffer,
        cam, camParticle, cameraPosition, cameraVector,
        constantBufferCube, constantBufferCubeCamera))
    {
        std::cerr << "Failed to constant Buffer!" << std::endl;
        return -1;
    }
    NAME_DXGI_OBJECT(constantBuffer->GetBuffer(), "MyConstantBuffer");
    NAME_DXGI_OBJECT(cameraPosition->GetBuffer(), "MyCameraPositionBuffer");
    NAME_DXGI_OBJECT(constantBufferCube[0]->GetBuffer(), "MyConstantBufferCubePositiveX");

    if (!TheTextureVariabels(device, samplerState, LoadPicture
        /*lightSource, shaderResourseView, immediateContext*/))
    {
        std::cerr << "Failed to setup Texture!" << std::endl;
        return -1;
    }

    //NAME_DXGI_OBJECT(LoadPicture->GetSRV(), "MyTexture");
    NAME_DXGI_OBJECT(samplerState->GetSamplerState(), "MySamplerState");
    NAME_DXGI_OBJECT(LoadPicture->GetSRV(), "MyLoadPictureSRV");
    NAME_DXGI_OBJECT(LoadPicture->GetTexture(), "MyLoadPictureSRV");


    for (int x = 0; x < gbuffer.size(); x++)
    {
        GbufferFunction(device, gbuffer[x]);
    }

    if (!ShadowMapping(device, lightSource, shadowViewport, WIDTH, HEIGHT,
        shadowSamplerState, shadowPshader, shadowVshader, shadowInputLayout))
    {
        std::cerr << "Failed to setup ShadowMapping" << std::endl;
    }
    

    if (!particleSystem(device, particleStruduredSrvUav,
        particleVshader, particlePshader, particleCshader,
        particleGshader, particleTextureRtv, inputLayoutParticle,
        immediateContext))
    {
        std::cerr << "Failed to setup particleSystem!" << std::endl;
        return -1;
    }

    if (!CubeMapping(device, textureSrvRtvCubeMapping, textureDsvCubeMapping,
        cubeMappingViewport, inputLayoutCubeMapping, cubeMappingVshader,
        cubeMappingVshaderTwo, cubeMappingPshader, cubeMappingSampler,
        cubeMappingPshaderTwo, lightConstantCube, immediateContext))
    {
        std::cerr << "Failed to setup cupeMapping!" << std::endl;
        return -1;
    }

    for(int x = 0; x < 6; x++)
    {
        if (sendColorInformation->GetRTVCupeMapping(x) != nullptr)
            NAME_DXGI_OBJECT(sendColorInformation->GetRTVCupeMapping(x), "MySendColorInformationCube");
    }

    if (!Tessellation(device, tesseletationHshader, tesseletationDshader,
        inputLayoutTessellation, rasterState))
    {
        std::cerr << "Failed to setup tessellation!" << std::endl;
        return -1;
    }

    //bobobobobo

    MSG msg = { };
    bool useFrustum = true;

    UINT selectingMesh = 0;
    UINT selectingLight = 0;
    float moveRotationLight = 0.1f;
    float lightRotationCamera = 0.0001f;
    float moveRotationX = 0.1f;
    float speed = 0.1f;

    static ImGuizmo::OPERATION mCurrentGizmoOperation = ImGuizmo::TRANSLATE;
    static ImGuizmo::MODE mCurrentGizmoMode = ImGuizmo::WORLD;
    static bool useSnap = false;
    static float snap[3] = { 1.0f, 1.0f, 1.0f };
    bool useWindow = true;
    float camDistance = 8.0f;
    int gizmoCount = 1;
    int lastUsing = 0;
    int countMeshes = 0;

    bool show_demo_window = true;
    bool translationKeybord = false;
    bool translationKeybordForLight = false;
    bool translationXYZ = false;
    bool tessellation = false;
    bool addDeleteMesh = false;
    bool ChangeRotationWithMouse = false;
    bool wireFrame = false;

    bool deleteMeshWindow = false;

    bool toNotMoveCameraAndMesh = true;

    bool diffuseTest = true, amibentTest = true, specularTest = true;
    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    objObject* meshDiraction = new objObject;
    float vec3a[3] = { 0.0f, 0.0f, 0.0f };

    DirectX::XMFLOAT3 secondCamPosition = { 5.0f, 5.0f, -40.0f };
    bool firstPersonCamera = true;

    myfile.close();
    lightFile.close();
    while (!(GetKeyState(VK_ESCAPE) & 0x8000) && msg.message != WM_QUIT)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);

            DispatchMessage(&msg);
        }

        ComPtr <ID3DUserDefinedAnnotation> renderdocTracker;
        immediateContext->QueryInterface(__uuidof(ID3DUserDefinedAnnotation), (void**)renderdocTracker.GetAddressOf());

        // (Your code process and dispatch Win32 messages)
        // Start the Dear ImGui frame
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        {
            ImGui::Checkbox("Translation with keybord", &translationKeybord);
            ImGui::Checkbox("Translation with x,y,z light", &translationKeybordForLight);
            ImGui::Checkbox("Translation with x,y,z", &translationXYZ);
            ImGui::Checkbox("Tessellellation", &tessellation);
            if (tessellation)
            {
                ImGui::SameLine();
                ImGui::Checkbox("WireFrame", &wireFrame);
            }
            ImGui::Checkbox("Change rotation with mouse", &ChangeRotationWithMouse);

            if(ChangeRotationWithMouse)
            {
                ImGui::Begin("mouse speed   ");
                ImGui::SliderFloat("Change mouse speed", &moveRotationX, 0.1f, 4.0f);
                ImGui::End();
            }

            ImGui::Checkbox("Adding or deleting a mesh", &addDeleteMesh);

            ImGui::Checkbox("ambientTest", &amibentTest);
            ImGui::SameLine();
            ImGui::Checkbox("diffuseTest", &diffuseTest);
            ImGui::SameLine();
            ImGui::Checkbox("specularTest", &specularTest);

            ImGui::Begin("rotation of cameraLight");
            ImGui::PushID(0);
            ImGui::SliderFloat("rotation speed", &moveRotationLight, 0.0f, 1000.0f);
            ImGui::PopID();

            ImGui::PushID(1);
            ImGui::InputFloat3("input float3", reinterpret_cast<float*>(&secondCamPosition));

            ImGui::Checkbox("first person camera", &firstPersonCamera);
            ImGui::PopID();
            ImGui::End();
        }

        {
            if (translationKeybordForLight)
            {
                ImGui::Begin("Writing translation for light", &translationKeybordForLight);                          // Create a window called "Hello, world!" and append into it.
                for (int selectedLight = 0; selectedLight < 4; selectedLight++)
                {
                    ImGui::PushID(selectedLight);
                    ImGui::Text("The light = %s", translationLightChaninger[selectedLight]);
                    ImGui::Text("");
                    ImGui::InputFloat3("input float3", reinterpret_cast<float*>(&translationLightChaninger[selectedLight]));
                    ImGui::PopID();
                }
                ImGui::End();
            }
        }

        // 2. Show a simple window that we create ourselves. We use a Begin/End pair to create a named window.
        {
            if (translationKeybord)
            {
                ImGui::Begin("Moving translation with j,k,l,i,u,o", &translationKeybord);                          // Create a window called "Hello, world!" and append into it.

                for (int selectedCounter = 0; selectedCounter < StringObJ.size(); selectedCounter++)
                {
                    ImGui::PushID(selectedCounter);
                    if (ImGui::Button("change mesh"))
                    {
                        selectingMesh = selectedCounter; // Store the clicked counter
                        ImGui::PopID();
                        break; // Exit the loop immediately
                    }
                    ImGui::Text("The mesh = %s", StringObJ[selectedCounter].c_str());

                    ImGui::Text("");
                    ImGui::PopID();
                }

                // Display which counter was selected
                if (selectingMesh >= 0)
                {
                    ImGui::Text("Selected mesh: %s", StringObJ[selectingMesh].c_str());

                }
                ImGui::SameLine();

                ImGui::End();
            }
        }

        {
            if (translationXYZ)
            {
                ImGui::Begin("Writing translation", &translationXYZ);                          // Create a window called "Hello, world!" and append into it.
                for (int selectedCounter = 0; selectedCounter < StringObJ.size(); selectedCounter++)
                {
                    ImGui::PushID(selectedCounter);
                    ImGui::Text("The mesh = %s", StringObJ[selectedCounter].c_str());
                    ImGui::Text("");
                    ImGui::InputFloat3("input float3", reinterpret_cast<float*>(&translationObject[selectedCounter]));
                    ImGui::PopID();
                }
                ImGui::End();
            }
        }

        {
            if (addDeleteMesh)
            {
                ImGui::Begin("adding or deleting a mesh", &addDeleteMesh);                          // Create a window called "Hello, world!" and append into it.
                if (ImGui::Button("add cube"))
                {
                    std::ofstream uploadingMeshes("uploadingMeshes.txt", std::ios::app);
                    uploadingMeshes << "cube.obj" << std::endl;
                    StringObJ.push_back("cube.obj");
                    mesh.push_back(new MeshD3D11);
                    centerPosition.push_back(new ConstantBufferD3D11);
                    constantBufferTessellationMesh.push_back(new ConstantBufferD3D11);
                    tessellationValues.push_back(0.1f);
                    textureForMesh.push_back("white.jpg");

                    std::ofstream myfile("currentPos.txt", std::ios_base::app);
                    if (myfile.is_open())
                    {
                        myfile << "0 0 0" << std::endl;
                        translationObject.push_back({ 0,0,0 });
                        createOBJ(creatingObj, device, mesh,
                            sendColorInformation, StringObJ,
                            /*constantBufferMaterial, */index, textureForMesh);

                        myfile.close();
                    }
                    else
                    {
                        return -1;
                    }
                }

                if (ImGui::Button("add plane"))
                {
                    std::ofstream uploadingMeshes("uploadingMeshes.txt", std::ios::app);
                    uploadingMeshes << "plane.obj" << std::endl;
                    StringObJ.push_back("plane.obj");
                    centerPosition.push_back(new ConstantBufferD3D11);
                    constantBufferTessellationMesh.push_back(new ConstantBufferD3D11);
                    mesh.push_back(new MeshD3D11);
                    tessellationValues.push_back(0.1f);
                    textureForMesh.push_back("white.jpg");

                    std::ofstream myfile("currentPos.txt", std::ios_base::app);
                    if (myfile.is_open())
                    {
                        myfile << "0 0 0" << std::endl;
                        translationObject.push_back({ 0,0,0 });
                        createOBJ(creatingObj, device, mesh,
                            sendColorInformation, StringObJ,
                            /*constantBufferMaterial,*/ index, textureForMesh);

                        myfile.close();
                    }
                    else
                    {
                        return -1;
                    }
                }

                if (ImGui::Button("add sphere"))
                {
                    std::ofstream uploadingMeshes("uploadingMeshes.txt", std::ios::app);
                    uploadingMeshes << "ball.obj" << std::endl;
                    StringObJ.push_back("ball.obj");
                    centerPosition.push_back(new ConstantBufferD3D11);
                    constantBufferTessellationMesh.push_back(new ConstantBufferD3D11);
                    mesh.push_back(new MeshD3D11);
                    tessellationValues.push_back(1.0f);
                    textureForMesh.push_back("white.jpg");

                    std::ofstream myfile("currentPos.txt", std::ios_base::app);
                    if (myfile.is_open())
                    {
                        myfile << "0 0 0" << std::endl;
                        translationObject.push_back({ 0,0,0 });
                        createOBJ(creatingObj, device, mesh,
                            sendColorInformation, StringObJ,
                            /*constantBufferMaterial,*/ index, textureForMesh);

                        myfile.close();
                    }
                    else
                    {
                        return -1;
                    }
                }

                if (ImGui::Button("delete mesh"))
                {
                    deleteMeshWindow = !deleteMeshWindow;
                }

                if(deleteMeshWindow)
                {
                    ImGui::Begin("which mesh do you want to delete", &deleteMeshWindow);
                    for (int selectedCounter = 0; selectedCounter < StringObJ.size(); selectedCounter++)
                    {
                        ImGui::PushID(selectedCounter);
                        if (ImGui::Button("which Mesh"))
                        {
                            //selectingMesh = selectedCounter; // Store the clicked counter'
                            selectedCounter--;
                            centerPosition.erase(centerPosition.begin() + selectedCounter);
                            constantBufferTessellationMesh.erase(constantBufferTessellationMesh.begin() + selectedCounter);
                            selectedCounter++;

                            tessellationValues.erase(tessellationValues.begin() + selectedCounter);

                            StringObJ.erase(StringObJ.begin() + selectedCounter);
                            std::ofstream updateFileMesh("uploadingMeshes.txt", std::ios::out);
                            index--;
                            for (int x = 0; x < StringObJ.size(); x++)
                            {
                                updateFileMesh << StringObJ[x] << std::endl;
                            }

                            mesh.erase(mesh.begin() + selectedCounter);
                            translationObject.erase(translationObject.begin() + selectedCounter);

                            std::ofstream updatePos("currentPos.txt", std::ios_base::out);
                            for (int x = 0; x < StringObJ.size(); x++)
                            {
                                updatePos << translationObject[x].x << " " << translationObject[x].y << " " << translationObject[x].z << std::endl;
                            }

                            creatingObj->removeMaterial(selectedCounter);

                            ImGui::PopID();
                            break; // Exit the loop immediately
                        }
                        ImGui::Text("The mesh = %s", StringObJ[selectedCounter].c_str());

                        ImGui::Text("");
                        ImGui::PopID();
                    }
                    ImGui::SameLine();
                    ImGui::End();
                }

                ImGui::End();
            }

            ImGui::Begin("My Window");
            if(ImGui::IsWindowFocused())
            {
                ImGui::Text("Meshes: %d", countMeshes);
            }
            
            ImGui::End();
        }

        //imguizmo.cpp
        //Arrows(mCurrentGizmoOperation, mCurrentGizmoMode, useSnap, snap, useWindow,
        //    camDistance, gizmoCount, Cam, lastUsing, creatingObj, StringObJ, selectingMesh,
        //    HEIGHT, WIDTH);



        renderdocTracker->BeginEvent(L"updateConstant+strctured");
        static float movement = 0.0f;
        auto start = std::chrono::steady_clock::now();
        if(firstPersonCamera)
            updateCreateConstantBuffer(immediateContext, constantBuffer, cam, movement,
                moveRotationX, speed, toNotMoveCameraAndMesh, ChangeRotationWithMouse);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<float, std::milli> interval(end - start);

        movement = interval.count();

        updateConstantBufferParticle(immediateContext, camParticle, cameraPosition, movement,
            moveRotationX, speed, toNotMoveCameraAndMesh, ChangeRotationWithMouse);

        UpdateMateral(immediateContext, constantBufferMaterial, creatingObj);

        Objposition(mesh, selectingMesh, translationObject, gettingTranslation, translationChaninger,
            toNotMoveCameraAndMesh, ChangeRotationWithMouse);

        updateCube(cameraVector, constantBufferCube, immediateContext, constantBufferCubeCamera);
        ConstantBUfferTesselation(device, centerPosition, immediateContext, StringObJ,
            translationObject, constantBufferTessellationMesh, tessellationValues);

        //ConstantBufferOBJ(device, constantOBJ, immediateContext);

        StructuredbufferLight(device, immediateContext, lightSource, selectingLight, translationLightChaninger,
            moveRotationLight, camLight);
        
        if (lightSource->constantBuffer.GetBuffer() != nullptr)
            NAME_DXGI_OBJECT(lightSource->constantBuffer.GetBuffer(), "MyConstantBufferLight");

        if (lightSource->GetLightBufferSRV() != nullptr)
            NAME_DXGI_OBJECT(lightSource->GetLightBufferSRV(), "MyLightSRV");

        for (int x = 0; x < lightSource->GetNrOfLights(); x++)
        {
            if (lightSource->GetLightCameraConstantBuffer(x) != nullptr)
                NAME_DXGI_OBJECT(lightSource->GetLightCameraConstantBuffer(x), "MyConstantCameraBufferLight");

            if (lightSource->GetShadowMapDSV(x) != nullptr)
                NAME_DXGI_OBJECT(lightSource->GetShadowMapDSV(x), "MyLightDSV");
        }

        if (lightSource->GetShadowMapsSRV() != nullptr)
            NAME_DXGI_OBJECT(lightSource->GetShadowMapsSRV(), "MyShadowSRV");

        renderdocTracker->EndEvent();

        constantbufferGbufferChangerTest(device, gBuffertestChanger, immediateContext, diffuseTest, amibentTest, specularTest);
        CameraInformationSecond(device, secondCam, secondCamPosition, speed, firstPersonCamera);
        if(!firstPersonCamera)
        {
            secondCamPosition = secondCam->GetPosition();
            translationChaninger[13] = secondCamPosition;
            selectingMesh = 13;
        }

        std::vector<std::vector<objl::Mesh>> writingMesh{};
        if (!frustumCulling(device, immediateContext, mesh, creatingObj,
            secondCam, writingMesh, tree, countMeshes))
        {
            std::cerr << "Failed to setup frustumCulling!" << std::endl;
            return -1;
        }

        renderdocTracker->BeginEvent(L"shadowMapping");
        renderShadowMaping(immediateContext, inputLayout, shadowPshader, shadowVshader,
            shadowViewport, lightSource, mesh, shadowSamplerState, writingMesh,
            constantBuffer, device, cam, translationLightChaninger, shadowConstantBuffer,
            constantbufferShadow, camLight, lightRotationCamera);
        renderdocTracker->EndEvent();

        renderdocTracker->BeginEvent(L"deferendrendering");
        deferendRenderingRender(immediateContext, rtvBackBUffer, dsView, viewport, vshader,
            pshader, inputLayout, samplerState, backBufferUAV, constantBuffer,
            cam, mesh, gbuffer, LoadPicture, writingMesh, device, materialLoading,
            creatingObj, gBuffertestChanger, index, constantbufferSecondCamera, secondCam);
        renderdocTracker->EndEvent();

        if (tessellation)
        {
            renderdocTracker->BeginEvent(L"tesselation");
            RenderTesselation(immediateContext, inputLayoutTessellation, tesseletationHshader,
                tesseletationDshader, pshader,
                cameraPosition, rtvBackBUffer, dsView, mesh, rasterState,
                constantBuffer, centerPosition, writingMesh, cam, device,
                gbuffer, constantBufferTessellationMesh, wireFrame,
                constantbufferSecondCamera, secondCam);

            renderdocTracker->EndEvent();
        }

        renderdocTracker->BeginEvent(L"lightCalulation");
        renderLightCalulation(immediateContext, dsView, viewport, pshader, cshader,
            backBufferUAV, constantBuffer, cam, gbuffer, lightSource, device, cameraPosition,
            rtvBackBUffer);
        renderdocTracker->EndEvent();

        renderdocTracker->BeginEvent(L"unbindShadowMapping");
        unbindFunction(immediateContext, "shadowMapping");
        renderdocTracker->EndEvent();

        renderdocTracker->BeginEvent(L"ParticleSystem");
        renderParticleSystem(immediateContext, particleCshader, particleStruduredSrvUav,
            particleVshader, particlePshader, viewport, dsView,
            particleGshader, constantBuffer, cameraPosition, inputLayoutParticle,
            rtvBackBUffer);
        renderdocTracker->EndEvent();

        renderdocTracker->BeginEvent(L"cubeMapping");
        RenderCubeMapping(immediateContext, textureSrvRtvCubeMapping, cameraVector,
            textureDsvCubeMapping, cubeMappingViewport, inputLayoutCubeMapping,
            cubeMappingVshader, cubeMappingPshader, cubeMappingSampler, constantBuffer,
            mesh, constantBufferCube, cameraPosition, rtvBackBUffer, dsView,
            cubeMappingPshaderTwo, lightConstantCube, viewport, constantBuffer,
            cubeMappingVshaderTwo, writingMesh, device, cam, constantBufferCubeCamera);
        renderdocTracker->EndEvent();


        renderdocTracker->BeginEvent(L"imgui");
        // Rendering
        // (Your code clears your framebuffer, renders your other stuff etc.)
        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        // (Your code calls swapchain's Present() function)

        renderdocTracker->EndEvent();

        swapChain->Present(1, 0);

        renderdocTracker->BeginEvent(L"unbind rtv");
        //renderdocTracker->BeginEvent(L"unbindShadowMapping");
        unbindFunction(immediateContext, "relaseRTV");
        renderdocTracker->EndEvent();
        //renderdocTracker->EndEvent();
    }

    std::ofstream updateCurrentPos;
    if (!updateCurrentPos)
    {
        std::cerr << "Error: Could not open the file.\n";
    }

    updateCurrentPos.open("currentPos.txt");
    for (const auto& currentPos : translationObject)
    {
        updateCurrentPos << currentPos.x << " " << currentPos.y << " " << currentPos.z << std::endl;
    }

    std::ofstream updateLightPos;
    if (!updateLightPos)
    {
        std::cerr << "Error: Could not open the file.\n";
    }

    updateLightPos.open("lightPos.txt");
    for (const auto& lightPos : translationLightChaninger)
    {
        updateLightPos << lightPos.x << " " << lightPos.y << " " << lightPos.z << std::endl;
    }

    backBufferUAV->Release();
    delete rtvBackBUffer;
    //for(int x = 0; x < constantBufferMaterial.size(); x++)
    //    delete constantBufferMaterial[x];
    delete sendColorInformation;
    dsTexture->Release();
    swapChain->Release();
    immediateContext->Release();
    device->Release();

    delete constantBuffer;
    delete cam;
    delete lightSource;
    delete shadowSamplerState;
    delete particleTextureRtv;

    delete textureSrvRtvCubeMapping;
    delete textureDsvCubeMapping;
    delete constantbufferShadow;
    delete constantbufferSecondCamera;
    for (int x = 0; x < mesh.size(); x++)
    {
        delete mesh[x];
    }

    for (int x = 0; x < camLight.size(); x++)
    {
        delete camLight[x];
    }

    dsView->Release();
    delete inputLayout;
    delete samplerState;

    delete vshader;
    delete pshader;
    delete cshader;

    delete particleVshader;
    delete particlePshader;
    delete particleCshader;
    delete particleGshader;

    delete particleStruduredSrvUav;

//    delete LoadPicture;

    for (int x = 0; x < 5; x++)
    {
        delete gbuffer[x];
        delete gbuffer1[x];
    }
    delete camParticle;
    delete inputLayoutParticle;

    delete cameraPosition;
    delete creatingObj;
    delete structuredBufferOBJ;
    //delete constantOBJ;

    for (int x = 0; x < cameraVector.size(); x++)
    {
        delete cameraVector[x];
    }

    for (int x = 0; x < constantBufferCube.size(); x++)
    {
        delete constantBufferCube[x];
    }

    for(int x = 0; x < constantBufferCubeCamera.size(); x++)
    {
        delete constantBufferCubeCamera[x];
    }


    delete shadowConstantBuffer;
    delete inputLayoutCubeMapping;
    delete cubeMappingSampler;
    delete cubeMappingVshader;
    delete cubeMappingVshaderTwo;
    delete cubeMappingPshader;
    delete cubeMappingPshaderTwo;

    delete inputLayoutTessellation;
    delete tesseletationHshader;
    delete tesseletationDshader;
    if(rasterState != nullptr)
        rasterState->Release();

    delete constantBufferTREE;
    delete lightConstantCube;

    delete gettingTranslation;
    delete meshDiraction;

    delete materialLoading;
    delete secondCam;

    if(shadowPshader != nullptr)
        delete shadowPshader;
    if (shadowVshader != nullptr)
        delete shadowVshader;
    if(shadowInputLayout != nullptr)
        delete shadowInputLayout;

    if (LoadPicture->GetSRV() != nullptr)
        LoadPicture->GetSRV()->Release();
    if (LoadPicture->GetTexture() != nullptr)
        LoadPicture->GetTexture()->Release();

    for (ConstantBufferD3D11* relaseCenterPos : centerPosition)
    {
        if (relaseCenterPos->GetBuffer() != nullptr)
            relaseCenterPos->GetBuffer()->Release();
    }

    for (ConstantBufferD3D11* relaseConstantBufferTessellationMesh : constantBufferTessellationMesh)
    {
        if (relaseConstantBufferTessellationMesh->GetBuffer() != nullptr)
            relaseConstantBufferTessellationMesh->GetBuffer()->Release();
    }

    if (gBuffertestChanger->GetBuffer() != nullptr)
        gBuffertestChanger->GetBuffer()->Release();

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    std::cerr.rdbuf(back);
    ErrorFile.close();

    IDXGIDebug1* dxgi_debug{};
    // Requires windows "Graphics Tool" optional feature
    DXGIGetDebugInterface1(0, IID_PPV_ARGS(&dxgi_debug));
    OutputDebugStringW(L"Report Live DXGI Objects:\n");
    dxgi_debug->ReportLiveObjects(DXGI_DEBUG_ALL, DXGI_DEBUG_RLO_FLAGS(DXGI_DEBUG_RLO_DETAIL | DXGI_DEBUG_RLO_IGNORE_INTERNAL));
   
    
    return 0;
}