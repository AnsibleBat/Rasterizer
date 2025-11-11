#include "frustumCulling.h"
void buildFrustumCulling(std::vector<MeshD3D11*>& mesh, objObject* CreatingObj, CameraD3D11* cam,
    std::vector<std::vector<objl::Mesh>>& overPassingMesh, QuadTree<DirectX::BoundingBox>* tree,
    ID3D11DeviceContext* context, int& countMeshes)
{
    DirectX::BoundingBox boundingBox;
    //std::vector<objl::Mesh> FrustumVertex;
    objl::Loader loadingobj{};
    DirectX::BoundingFrustum frustum;
    CameraPos cameraPosition;
    std::vector<objl::Mesh> passingSubmeshes;


    // Get camera position from the Camera class directly
    cam->CameraPosition(cameraPosition);
    DirectX::XMVECTOR camPos = { cameraPosition.CamPos.x, cameraPosition.CamPos.y, cameraPosition.CamPos.z };

    // Create frustum from projection matrix
    DirectX::BoundingFrustum::CreateFromMatrix(frustum, cam->GetProjectionMatrix());

    // Invert the view matrix to get world space position and rotation
    //DirectX::XMMATRIX inverseView = DirectX::XMMatrixInverse(nullptr, View);
    
    DirectX::XMMATRIX View = DirectX::XMMatrixInverse(nullptr, cam->GetViewMatrix());
    DirectX::XMVECTOR scale, rotation, translation;
    DirectX::XMMatrixDecompose(&scale, &rotation, &translation, View);

    // Transform the frustum to world space
    //rotation = DirectX::XMQuaternionInverse(rotation);
    frustum.Transform(frustum, 1.0f, rotation, camPos);
    int count = 0;
    // Iterate through meshes to check if they are within the frustum
    for (int x = 0; x < mesh.size(); x++)
    {
        std::vector<objl::Mesh> passingSubmeshes;

        CreatingObj->GetloaderObj(x, loadingobj);

        //if (x >= 9)
        //{
        //    overPassingMesh.push_back(passingSubmeshes);
        //    continue;
        //}


        //include the transform the the moving ball. to make it work
        //we need to make it dynamic. beauase the extend need to follow the ball correct pos
        std::vector<objl::Mesh> FrustumVertex;
        CreatingObj->GetVertexElementOBJ(FrustumVertex, 0, loadingobj);

        // Check if each submesh's bounding box intersects the frustum
        for (const auto& VertexMesh : FrustumVertex)
        {
            std::vector<DirectX::XMFLOAT3> pos;

            // Collect the positions of the mesh's vertices
            for (const auto& VertexPos : VertexMesh.Vertices)
            {
                pos.push_back({ VertexPos.Position.X, VertexPos.Position.Y, VertexPos.Position.Z });
            }
            
            DirectX::BoundingBox::CreateFromPoints(boundingBox, pos.size(), pos.data(), sizeof(DirectX::XMFLOAT3));
            
            for (int q = 0; q < mesh[x]->GetNrOfSubMeshes(); q++)
            {
                DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(mesh[x]->GetSubMesh(q).Translation.x,
                    mesh[x]->GetSubMesh(q).Translation.y, mesh[x]->GetSubMesh(q).Translation.z);
                DirectX::XMMATRIX World_matrix = translation;
                boundingBox.Transform(boundingBox, World_matrix);
            }
            //frustum.Transform(boundingBox, )


            if (frustum.Intersects(boundingBox))
            {
                passingSubmeshes.push_back(VertexMesh);
                //count++; 
            }
            else
            {
                if (x >= 9 && x <= 13)
                    passingSubmeshes.push_back(VertexMesh);
            }
        }
        // Add the passing submeshes to the list of meshes that pass the frustum culling
        overPassingMesh.push_back(passingSubmeshes);
    }

    std::wstringstream print;
    print << L"amount of meshes " << count << std::endl;
    countMeshes = count;
    OutputDebugStringW(print.str().c_str());
    QuadTree<std::vector<objl::Mesh>> qt;

    ////quadtree
    //for (int x = 0; x < overPassingMesh.size(); x++)
    //{
    //    qt.AddElement(&overPassingMesh[x], boundingBox);
    //    qt.PrintTree();
    //}

    //for (int x = 0; x < overPassingMesh.size(); x++)
    //{
    //    std::string boring = qt.ToGraphviz(&overPassingMesh[x], boundingBox, x);
    //    print << L"amount of meshes " << boring.c_str() << std::endl;
    //    OutputDebugStringW(print.str().c_str());
    //}
    //qt.CheckTree(frustum);

    Box box;
}

bool frustumCulling(ID3D11Device* device, ID3D11DeviceContext* context,
    std::vector<MeshD3D11*>& mesh, objObject* CreatingObj,
    CameraD3D11* Cam, std::vector<std::vector<objl::Mesh>>& overPassingMesh,
    QuadTree<DirectX::BoundingBox>* tree, int& countMeshes)
{
    buildFrustumCulling(mesh, CreatingObj, Cam,
        overPassingMesh, tree, context, countMeshes);

	return true;
}





