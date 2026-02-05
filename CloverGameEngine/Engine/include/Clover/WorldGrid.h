#pragma once
#include <vector>

#include "BaseShader.h"
#include "glad.h"
#include "ViewportElement.h"

class ViewportCamera;

class WorldGrid : public ViewportElement
{
	using Super = ViewportElement;
public:


	WorldGrid(int halfSize = 50, float spacing = 1.0f)
	{
		HalfSize = halfSize;
		Spacing = spacing;

	}


	std::weak_ptr<ViewportCamera> TestCam;

	std::unique_ptr<BaseShader> gridShader;
public:
	int Init() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	void Render() override;

	void ToggleGrid()
	{
		GridActive = !GridActive;
	}

private:
	void SetupGrid();

	GLuint VAO, VBO;
	std::vector<float> gridVertices;
	int HalfSize;
	float Spacing;
	bool GridActive = true;
};

