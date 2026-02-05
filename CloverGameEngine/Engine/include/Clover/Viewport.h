#pragma once
#include <vector>
#include <glm/vec4.hpp>

#include "EngineUnitBase.h"
#include "glad.h"
#include "GLFW/glfw3.h"


class NormalPassRenderer;
class SSAOPassRenderer;
class WorldGrid;
class ViewportElement;
class ViewportCamera;

struct ViewportContext {

	//default values must be set to init glfw
	float ViewportHeight = 800;
	float ViewportWidth = 1400;
	// Maybe pointers to framebuffer, camera, etc.

	float AspectRatio() const { return ViewportWidth / ViewportHeight; }
};





class Viewport : public EngineUnitBase
{

	using Super = EngineUnitBase;
	GLFWwindow* ViewportWindow = nullptr;

	bool wireframeToggledOn = false;


	ViewportContext Context;

public:

	glm::vec4 DefaultViewportBackgroundColor = glm::vec4(0.01f, 0.01f, 0.01f, 1.0f);

	glm::vec4 DarkViewportBackgroundColor = glm::vec4(0.01f, 0.01f, 0.01f, 1.0f);

	glm::vec4 LightViewportBackgroundColor = glm::vec4(0.8f, 0.95f, 1.0f, 1.0f);

	std::shared_ptr<ViewportCamera> ViewportCam;

	std::vector<std::shared_ptr<ViewportElement>> ListOfViewportElements;

	std::shared_ptr<WorldGrid> ViewportWorldGrid;

	GLuint fbo, colorTex, depthRb;

	GLuint msaaFBO = 0;
	GLuint msaaColorRb = 0;
	GLuint msaaDepthRb = 0;
	const int MSAA_SAMPLES = 4;


	int Init() override;
	void Tick(float DeltaTime) override;

	int Render();
	int LateRender();
	int SwapBuffers();

	int DeInit() override;


	int InitAllViewportElements();
	int TickAllViewportElements(float DeltaTime);
	int RenderViewportElements();
	int DeInitAllViewportElements();

	inline GLFWwindow* GetViewportWindow() const {
		return ViewportWindow;
	}


	inline void ToggleWireframeMode()
	{
		wireframeToggledOn = !wireframeToggledOn;
		glPolygonMode(GL_FRONT_AND_BACK, wireframeToggledOn ? GL_LINE : GL_FILL);
	}

	void CreateOrResizeFBO();

	//func that not restricts write access
	ViewportContext& GetContext() { return Context; }
	//supporting readability by const objects
	const ViewportContext& GetContext() const { return Context; }

	std::weak_ptr<NormalPassRenderer> NormalRenderer;
	std::weak_ptr<SSAOPassRenderer> SSAORenderer;
};

