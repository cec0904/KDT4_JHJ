// pch.h: 미리 컴파일된 헤더 파일입니다.
// 아래 나열된 파일은 한 번만 컴파일되었으며, 향후 빌드에 대한 빌드 성능을 향상합니다.
// 코드 컴파일 및 여러 코드 검색 기능을 포함하여 IntelliSense 성능에도 영향을 미칩니다.
// 그러나 여기에 나열된 파일은 빌드 간 업데이트되는 경우 모두 다시 컴파일됩니다.
// 여기에 자주 업데이트할 파일을 추가하지 마세요. 그러면 성능이 저하됩니다.

#ifndef PCH_H
#define PCH_H

// 여기에 미리 컴파일하려는 헤더 추가
// 

#include "framework.h"


// For Windows
#include <windows.h>

// For STL
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <utility>
#include <unordered_set>
#include <algorithm>


// For Engine Base
#include <Engine/Engine_Defines.h>
#include <Engine/CMemoryDebuger.h>
#include <Engine/Engine_Math.h>

#include <Engine/CGameEngineRandom.h>

#include <Engine/CGameEngineCooldownTimer.h>
// For Imgui
#include <EngineSDK/ImGui/imgui.h>
#include <Engine/CImGui.h>

// For Component
#include <Engine/CSceneComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CRotationComponent.h>
#include <Engine/CColliderAABB2D.h>
#include <Engine/CColliderSphere2D.h>
#include <Engine/CColliderOBB2D.h>
#include <Engine/CColliderLine2D.h>
#include <Engine/CColliderPixel.h>
#include <Engine/CCameraComponent.h>
#include <Engine/CSpriteComponent.h>
#include <Engine/CAudioComponent.h>

#include <Engine/CStateManager.h>

// For Animation
#include <Engine/CAnimation2D.h>

#include <Engine/CAssetManager.h>
#include <Engine/CSoundManager.h>

// For Asset
#include <Engine/CSceneAssetManager.h>
#include <Engine/CMaterial.h>

// For Spawn
#include <Engine/CObjectSpawnPoint.h>
#include <Client/CContentObjectSpawnPoint.h>

// For Base
#include <Client/Client_Defines.h>

#include <Client/CCupHeadGameDataBase.h>

// For Object
#include <Client/CCameraObject.h>

#endif //PCH_H
