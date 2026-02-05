#include "PhysicsDebugDrawer.h"
#include "Vector.h"


void PhysicsDebugDrawer::drawLine(const btVector3& from, const btVector3& to, const btVector3& color)
{
    ColliderLines.push_back({
    glm::vec3(from.x(), from.y(), from.z()),
    glm::vec3(to.x(), to.y(), to.z()),
    glm::vec3(color.x(), color.y(), color.z())
    });
}

void PhysicsDebugDrawer::DrawExtraLine(const Vector& from, const Vector& to, const Vector& color)
{
    AdditionalLines.push_back({
    glm::vec3(from.X, from.Y, from.Z),
    glm::vec3(to.X, to.Y, to.Z),
    glm::vec3(color.X, color.Y, color.Z)
    });
}

void PhysicsDebugDrawer::clearLines()
{
    ColliderLines.clear();
}

void PhysicsDebugDrawer::flushLines()
{

}

void PhysicsDebugDrawer::draw3dText(const btVector3& location, const char* textString)
{
}

void PhysicsDebugDrawer::drawContactPoint(const btVector3& PointOnB, const btVector3& normalOnB, btScalar distance,
	int lifeTime, const btVector3& color)
{
}

void PhysicsDebugDrawer::reportErrorWarning(const char* warningString)
{
}
