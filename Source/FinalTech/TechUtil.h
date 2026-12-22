// Small helpers: engine cube mesh and painting a mesh with a color.
#pragma once
#include "CoreMinimal.h"

class UStaticMesh;
class UStaticMeshComponent;

namespace TechUtil
{
	UStaticMesh* CubeMesh();
	UStaticMesh* CylinderMesh();
	/** Engine BasicShapeMaterial has a "Color" parameter, we make a dynamic copy and set it. */
	void Paint(UStaticMeshComponent* Comp, const FLinearColor& Color, UObject* Outer);
}
