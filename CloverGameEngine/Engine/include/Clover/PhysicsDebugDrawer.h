#pragma once
#include <btBulletDynamicsCommon.h>
#include <vector>
#include <glm/glm.hpp>


struct Vector;

// default debug render class for physics
class PhysicsDebugDrawer : public btIDebugDraw
{

    struct DebugLine {
        glm::vec3 from;
        glm::vec3 to;
        glm::vec3 color;
    };
    std::vector<DebugLine> ColliderLines;

    std::vector<DebugLine> AdditionalLines;
    int DebugMode;
public:
    PhysicsDebugDrawer() : DebugMode(DBG_DrawWireframe) 
    {
        
    }

    void drawLine(const btVector3& from, const btVector3& to, const btVector3& color) override;

    // used to add additional debug lines to render
    void DrawExtraLine(const Vector& from, const Vector& to, const Vector& color);

    void setDebugMode(int debugMode) override { DebugMode = debugMode; }
    int getDebugMode() const override { return DebugMode; }

    void clearLines() override;
    void flushLines() override;

    void draw3dText(const btVector3& location, const char* textString) override;
    void drawContactPoint(const btVector3& PointOnB, const btVector3& normalOnB, btScalar distance, int lifeTime, const btVector3& color) override;
    void reportErrorWarning(const char* warningString) override;
    const std::vector<DebugLine>& GetLines()
    {
        return ColliderLines;
    }

    const std::vector<DebugLine>& GetAdditionalLines()
    {
        return AdditionalLines;
    }
};

