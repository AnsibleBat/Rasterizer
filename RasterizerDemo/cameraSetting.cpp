#include "cameraSetting.h"
void Movement(CameraD3D11* Cam, float& speed, float moveRotationX,
    float movement, bool toNotMoveCameraAndMesh,
    bool ChangeRotationWithMouse) {
    
    if(ChangeRotationWithMouse)
    {
        if (toNotMoveCameraAndMesh)
        {
            speed = movement;

            static POINT prev = { 0, 0 };
            POINT current;
            // Hämta musens position

            if (GetKeyState(VK_MBUTTON) & 0x8000) {

                if (GetCursorPos(&current)) {
                    // Beräkna musens rörelse (delta)
                    int directionX = current.x - prev.x;
                    int directionY = current.y - prev.y;

                    Cam->RotateRight((directionY / moveRotationX) * speed);
                    Cam->RotateUp((directionX / moveRotationX) * speed);
                }
                // Uppdatera föregående musposition
                prev = current;
            }
        }
    }
    else
    {
        if (GetKeyState('U') & 0x8000) {
            Cam->RotateForward(-speed);
        }
        if (GetKeyState('O') & 0x8000) {
            Cam->RotateForward(speed);
        }
        if (GetKeyState('I') & 0x8000) {
            Cam->RotateRight(-speed);
        }
        if (GetKeyState('K') & 0x8000) {
            Cam->RotateRight(speed);
        }
        if (GetKeyState('J') & 0x8000) {
            Cam->RotateUp(-speed);
        }
        if (GetKeyState('L') & 0x8000) {
            Cam->RotateUp(speed);
        }
    }

    // Kamera rörelser via tangentbord
    if (GetKeyState('W') & 0x8000) {
        Cam->MoveForward(speed);
    }
    if (GetKeyState('S') & 0x8000) {
        Cam->MoveForward(-speed);
    }
    if (GetKeyState('A') & 0x8000) {
        Cam->MoveRight(-speed);
    }
    if (GetKeyState('D') & 0x8000) {
        Cam->MoveRight(speed);
    }
    if (GetKeyState('Z') & 0x8000) {
        Cam->MoveUp(speed);
    }
    if (GetKeyState('X') & 0x8000) {
        Cam->MoveUp(-speed);
    }  
}

void MovementLight(CameraD3D11* Cam, float& lightRotation, int index) {

    if(index == 0)
    {
        Cam->SetForward(DirectX::XMFLOAT3(0.0f, -0.6f, -0.8f));
        Cam->SetUp(DirectX::XMFLOAT3(0.0f, 0.8f, -0.6f));
    }
    else if (index == 1)
    {
        Cam->SetForward(DirectX::XMFLOAT3(0.0f, -0.6f, -0.8f));
        Cam->SetUp(DirectX::XMFLOAT3(0.0f, 0.8f, -0.6f));
    }
    else if (index == 2)
    {
        Cam->SetForward(DirectX::XMFLOAT3(0.0f, -0.5f, -0.866f));
        Cam->SetUp(DirectX::XMFLOAT3(0.0f, 0.866f, -0.5f));
    }
    else if (index == 3)
    {
        Cam->SetForward(DirectX::XMFLOAT3(0.0f, -0.6f, -0.8f));
        Cam->SetUp(DirectX::XMFLOAT3(0.0f, 0.8f, -0.6f));
    }

}


bool CameraInformation(ID3D11Device* device, CameraD3D11* Cam) {
	ProjectionInfo Proj;
	Proj.fovAngleY = (0.4 * 3.14f);
	Proj.aspectRatio = 1024.0f / 576.0f;
	Proj.nearZ = 0.1f;
	Proj.farZ = 100.0f;
	//DirectX::XMFLOAT3 position(0.0f, 0.0f, 0.0f);
    DirectX::XMFLOAT3 position(5.0f, 5.0f, -40.0f);
	HRESULT hr = Cam->Initialize(device, Proj, position);
	return !FAILED(hr);
}

void CameraInformationSecond(ID3D11Device* device, CameraD3D11* secondCam,
    DirectX::XMFLOAT3 &secondCamPosition, float& speed, bool firstPersonCamera) {
    ProjectionInfo Proj;
    Proj.fovAngleY = (0.4 * 3.14f);
    Proj.aspectRatio = 1024.0f / 576.0f;
    Proj.nearZ = 0.1f;
    Proj.farZ = 100.0f;
    //DirectX::XMFLOAT3 position(0.0f, 0.0f, 0.0f);
    DirectX::XMFLOAT3 position(secondCamPosition.x, secondCamPosition.y, secondCamPosition.z);
    secondCam->Initialize(device, Proj, position);
    if (!firstPersonCamera)
        Movement(secondCam, speed);
}

bool CameraInformationForCube(ID3D11Device* device, std::vector<CameraD3D11*>& CamVector,
    std::vector<DirectX::XMFLOAT3> translationObject)
{
	ProjectionInfo Proj;
	Proj.fovAngleY = DirectX::XM_PIDIV2; // 90 degree
	Proj.aspectRatio = 1.0f; 
	Proj.nearZ = 0.1f;
	Proj.farZ = 100.0f;


    float upRotations[6] = {
        DirectX::XM_PIDIV2,
        -DirectX::XM_PIDIV2,
        0.0f,
        0.0f,                 
        0.0f,                  
        DirectX::XM_PI
    };

    float rightRotations[6] = {
        0.0f,
        0.0f,
        -DirectX::XM_PIDIV2,
        DirectX::XM_PIDIV2,
        0.0f,
        0.0f
    };

    for (int i = 0; i < 6; ++i)
	{
		HRESULT hr = CamVector[i]->Initialize(device, Proj, translationObject[2]); // Creates an internal buffer with necessary information about the camera
		CamVector[i]->RotateUp(upRotations[i]);
		CamVector[i]->RotateRight(rightRotations[i]);
		if (FAILED(hr))
		{
			std::cerr << "cameraInformation cupe mapping do not upload" << std::endl;
			return false;
		}
	}

	return true;
}

bool CameraLight(ID3D11Device* device, std::vector<CameraD3D11*>& camLight,
    std::vector<DirectX::XMFLOAT3> translationLightChaninger)
{
    ProjectionInfo Proj;
    CameraPos CamPos;
    for(int x = 0; x < translationLightChaninger.size(); x++)
    {
        DirectX::XMFLOAT3 position(translationLightChaninger[x]);
        
        if (x < 3)
        {
            Proj.fovAngleY = (0.4 * 3.14f);
            Proj.aspectRatio = 1.0f;
            Proj.nearZ = 0.1f;
            Proj.farZ = 100.0f;
        }
        else
        {
            Proj.fovAngleY = 0.0f;
            Proj.aspectRatio = 1.0f;
            Proj.nearZ = 0.1f;
            Proj.farZ = 100.0f;
        }

        HRESULT hr = camLight[x]->Initialize(device, Proj, position);
    }

    return true;
}

bool CameraSetting(ID3D11Device* device, CameraD3D11* cam, 
	std::vector<CameraD3D11*>& camVector,
    std::vector<DirectX::XMFLOAT3> translationObject,
    std::vector<CameraD3D11*>& camLight,
    std::vector<DirectX::XMFLOAT3> translationLightChaninger,
    CameraD3D11* secondCam)
{

	if (!CameraInformationForCube(device, camVector, translationObject))
	{
		std::cerr << "Error creating CameraSetting for cupe";
        return false;
	}

	if(!CameraInformation(device, cam))
	{
		std::cerr << "Error creating CameraSetting";
        return false;
	}

    if(!CameraLight(device, camLight, translationLightChaninger))
        return false;

	return true;
}

