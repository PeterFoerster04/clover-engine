#include "Viewport.h"
#include <iostream>

#include "CallbackFunctions.h"
#include "ViewportCamera.h"
#include "ViewportElement.h"
#include "WorldGrid.h"
#include "NormalPassRenderer.h"
#include "SSAOPassRenderer.h"

int Viewport::Init()
{
    Super::Init();


  
  
    if (!glfwInit()) {
        ENGINE_LOG("Failed to initialize GLFW", LogCategory::Viewport, LogType::Error);
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);
  
    ViewportWindow = glfwCreateWindow(static_cast<int>(Context.ViewportWidth), static_cast<int>(Context.ViewportHeight), "OpenGL Window", nullptr, nullptr);
    if (!ViewportWindow) {
       
        ENGINE_LOG("Failed to create GLFW window", LogCategory::Viewport, LogType::Error);
        glfwTerminate();
        return -1;
    }
    

    ViewportCam = std::make_shared<ViewportCamera>(Context,glm::vec3(0.0f,0.3f,3.3f));

    ViewportCam->SetClippingPlaneDistances(0.1f, 300.0f);

    glfwSetWindowUserPointer(ViewportWindow, ViewportCam.get());

    glfwMaximizeWindow(ViewportWindow);

    glfwMakeContextCurrent(ViewportWindow);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        ENGINE_LOG("Failed to initialize GLAD", LogCategory::Viewport, LogType::Error);
       
        return -1;
    }




    glfwSetFramebufferSizeCallback(ViewportWindow, Callbacks::framebuffer_size_callback);
    glfwSetCursorPosCallback(ViewportWindow, Callbacks::mouse_callback);
    glfwSetScrollCallback(ViewportWindow, Callbacks::scroll_callback);


    glfwSwapInterval(0);  // Toggle V-Sync

    CreateOrResizeFBO();


    ViewportWorldGrid = std::make_shared<WorldGrid>();
    ViewportWorldGrid->TestCam = ViewportCam;
    ListOfViewportElements.push_back(ViewportWorldGrid);

    InitAllViewportElements();
    return 0;
}

void Viewport::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    Callbacks::processInput(ViewportWindow,DeltaTime);
    //handles all events that are in association with the viewport window
	glfwPollEvents();

    TickAllViewportElements(DeltaTime);
}

int Viewport::Render()
{
   
    glBindFramebuffer(GL_FRAMEBUFFER, msaaFBO);
    glViewport(0, 0, static_cast<GLsizei>(Context.ViewportWidth), static_cast<GLsizei>(Context.ViewportHeight));
    glEnable(GL_DEPTH_TEST);
    glClearColor(DefaultViewportBackgroundColor.x, DefaultViewportBackgroundColor.y, DefaultViewportBackgroundColor.z, DefaultViewportBackgroundColor.w);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    return 0;
}

int Viewport::LateRender()
{
   
    // Resolve MSAA regular texture
    glBindFramebuffer(GL_READ_FRAMEBUFFER, msaaFBO);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo);
    glBlitFramebuffer(
        0, 0, static_cast<GLint>(Context.ViewportWidth), static_cast<GLint>(Context.ViewportHeight),
        0, 0, static_cast<GLint>(Context.ViewportWidth), static_cast<GLint>(Context.ViewportHeight),
        GL_COLOR_BUFFER_BIT, GL_NEAREST
    );

    
    // Unbind for safety
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    int display_w, display_h;
    glfwGetFramebufferSize(ViewportWindow, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    //clears the background of the window instead of rendering to it, since viewport rendering is 
    //now done inside viewport window
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    
    return 0;
}

int Viewport::SwapBuffers()
{
   
    //needs to be performed last, hence this extra method
    glfwSwapBuffers(ViewportWindow);
    return 0;
}

int Viewport::DeInit()
{
    Super::DeInit();
    DeInitAllViewportElements();
    glfwTerminate();
    return 0;
}

int Viewport::InitAllViewportElements()
{
    for (auto& element : ListOfViewportElements)
    {
        element->Init();
    }
    return 0;
}

int Viewport::TickAllViewportElements(float DeltaTime)
{
    for (auto& element : ListOfViewportElements)
    {
        element->Tick(DeltaTime);
    }
    return 0;
}

int Viewport::RenderViewportElements()
{
	for (auto& element : ListOfViewportElements)
	{
        element->Render();
	}
    return 0;
}

int Viewport::DeInitAllViewportElements()
{
    for (auto& element : ListOfViewportElements)
    {
        element->DeInit();
    }
    return 0;
}

void Viewport::CreateOrResizeFBO()
{


   
    // If this is not the first call, delete the old resources
    if (colorTex) glDeleteTextures(1, &colorTex);
    if (depthRb) glDeleteRenderbuffers(1, &depthRb);
    if (fbo == 0) glGenFramebuffers(1, &fbo);

    if (msaaColorRb) glDeleteRenderbuffers(1, &msaaColorRb);
    if (msaaDepthRb) glDeleteRenderbuffers(1, &msaaDepthRb);
    if (msaaFBO == 0) glGenFramebuffers(1, &msaaFBO);

 
    int width = static_cast<int>(Context.ViewportWidth);
    int height = static_cast<int>(Context.ViewportHeight);


    glBindFramebuffer(GL_FRAMEBUFFER, msaaFBO);

    // MSAA color renderbuffer
    glGenRenderbuffers(1, &msaaColorRb);
    glBindRenderbuffer(GL_RENDERBUFFER, msaaColorRb);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, MSAA_SAMPLES, GL_RGB8, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, msaaColorRb);

    // MSAA depth/stencil renderbuffer
    glGenRenderbuffers(1, &msaaDepthRb);
    glBindRenderbuffer(GL_RENDERBUFFER, msaaDepthRb);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, MSAA_SAMPLES, GL_DEPTH24_STENCIL8, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, msaaDepthRb);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		ENGINE_LOG("MSAA Framebuffer not complete!", LogCategory::Viewport, LogType::Error);



    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    glGenTextures(1, &colorTex);
    glBindTexture(GL_TEXTURE_2D, colorTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorTex, 0);

    glGenRenderbuffers(1, &depthRb);
    glBindRenderbuffer(GL_RENDERBUFFER, depthRb);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, depthRb);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		ENGINE_LOG("Resolve Framebuffer not complete!", LogCategory::Viewport, LogType::Error);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    //also update the renderers 
    if(!NormalRenderer.expired())
    {
        NormalRenderer.lock()->Resize(width, height);
    }
    if (!SSAORenderer.expired())
    {
        SSAORenderer.lock()->Resize(width, height);
    }

}
