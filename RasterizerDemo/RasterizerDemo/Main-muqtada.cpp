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

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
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

    ID3D11Device* device;
    ID3D11DeviceContext* immediateContext;
    IDXGISwapChain* swapChain;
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
    CameraD3D11* Cam = new CameraD3D11;
    ID3D11DepthStencilView* dsView;

    std::vector<std::string> StringObJ = {"plane.obj",
    "YellowBall.obj", "YellowBall.obj","cylinder.obj", "cylinderLeg.obj",
        "cylinderLeg.obj", "cylinderLeg.obj","cylinderLeg.obj",
        "cube.obj" };

    std::vector<MeshD3D11*> mesh;
    for (int x = 0; x < StringObJ.size(); x++)
    {
        mesh.push_back(new MeshD3D11);
    }

    std::vector<MeshD3D11*> meshSecond;
    std::vector<ConstantBufferD3D11*> constantBufferTessellationMesh;
    for (int x = 0; x < StringObJ.size() - 1; x++)
    {
        constantBufferTessellationMesh.push_back(new ConstantBufferD3D11);
    } 
    
	InputLayoutD3D11* inputLayout = new InputLayoutD3D11;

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
	InputLayoutD3D11* shadowInputLayout = new InputLayoutD3D11;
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

	D3D11_VIEWPORT cubeMappingViewport{};
	SamplerD3D11* cubeMappingSampler = new SamplerD3D11;
	InputLayoutD3D11* inputLayoutCubeMapping = new InputLayoutD3D11;
	ShaderD3D11* cubeMappingVshader = new ShaderD3D11;
    ShaderD3D11* cupeMappingVshaderTwo = new ShaderD3D11;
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
    for (int x = 0; x < StringObJ.size() - 1; x++)
    {
        centerPosition.push_back(new ConstantBufferD3D11);
    }
    std::vector<std::vector<std::vector<DirectX::XMMATRIX>>> WMOBJ;

    objObject* gettingTranslation = new objObject;

    ID3D11RenderTargetView* nullumgil = nullptr;

    objObject* materialLoading = new objObject;
    std::vector<ConstantBufferD3D11*> constantBufferMaterial;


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
    ImGui_ImplWin32_Init(window);
    ImGui_ImplDX11_Init(device, immediateContext);

	if (!SetupPipeline(device, vshader, pshader, inputLayout, cshader,
        sendColorInformation))
	{
		std::cerr << "Failed to setup pipeline!" << std::endl;
		return -1;
	}

    if (!visualization(creatingObj, device, mesh,
        sendColorInformation, StringObJ, constantBufferMaterial))
    {
        std::cerr << "Failed to setup Texture!" << std::endl;
        return -1;
    }

	if (!CameraSetting(device, Cam, cameraVector))
	{
		std::cerr << "Failed to create camera setting!" << std::endl;
		return -1;
	}

    if (!ConstantBuffer(device, constantBuffer,
        Cam,camParticle, cameraPosition,cameraVector,
        constantBufferCube))
    {
        std::cerr << "Failed to constant Buffer!" << std::endl;
        return -1;
    }

	if (!TheTextureVariabels(device, samplerState, LoadPicture,
		lightSource, shaderResourseView, immediateContext))
	{
		std::cerr << "Failed to setup Texture!" << std::endl;
		return -1;
	}

    for (int x = 0; x < gbuffer.size(); x++)
    {
        GbufferFunction(device, gbuffer[x]);
    }

	if (!ShadowMapping(device, lightSource, shadowViewport, WIDTH, HEIGHT,
		shadowSamplerState))
	{
		std::cerr << "Failed to setup ShadowMapping" << std::endl;
	}

	if (!particleSystem(device, particleStruduredSrvUav, 
		particleVshader, particlePshader, particleCshader,
		particleGshader, particleTextureRtv,inputLayoutParticle,
		immediateContext))
	{
		std::cerr << "Failed to setup particleSystem!" << std::endl;
		return -1;
	}

	if (!CubeMapping(device, textureSrvRtvCubeMapping, textureDsvCubeMapping,
		cubeMappingViewport, inputLayoutCubeMapping,cubeMappingVshader,
        cupeMappingVshaderTwo,cubeMappingPshader, cubeMappingSampler,
        cubeMappingPshaderTwo, lightConstantCube, immediateContext))
	{
		std::cerr << "Failed to setup cupeMapping!" << std::endl;
		return -1;
	}

	if (!Tessellation(device, tesseletationHshader, tesseletationDshader,
        inputLayoutTessellation, rasterState))
	{
		std::cerr << "Failed to setup tessellation!" << std::endl;
		return -1;
	}

	MSG msg = { };
    bool useFrustum = true;


    //that open the files and can't write to it 
    std::ifstream myfile("currentPos.txt", std::ios_base::in);

    std::ifstream lightFile("lightPos.txt", std::ios_base::in);

    float posx, posy, posz;
    float lightx, lighty, lightz;

    std::vector<DirectX::XMFLOAT3> translationChaninger;
    std::vector<DirectX::XMFLOAT3> translationObject;
    std::vector<DirectX::XMFLOAT3> translationLightChaninger;
    std::vector<DirectX::XMFLOAT3> translationLight;

    UINT selectingMesh = 0;
    UINT selectingLight = 0;
    UINT mouse = 0;
    DirectX::XMFLOAT2 moveRotation = {0.0f, 0.0f};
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

    bool show_demo_window = true;
    bool translationKeybord = false;
    bool translationKeybordForLight = false;
    bool translationXYZ = false;
    bool tessellation = false;
    bool addMesh = false;

    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    objObject* meshDiraction = new objObject;
    float vec3a[3] = {0.0f, 0.0f, 0.0f};
    translationChaninger.resize(StringObJ.size());
    for(int q = 0; q <  StringObJ.size(); q++)
    {
        if(myfile >> posx >> posy >> posz)
        {
            translationObject.push_back({ posx, posy, posz });
        }
        translationChaninger[q] = translationObject[q];
    }

    int amountLight = 4;
    translationLightChaninger.resize(amountLight);
    for (int x = 0; x < amountLight; x++)
    {
        if (lightFile >> lightx >> lighty >> lightz)
        {
            translationLight.push_back({ lightx, lighty, lightz});
        }
        translationLightChaninger[x] = translationLight[x];
    }

    myfile.close();
    lightFile.close();
	while (!(GetKeyState(VK_ESCAPE) & 0x8000) && msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);

			DispatchMessage(&msg);
		}

        ID3DUserDefinedAnnotation* renderdocTracker;
        immediateContext->QueryInterface(__uuidof(ID3DUserDefinedAnnotation), (void**)&renderdocTracker);

        // (Your code process and dispatch Win32 messages)
        // Start the Dear ImGui frame
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        {
            ImGui::Begin("mouse speed   ");                          

            ImGui::SliderFloat("Change mouse speed", &moveRotationX, 0.1f, 4.0f);

            ImGui::Checkbox("Translation with keybord", &translationKeybord);
            ImGui::Checkbox("Translation with x,y,z light", &translationKeybordForLight);
            ImGui::Checkbox("Translation with x,y,z", &translationXYZ);
            ImGui::Checkbox("tessellellation", &tessellation);
            ImGui::Checkbox("adding mesh", &addMesh);

            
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
            if(translationKeybord)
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
            if(translationXYZ)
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
            if (addMesh)
            {
                ImGui::Begin("adding a mesh", &addMesh);                          // Create a window called "Hello, world!" and append into it.
                if (ImGui::Button("add cube"))
                {
                    StringObJ.push_back("cube.obj");
                    std::ofstream myfile("currentPos.txt", std::ios_base::in);
                    if (myfile.is_open())
                    {
                        myfile << "0 0 0" << std::endl;
                        translationObject.push_back({0,0,0});
                        createOBJ(creatingObj, device, mesh,
                            sendColorInformation, StringObJ,
                            constantBufferMaterial);
                        myfile.close();
                    }
                    else
                    {
                        return -1;
                    }
                }

                if (ImGui::Button("add triangel"))
                {

                }

                if (ImGui::Button("add sphere"))
                {

                }

                ImGui::End();
            }
        }

        //imguizmo.cpp
        //Arrows(mCurrentGizmoOperation, mCurrentGizmoMode, useSnap, snap, useWindow,
        //    camDistance, gizmoCount, Cam, lastUsing, creatingObj, StringObJ, selectingMesh,
        //    HEIGHT, WIDTH);

        renderdocTracker->BeginEvent(L"updateConstant+strctured");
        static float movement = 0.0f;
        auto start = std::chrono::steady_clock::now();
        updateCreateConstantBuffer(immediateContext, constantBuffer, Cam, movement, mouse,
            moveRotationX, speed);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<float, std::milli> interval(end - start);

        movement = interval.count();

		updateConstantBufferParticle(immediateContext, camParticle, cameraPosition, movement, mouse,
            moveRotationX, speed);

        UpdateMateral(immediateContext, constantBufferMaterial, creatingObj);
        
        Objposition(mesh, selectingMesh, translationObject, gettingTranslation, translationChaninger);

		updateCube(cameraVector, constantBufferCube, immediateContext);
        ConstantBUfferTesselation(device, centerPosition, immediateContext,
            StringObJ, translationObject, constantBufferTessellationMesh);
        //ConstantBufferOBJ(device, constantOBJ, immediateContext);

        StructuredbufferLight(device, immediateContext, lightSource, selectingLight, translationLightChaninger);
        renderdocTracker->EndEvent();

        std::vector<std::vector<objl::Mesh>> writingMesh{};
        if (!frustumCulling(device, immediateContext, mesh, creatingObj,
            Cam, writingMesh, tree))
        {
            std::cerr << "Failed to setup frustumCulling!" << std::endl;
            return -1;
        }

        if (meshSecond.empty())
        {
            meshSecond = mesh;
        }

        renderdocTracker->BeginEvent(L"shadowMapping");
		renderShadowMaping(immediateContext, inputLayout, cshader, vshader,
			shadowViewport, lightSource, mesh, shadowSamplerState, writingMesh,
            constantBuffer, device, Cam);
        renderdocTracker->EndEvent();

        renderdocTracker->BeginEvent(L"deferendrendering");
		deferendRenderingRender(immediateContext, rtvBackBUffer, dsView, viewport, vshader,
            pshader, inputLayout, samplerState, backBufferUAV, constantBuffer,
            Cam, mesh,gbuffer, LoadPicture, writingMesh, device, materialLoading,
            creatingObj);
        renderdocTracker->EndEvent();

        if (tessellation)
        {
            renderdocTracker->BeginEvent(L"tesselation");
            RenderTesselation(immediateContext, inputLayoutTessellation, tesseletationHshader,
                tesseletationDshader, pshader,
                cameraPosition, rtvBackBUffer, dsView, meshSecond, rasterState,
                constantBuffer, centerPosition, writingMesh, Cam, device,
                gbuffer, constantBufferTessellationMesh);

            renderdocTracker->EndEvent();
        }

        renderdocTracker->BeginEvent(L"lightCalulation");
        renderLightCalulation(immediateContext, dsView, viewport, pshader, cshader,
            backBufferUAV, constantBuffer, Cam,gbuffer, lightSource, device,cameraPosition,
            rtvBackBUffer, gbuffer1);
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
            cupeMappingVshaderTwo, writingMesh, device, Cam);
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
        renderdocTracker->EndEvent();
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

	dsTexture->Release();	
	swapChain->Release();
	immediateContext->Release();
	device->Release();

	delete constantBuffer;
	delete Cam;

    for (int x = 0; x < mesh.size(); x++)
    {
        delete mesh[x];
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

	delete LoadPicture;

    for (int x = 0; x < 5; x++)
    {
        delete gbuffer[x];
    }
	delete camParticle;
	delete inputLayoutParticle;

	delete shadowInputLayout;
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
    
	delete inputLayoutCubeMapping;
	delete cubeMappingSampler;
	delete cubeMappingVshader;
    delete cupeMappingVshaderTwo;
	delete cubeMappingPshader;
    delete cubeMappingPshaderTwo;

	delete inputLayoutTessellation;
	delete tesseletationHshader;
	delete tesseletationDshader;
    rasterState->Release();

	delete constantBufferTREE;
	delete lightConstantCube;

    delete gettingTranslation;
    delete meshDiraction;

    delete materialLoading;
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

	std::cerr.rdbuf(back);
	ErrorFile.close();
	return 0;
}