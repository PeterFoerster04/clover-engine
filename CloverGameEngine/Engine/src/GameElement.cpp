#include "GameElement.h"

#include "DataComponent.h"
#include "MeshComponent.h"
#include "TransformComponent.h"

//This function acts as a space to create components used by a GameElement, since creation of components in usual constructor can cause issues
void GameElement::AddComponents()
{

	RootComponent = CreateComponent<TransformComponent>(GetThis<GameElement>(), "RootTransformComponent");

}

int GameElement::Init()
{
	Super::Init();


	for (std::shared_ptr<DataComponent>& component : ListOfDataComponents)
	{
		component->Init();
	}
	for (std::shared_ptr<TransformComponent>& component : ListOfTransformComponents)
	{
		component->Init();
	}

	
	
	ENGINE_LOG("Base initialization process done for: " + GameUnitName,LogCategory::GameElement, LogType::Success);
	return 0;
}

void GameElement::Start()
{
	Super::Start();
}

void GameElement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	for (std::shared_ptr<DataComponent>& component : ListOfDataComponents)
	{
		component->Tick(DeltaTime);
	}
	for (std::shared_ptr<TransformComponent>& component : ListOfTransformComponents)
	{
		component->Tick(DeltaTime);
	}
}

int GameElement::DeInit()
{
	Super::DeInit();
	for (std::shared_ptr<DataComponent>& component : ListOfDataComponents)
	{
		component->DeInit();
	}
	for (std::shared_ptr<TransformComponent>& component : ListOfTransformComponents)
	{
		component->DeInit();
	}
	ENGINE_LOG("DeInit called for: " + GameUnitName,LogCategory::GameElement,LogType::Success);
	return 0;
}

void GameElement::SetWorldPosition(const Vector& NewPosition)
{

	RootComponent->SetWorldPosition(NewPosition);
}

Vector GameElement::GetWorldPosition() const
{
	return RootComponent->GetWorldPosition();

}

void GameElement::SetRelativePosition(const Vector& position)
{
	RootComponent->SetRelativePosition(position);
}

Vector GameElement::GetRelativePosition() const
{
	return RootComponent->GetRelativePosition();
}

void GameElement::SetRelativeRotation(const Rotator& rotation)
{
	RootComponent->SetRelativeRotation(rotation);
}

Rotator GameElement::GetRelativeRotation() const
{
	return RootComponent->GetRelativeRotation();
}

void GameElement::SetWorldRotation(const Rotator& rotation)
{
	RootComponent->SetWorldRotation(rotation);
}

Rotator GameElement::GetWorldRotation() const
{
	return RootComponent->GetWorldRotation();
}

void GameElement::SetRelativeScale(const Vector& scale)
{
	RootComponent->SetRelativeScale(scale);
}

Vector GameElement::GetRelativeScale() const
{
	return RootComponent->GetRelativeScale();
}

void GameElement::SetWorldScale(const Vector& scale)
{
	RootComponent->SetWorldScale(scale);
}

Vector GameElement::GetWorldScale() const
{
	return RootComponent->GetWorldScale();
}


void GameElement::SetWorldTransform(const Transform& transform) {
	RootComponent->SetWorldTransform(transform);
	UpdateTransformHierarchy();
}

Transform GameElement::GetWorldTransform() const {
	return RootComponent->GetWorldTransform();
}

void GameElement::SetRelativeTransform(const Transform& transform) {
	RootComponent->SetRelativeTransform(transform);
}

Transform GameElement::GetRelativeTransform() const {
	return RootComponent->GetRelativeTransform();
}

void GameElement::UpdateTransformHierarchy()
{

	RootComponent->UpdateWorldTransform(); // 1. Update self

	for (auto& child : GameElementChildren)  // 2. Update children
	{
		if (child)
			child->UpdateTransformHierarchy();  // recursive
	}
}

void GameElement::Serialize(nlohmann::ordered_json& out)
{
	GameUnitBase::Serialize(out);

	out["type"] = GetClassName();
	out["name"] = GetName();

	Transform transform = GetWorldTransform();
	out["root_transform"] = {
		{"position", {transform.Position.X, transform.Position.Y, transform.Position.Z}},
		{"rotation", {transform.Rotation.pitch, transform.Rotation.yaw, transform.Rotation.roll}},
		{"scale", {transform.Scale.X, transform.Scale.Y, transform.Scale.Z}}
	};
}

void GameElement::Deserialize(nlohmann::ordered_json& in)
{
	GameUnitBase::Deserialize(in);

	const auto& t = in["root_transform"];
	SetWorldPosition(Vector(t["position"][0], t["position"][1], t["position"][2]));
	SetWorldRotation(Rotator(t["rotation"][0], t["rotation"][1], t["rotation"][2]));
	SetWorldScale(Vector(t["scale"][0], t["scale"][1], t["scale"][2]));


}
