#include "CallbackFunctions.h"

#include <imgui_impl_glfw.h>

#include "EngineMacros.h"
#include "EngineUIWindowInputContext.h"
#include "ViewportCamera.h"


namespace Callbacks {
	void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
		glViewport(0, 0, width, height);

        if (Viewport* viewport = static_cast<Viewport*>(glfwGetWindowUserPointer(window))) {
            viewport->GetContext().ViewportWidth = static_cast<float>(width);
            viewport->GetContext().ViewportHeight = static_cast<float>(height);
            viewport->CreateOrResizeFBO();
        }
	}


	void processInput(GLFWwindow* window, float DeltaTime)
	{
        ViewportCamera* camera = static_cast<ViewportCamera*>(glfwGetWindowUserPointer(window));
        if (!camera) {
            ENGINE_LOG("Input Callback Failed. Viewport-Camera is nullptr", LogCategory::Viewport, LogType::Error);
            return;
        }

		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
			glfwSetWindowShouldClose(window, true);

        //only if mouse is clicked and hovered in window, allow movement in viewport
        if (!GlobalEngineInputContext.ViewportRightClickActive) {
            return;
        }

        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
            camera->MovementSpeed = camera->FASTSPEED;
        else if(glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_RELEASE)
            camera->MovementSpeed = camera->SPEED;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            camera->ProcessKeyboard(FORWARD, DeltaTime);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            camera->ProcessKeyboard(BACKWARD, DeltaTime);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            camera->ProcessKeyboard(LEFT, DeltaTime);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            camera->ProcessKeyboard(RIGHT, DeltaTime);


	}

    void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
    {

        ViewportCamera* camera = static_cast<ViewportCamera*>(glfwGetWindowUserPointer(window));
        if (!camera) {
            ENGINE_LOG("Mouse Callback Failed. Viewport-Camera is nullptr", LogCategory::Viewport, LogType::Error);
            return;
        }
       
        float xpos = static_cast<float>(xposIn);
        float ypos = static_cast<float>(yposIn);

        if (camera->firstMouse)
        {
            camera->lastX = xpos;
            camera->lastY = ypos;
            camera->firstMouse = false;
            return;
        }

        float xoffset = xpos - camera->lastX;
        float yoffset = camera->lastY - ypos; // reversed since y-coordinates go from bottom to top

        camera->lastX = xpos;
        camera->lastY = ypos;
        if (GlobalEngineInputContext.ViewportRightClickActive) {
            camera->ProcessMouseMovement(xoffset, yoffset);
        }

    }

    // glfw: whenever the mouse scroll wheel scrolls, this callback is called
  
    void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
    {
        ViewportCamera* camera = static_cast<ViewportCamera*>(glfwGetWindowUserPointer(window));
        if (!camera) {
            ENGINE_LOG("Scroll Callback Failed. Viewport-Camera is nullptr", LogCategory::Viewport, LogType::Error);
            return;
        }

        //only if mouse is clicked and hovered in window, allow movement in viewport
        if (GlobalEngineInputContext.ViewportRightClickActive) {
            camera->ProcessMouseScroll(static_cast<float>(yoffset));
        }
        
    }

   
}
 