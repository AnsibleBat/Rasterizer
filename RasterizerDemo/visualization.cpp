#include "visualization.h"

void createOBJ(objObject* CreatingObj, ID3D11Device* device, std::vector<MeshD3D11*>& Mesh,
    TextureSrvRtv* sendColorInformation, std::vector<std::string>& StringObJ,
    /*std::vector<ConstantBufferD3D11*>& constantBufferMaterial,*/ UINT& INDEX,
    std::vector<std::string> textureForMesh)
{
    //sent it to deferend rendering also. for making frustum culling work 

    while(INDEX < StringObJ.size())
    {
        CreatingObj->CheckFiles(StringObJ[INDEX], device, Mesh[INDEX], sendColorInformation, 
            /*constantBufferMaterial,*/ StringObJ.size(), textureForMesh[INDEX], INDEX);

        INDEX++;
    }
}

void PosChanger(std::vector<DirectX::XMFLOAT3>& translationChaninger,
    UINT& counter, bool toNotMoveCameraAndMesh, bool ChangeRotationWithMouse,
    std::vector<DirectX::XMFLOAT3>& translationObject) {
    float speed = 0.1;
    if (ChangeRotationWithMouse)
    {
        if (toNotMoveCameraAndMesh)
        {

            if (GetKeyState('L') & 0x8000) {
                translationChaninger[counter].x = translationChaninger[counter].x + speed;
            }

            if (GetKeyState('J') & 0x8000) {
                translationChaninger[counter].x = translationChaninger[counter].x - speed;
            }

            if (GetKeyState('I') & 0x8000) {
                translationChaninger[counter].z = translationChaninger[counter].z + speed;
            }

            if (GetKeyState('K') & 0x8000) {
                translationChaninger[counter].z = translationChaninger[counter].z - speed;
            }

            if (GetKeyState('O') & 0x8000) {
                translationChaninger[counter].y = translationChaninger[counter].y + speed;
            }

            if (GetKeyState('U') & 0x8000) {
                translationChaninger[counter].y = translationChaninger[counter].y - speed;
            }
        }
    }

    static int direction = 1;

    // Flytta objektet
    translationObject[8].y += speed * direction;

    // Byt riktning om det går för långt åt något håll
    if (translationObject[8].y >= 20.0f) {
        direction = -1;
    }
    else if (translationObject[8].y <= 3.0f) {
        direction = 1;
    }

}

//you can find this function below while loop in main
void Objposition(std::vector<MeshD3D11*>& mesh, UINT& selectingMesh,
    std::vector<DirectX::XMFLOAT3>& translationObject, objObject* gettingTranslation,
    std::vector<DirectX::XMFLOAT3>& translationChaninger, bool toNotMoveCameraAndMesh,
    bool ChangeRotationWithMouse)
{
    if (selectingMesh == translationObject.size())
    {
        selectingMesh = 0;
    }
    else
    {
        PosChanger(translationChaninger, selectingMesh, toNotMoveCameraAndMesh,
            ChangeRotationWithMouse, translationObject);

        translationObject[selectingMesh].x = translationChaninger[selectingMesh].x;
        translationObject[selectingMesh].z = translationChaninger[selectingMesh].z;
        translationObject[selectingMesh].y = translationChaninger[selectingMesh].y;
    }

    //std::wstringstream print;
    //print << L"which Mesh " << selectingMesh << std::endl;
    //OutputDebugStringW(print.str().c_str());

    for (int x = 0; x < mesh.size(); x++)
    {
        for (int z = 0; z < mesh[x]->GetNrOfSubMeshes(); z++)
        {
            mesh[x]->GetSubMesh(z).Translation = translationObject[x];
            if(x < 9)
                mesh[x]->GetSubMesh(z).scale = { 1.0f, 1.0f, 1.0f };
            else
                mesh[x]->GetSubMesh(z).scale = { 0.25f, 0.25f, 0.25f};

        }
    }
}

//________Umguizmo___________________________________________________________________________________
void TransformStart(DirectX::XMMATRIX* cameraView, DirectX::XMMATRIX* cameraProjection, float* matrix,
    static ImGuizmo::OPERATION mCurrentGizmoOperation, static float snap[], bool useWindow, int gizmoCount,
    DirectX::XMMATRIX vertexMatrix)
{

    if (ImGui::IsKeyPressed(ImGuiKey_T))
        mCurrentGizmoOperation = ImGuizmo::TRANSLATE;

    if (ImGui::RadioButton("Translate", mCurrentGizmoOperation == ImGuizmo::TRANSLATE))
        mCurrentGizmoOperation = ImGuizmo::TRANSLATE;
    ImGui::SameLine();

    float matrixTranslation[3];
    ImGuizmo::DecomposeMatrixToComponents(matrix, matrixTranslation);
    ImGui::InputFloat3("Tr", matrixTranslation);
    ImGuizmo::RecomposeMatrixFromComponents(matrixTranslation, matrix);

    ImGui::SameLine();
    if (mCurrentGizmoOperation == ImGuizmo::TRANSLATE)
    {
        ImGui::InputFloat3("Snap", &snap[0]);
    }

    static ImGuiWindowFlags gizmoWindowFlags = 0;

    ImGui::PushStyleColor(ImGuiCol_WindowBg, (ImVec4)ImColor(0.35f, 0.3f, 0.3f));
    ImGuizmo::SetDrawlist();
    DirectX::XMMATRIX indentityMatrix = DirectX::XMMatrixIdentity();
    //här kan man tillägga en karta. Som meddelar var meshen befinner sig
    ImGuizmo::DrawGrid(reinterpret_cast<const float*>(cameraView), reinterpret_cast<const float*>(cameraProjection), reinterpret_cast<const float*>(&indentityMatrix), 100.f);
    //här kan man ta upp the mesh
    ImGuizmo::DrawCubes(reinterpret_cast<const float*>(cameraView), reinterpret_cast<const float*>(cameraProjection), &vertexMatrix.r[0].m128_f32[0], gizmoCount);

}
void TransformEnd(bool useWindow)
{
    ImGui::PopStyleColor(1);
}

void EditTransform(DirectX::XMMATRIX* cameraView, DirectX::XMMATRIX* cameraProjection, float* matrix,
    static ImGuizmo::OPERATION mCurrentGizmoOperation, static ImGuizmo::MODE mCurrentGizmoMode, 
    static bool useSnap, static float snap[], const UINT WIDTH, const UINT HEIGHT)
{

    ImGuizmo::SetRect(ImGui::GetWindowPos().x, ImGui::GetWindowPos().y, WIDTH, HEIGHT);

    ImGuizmo::Manipulate(reinterpret_cast<const float*>(cameraView), reinterpret_cast<const float*>(cameraProjection),
        mCurrentGizmoOperation, mCurrentGizmoMode, matrix, NULL, useSnap ? &snap[0] : NULL);
}

//you can find this function below while loop in main
void Arrows(static ImGuizmo::OPERATION mCurrentGizmoOperation, static ImGuizmo::MODE mCurrentGizmoMode,
static bool useSnap, static float snap[], bool useWindow, float camDistance, int gizmoCount, CameraD3D11* Cam,
int lastUsing, objObject* creatingObj, std::vector<std::string>& StringObJ, UINT& selectingMesh, const UINT WIDTH,
const UINT HEIGHT)
{
    DirectX::XMMATRIX viewMatrix = Cam->GetViewMatrix();
    DirectX ::XMMATRIX projectionMatrix = Cam->GetProjectionMatrix();

    std::vector<objl::Mesh> meshDIraction{};
    objl::Loader loadingobj{};
    std::vector<objl::Vertex> vertex;
    float* vertexLastUsing = nullptr;
    float* vertexmatIdUsing = nullptr;
    ImGui::Begin("Arrows");                          //This one should be changed to meshes vertex intead

    creatingObj->GetloaderObj(selectingMesh, loadingobj);
    creatingObj->GetVertexElementOBJ(meshDIraction, selectingMesh, loadingobj);
    for (const auto& VertexMesh : meshDIraction)
    {
        std::vector<DirectX::XMFLOAT3> pos;
        //For making sure only pos go thru
        for (const auto& VertexPos : VertexMesh.Vertices)
        {
            pos.push_back({ VertexPos.Position.X, VertexPos.Position.Y,
            VertexPos.Position.Z });
        }

        DirectX::XMMATRIX vertexMatrix = { DirectX::XMLoadFloat3(&pos[0]), 
            DirectX::XMLoadFloat3(&pos[1]), DirectX::XMLoadFloat3(&pos[2]),
            DirectX::XMLoadFloat3(&pos[3])};


        vertexLastUsing = reinterpret_cast<float*>(&vertexMatrix);
        TransformStart(&viewMatrix, &projectionMatrix, vertexLastUsing,
            mCurrentGizmoOperation, snap, useWindow, gizmoCount,
            vertexMatrix);
       

        for (int matId = 0; matId < gizmoCount; matId++)
        {
            ImGuizmo::PushID(matId);

            vertexmatIdUsing = reinterpret_cast<float*>(&vertexMatrix);
            EditTransform(&viewMatrix, &projectionMatrix, vertexmatIdUsing, mCurrentGizmoOperation,
                mCurrentGizmoMode, useSnap, snap, HEIGHT, WIDTH);
            if (ImGuizmo::IsUsing())
            {
                lastUsing = matId;
            }
            ImGuizmo::PopID();
        }

        TransformEnd(useWindow);
    }
    
    ImGui::End();
}
//_________________________________________________________________________________________________________

bool visualization(objObject* CreatingObj,ID3D11Device* device, std::vector<MeshD3D11*>& Mesh,
    TextureSrvRtv* sendColorInformation, std::vector<std::string>& StringObJ,
    /*std::vector<ConstantBufferD3D11*>& constantBufferMaterial,*/ UINT& index,
    std::vector<std::string> textureForMesh)
{

    createOBJ(CreatingObj, device, Mesh, sendColorInformation,
        StringObJ, /*constantBufferMaterial,*/ index, textureForMesh);

    ////creating the other word 
    ////shadow mapping and cubemapping
    //Objposition(Mesh);

    return true;
}


