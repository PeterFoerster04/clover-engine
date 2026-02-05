#pragma once

#include <glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Vector.h"
#include "Viewport.h"

// Defines several possible options for camera movement. Used as abstraction to stay away from window-system specific input methods
enum Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
};

class ViewportCamera
{
    
public:


    // Default camera values
    const float YAW = -90.0f;
    const float PITCH = 0.0f;
    const float SPEED = 8.0f;
    const float FASTSPEED = 20.0f;
    const float SENSITIVITY = 0.1f;
    const float ZOOM = 45.0f;

    // camera Attributes
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;
    // euler Angles
    float Yaw;
    float Pitch;
    // camera options
    float MovementSpeed;
    float MouseSensitivity;
    float Zoom;

    float NearClippingPlane = 0.1f;
    float FarClippingPlane = 100.0f;

    //TODO: screen height and with hard coded, must be removed
    float lastX = 800 / 2.0f;
    float lastY = 600 / 2.0f;
    bool firstMouse = true;

    ViewportContext& CamContext;

    // constructor with vectors
    ViewportCamera(ViewportContext& Context,glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f)) :
	Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM), CamContext(Context)
    {
        Yaw = YAW;
        Position = position;
        WorldUp = up;
        
        Pitch = PITCH;
        UpdateCameraVectors();
    }

    // returns the view matrix calculated using Euler Angles and the LookAt Matrix
    glm::mat4 GetViewMatrix()
    {
        return glm::lookAt(Position, Position + Front, Up);
    }
    glm::mat4 GetViewMatrix() const
    {
        return glm::lookAt(Position, Position + Front, Up);
    }

    glm::mat4 GetProjectionMatrix()
    {
        return glm::perspective(glm::radians(Zoom), CamContext.AspectRatio(), NearClippingPlane, FarClippingPlane);
    }
    glm::mat4 GetProjectionMatrix() const
    {
        return glm::perspective(glm::radians(Zoom), CamContext.AspectRatio(), NearClippingPlane, FarClippingPlane);
    }
    glm::mat4 GetViewProjectionMatrix()
    {
        return GetProjectionMatrix() * GetViewMatrix();
    }

    glm::mat4 GetViewProjectionMatrix() const
    {
        return GetProjectionMatrix() * GetViewMatrix();
    }
    // processes input received from any keyboard-like input system. Accepts input parameter in the form of camera defined ENUM (to abstract it from windowing systems)
    void ProcessKeyboard(Camera_Movement direction, float deltaTime);
   

    // processes input received from a mouse input system. Expects the offset value in both the x and y direction.
    void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true);

    // processes input received from a mouse scroll-wheel event. Only requires input on the vertical wheel-axis
    void ProcessMouseScroll(float yoffset);

    void SetClippingPlaneDistances(float NewNear, float NewFar)
    {
        NearClippingPlane = NewNear;
        FarClippingPlane = NewFar;
    }

    Vector ScreenToWorldDirection(const glm::vec2& screenPos, const glm::vec2& viewportSize) const;
   

private:
    // calculates the front vector from the Camera's (updated) Euler Angles
    void UpdateCameraVectors();
};

