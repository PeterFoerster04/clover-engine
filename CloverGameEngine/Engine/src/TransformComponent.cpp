#include "TransformComponent.h"

int TransformComponent::Init()
{
	Super::Init();
	return 0;
}

void TransformComponent::Start()
{
	Super::Start();
}

void TransformComponent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int TransformComponent::DeInit()
{
	Super::DeInit();
	return 0;
}

void TransformComponent::UpdateWorldTransform()
{
	if (auto parent = ParentComponent.lock()) {
		glm::mat4 parentWorld = parent->GetWorldTransform().ToMatrix();
		glm::mat4 combined = parentWorld * ComponentRelativeTransform.ToMatrix();
		CachedWorldTransform = Transform::MatrixToTransform(combined);
	}
	else {
		CachedWorldTransform = ComponentRelativeTransform;
	}

	for (auto& child : ChildComponents) {
		child->UpdateWorldTransform();
	}
}

void TransformComponent::SetRelativeTransform(const Transform& newTransform)
{
	ComponentRelativeTransform = newTransform;
	UpdateWorldTransform();
}

Transform TransformComponent::GetRelativeTransform() const
{
	return ComponentRelativeTransform;
}

void TransformComponent::SetWorldTransform(const Transform& newWorldTransform)
{
	if (auto parent = ParentComponent.lock()) {
		glm::mat4 parentWorld = parent->GetWorldTransform().ToMatrix();
		glm::mat4 local = glm::inverse(parentWorld) * newWorldTransform.ToMatrix();
		ComponentRelativeTransform = Transform::MatrixToTransform(local);
	}
	else {
		ComponentRelativeTransform = newWorldTransform;
	}
	UpdateWorldTransform();

}

Transform TransformComponent::GetWorldTransform() const
{
	return CachedWorldTransform;
}

void TransformComponent::SetRelativePosition(const Vector& position)
{
	ComponentRelativeTransform.Position = position;
	UpdateWorldTransform();
}

Vector TransformComponent::GetRelativePosition() const
{
	return ComponentRelativeTransform.Position;
}

void TransformComponent::SetWorldPosition(const Vector& position)
{
	Transform currentWorld = GetWorldTransform();
	currentWorld.Position = position;
	SetWorldTransform(currentWorld);

}

Vector TransformComponent::GetWorldPosition() const
{
	return GetWorldTransform().Position;
}

void TransformComponent::SetRelativeRotation(const Rotator& rotation)
{
	ComponentRelativeTransform.Rotation = rotation;
	UpdateWorldTransform();
}

Rotator TransformComponent::GetRelativeRotation() const
{
	return ComponentRelativeTransform.Rotation;
}

void TransformComponent::SetWorldRotation(const Rotator& rotation)
{
	Transform currentWorld = GetWorldTransform();
	currentWorld.Rotation = rotation;
	SetWorldTransform(currentWorld);
}

Rotator TransformComponent::GetWorldRotation() const
{
	return GetWorldTransform().Rotation;
}

void TransformComponent::SetRelativeScale(const Vector& scale)
{
	ComponentRelativeTransform.Scale = scale;
	UpdateWorldTransform();
}

Vector TransformComponent::GetRelativeScale() const
{
	return ComponentRelativeTransform.Scale;
}

void TransformComponent::SetWorldScale(const Vector& scale)
{
	Transform currentWorld = GetWorldTransform();
	currentWorld.Scale = scale;
	SetWorldTransform(currentWorld);
}

Vector TransformComponent::GetWorldScale() const
{
	return GetWorldTransform().Scale;
}

void TransformComponent::Serialize(nlohmann::ordered_json& out)
{
	GameComponent::Serialize(out);

	Transform transform = GetWorldTransform();
	out["component_transform"] = {
		{"position", {transform.Position.X, transform.Position.Y, transform.Position.Z}},
		{"rotation", {transform.Rotation.pitch, transform.Rotation.yaw, transform.Rotation.roll}},
		{"scale", {transform.Scale.X, transform.Scale.Y, transform.Scale.Z}}
	};

}

void TransformComponent::Deserialize(nlohmann::ordered_json& in)
{
	GameComponent::Deserialize(in);

	const auto& t = in["component_transform"];
	SetWorldPosition(Vector(t["position"][0], t["position"][1], t["position"][2]));
	SetWorldRotation(Rotator(t["rotation"][0], t["rotation"][1], t["rotation"][2]));
	SetWorldScale(Vector(t["scale"][0], t["scale"][1], t["scale"][2]));

}











