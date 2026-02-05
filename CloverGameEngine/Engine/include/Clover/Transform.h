#pragma once
#include "GlmTransformMath.h"
#include "Rotator.h"
#include "Vector.h"

//transform wrapper for glm transforms
struct Transform
{

	Vector Position;
	Rotator Rotation;
	Vector Scale;


	Transform(const Vector& vec, const Rotator& rot = Rotator(), const Vector& scaleVec = Vector(1.0f)) :
	Position(vec), Rotation(rot), Scale(scaleVec)
	{
		
	}
    Transform(): Position(0.0f, 0.0f, 0.0f),Rotation(0.0f, 0.0f, 0.0f),
        Scale(1.0f, 1.0f, 1.0f)
	{
		
	}

    glm::mat4 ToMatrix() const {
        glm::mat4 identity = glm::mat4(1.0f);

        glm::mat4 translation = glm::translate(identity, Position.ToGlmVec());
        glm::mat4 rotationMat = Rotation.ToRotationMatrix();
        glm::mat4 scaling = glm::scale(identity, Scale.ToGlmVec());

        return translation * rotationMat * scaling; 
    }


    static Transform MatrixToTransform(const glm::mat4& matrix) {

        glm::vec3 translation;
        glm::vec3 skew;
        glm::vec4 perspective;
        glm::quat orientation;
        glm::vec3 scaling;

        bool success = glm::decompose(matrix, scaling, orientation, translation, skew, perspective);

        Transform result;
        if (success) {
            result.Position = Vector(translation);
            result.Rotation = Rotator::FromQuaternion(orientation);
            result.Scale = Vector(scaling);
        }
        return result;
    }

    Vector GetForwardVector() const {
        // local forward vector unreal-style: -Z
        glm::vec3 dir = Rotation.ToQuaternion() * glm::vec3(0, 0, -1);
        return Vector(dir);
    }

    Vector GetRightVector() const {
        // local right vector +X
        glm::vec3 dir = Rotation.ToQuaternion() * glm::vec3(1, 0, 0);
        return Vector(dir);
    }

    Vector GetUpVector() const {
        // local up vector +Y
        glm::vec3 dir = Rotation.ToQuaternion() * glm::vec3(0, 1, 0);
        return Vector(dir);
    }

    Vector GetBackwardVector() const {
        return GetForwardVector() * -1.0f;
    }

    Vector GetLeftVector() const {
        return GetRightVector() * -1.0f;
    }

    Vector GetDownVector() const {
        return GetUpVector() * -1.0f;
    }
};
