#pragma once

#include "glad.h"
#include "GLFW/glfw3.h"


namespace Callbacks {
	void framebuffer_size_callback(GLFWwindow* window, int width, int height);
	void processInput(GLFWwindow* window, float DeltaTime);

	void mouse_callback(GLFWwindow* window, double xpos, double ypos);
	void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
	
}
