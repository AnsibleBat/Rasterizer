#pragma once
#ifndef HeaderGuardForPiplineHelper
#define HeaderGuardForPiplineHelper

#include <DirectXMath.h> 
#include <vector>
#include <fstream>

#include "MeshD3D11.h"
#include "ShaderD3D11.h"
#include "TextureSrvRtv.h"
#include "InputLayoutD3D11.h"


bool SetupPipeline(ID3D11Device* device, ShaderD3D11* vshader, ShaderD3D11* pshader,
	InputLayoutD3D11* InputLayout, ShaderD3D11* cshader);

#endif



