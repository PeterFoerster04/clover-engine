#pragma once



struct Rotator
{
    float pitch, yaw, roll; // in degrees

    Rotator() : pitch(0), yaw(0), roll(0)
    {
	    
    }


    Rotator(float pitch, float yaw, float roll) : pitch(pitch), yaw(yaw), roll(roll)
    {
	    
    }


    glm::quat ToQuaternion() const {
        // GLM expects angles in radians
        glm::vec3 radians = glm::radians(glm::vec3(pitch, yaw, roll));
        return glm::quat(radians); // Equivalent to yaw-pitch-roll (ZXY order)
    }

    glm::mat4 ToRotationMatrix() const {
       
        return glm::mat4_cast(ToQuaternion());
    }
    

    static Rotator FromQuaternion(const glm::quat& q) {
        glm::vec3 euler = glm::degrees(glm::eulerAngles(q));
        return Rotator(euler.x, euler.y, euler.z);
    }

};
