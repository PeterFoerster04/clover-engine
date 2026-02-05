#pragma once

#include "GameComponent.h"
#include "Transform.h"
#include "vector"

//base class for components with a representation in space
class TransformComponent :public GameComponent
{

	using Super = GameComponent;
public:
	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	std::vector<std::shared_ptr<TransformComponent>> ChildComponents;
private:
	std::weak_ptr<TransformComponent> ParentComponent;


	//model matrix is now wrapped around a Transform
	Transform ComponentRelativeTransform;

	//this is stored,so it is not calculated on every get world position call
	Transform CachedWorldTransform;
public:

	std::string GetClassName() const override { return "TransformComponent"; }

	void UpdateWorldTransform();
	//Transform
	void SetRelativeTransform(const Transform& newTransform);
	Transform GetRelativeTransform() const;

	void SetWorldTransform(const Transform& worldTransform);
	Transform GetWorldTransform() const;

	//Position
	void SetRelativePosition(const Vector& position);
	Vector GetRelativePosition() const;

	void SetWorldPosition(const Vector& position);
	Vector GetWorldPosition() const;

	//Rotation 
	void SetRelativeRotation(const Rotator& rotation);
	Rotator GetRelativeRotation() const;

	void SetWorldRotation(const Rotator& rotation);
	Rotator GetWorldRotation() const;

	//Scale 
	virtual void SetRelativeScale(const Vector& scale);
	Vector GetRelativeScale() const;

	virtual void SetWorldScale(const Vector& scale);
	Vector GetWorldScale() const;

	std::weak_ptr<TransformComponent> GetParentComponent() const
	{
		return ParentComponent;
	}
	void SetParentComponent(const std::shared_ptr<TransformComponent>& Parent) 
	{
		if(!Parent)
		{
			ENGINE_LOG("Trying to attach nullptr component to: " + GetName(), LogCategory::GameElement, LogType::Error);
			return;
		}


		// Remove itself from previous parent
		if (auto currentParent = ParentComponent.lock()) {
			auto& siblings = currentParent->ChildComponents;
			siblings.erase(std::remove(siblings.begin(), siblings.end(),GetThis<TransformComponent>()), siblings.end());
		}

		//attach to new parent
		ParentComponent = Parent;
		Parent->ChildComponents.push_back(GetThis<TransformComponent>());
		UpdateWorldTransform();
	}


	void Serialize(nlohmann::ordered_json& out) override;
	void Deserialize(nlohmann::ordered_json& in) override;
};

