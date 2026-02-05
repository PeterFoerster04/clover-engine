#pragma once
#include <iostream>
#include <memory>
#include <vector>

#include "GameElementMacros.h"
#include "GameUnitBase.h"
#include "Scene.h"
#include "SceneSerializer.h"
#include "Vector.h"



class GameComponent;
class MeshComponent;
class TransformComponent;
class DataComponent;

// base container for game functionality
class GameElement : public GameUnitBase
{

	using Super = GameUnitBase;

	

protected:
	


	bool IsSelected = false;
public:

	std::shared_ptr<TransformComponent> RootComponent;

	std::vector<std::shared_ptr<MeshComponent>> ListOfRenderComponents;
	std::vector<std::shared_ptr<DataComponent>> ListOfDataComponents;
	std::vector<std::shared_ptr<TransformComponent>> ListOfTransformComponents;

	std::weak_ptr<GameElement> ParentGameElement;
	std::vector<std::shared_ptr<GameElement>> GameElementChildren;

	virtual void AddComponents();

	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	virtual std::string GetClassName() const { return "GameElement"; }

	//Transformation operations

	//Position
	void SetWorldPosition(const Vector& position);
	Vector GetWorldPosition() const;

	void SetRelativePosition(const Vector& position);
	Vector GetRelativePosition() const;

	//Rotation 
	void SetRelativeRotation(const Rotator& rotation);
	Rotator GetRelativeRotation() const;

	void SetWorldRotation(const Rotator& rotation);
	Rotator GetWorldRotation() const;

	//Scale 
	void SetRelativeScale(const Vector& scale);
	Vector GetRelativeScale() const;

	void SetWorldScale(const Vector& scale);
	Vector GetWorldScale() const;


	void SetWorldTransform(const Transform& transform);
	Transform GetWorldTransform() const;

	void SetRelativeTransform(const Transform& transform);
	Transform GetRelativeTransform() const;

	void UpdateTransformHierarchy();


	void SetSelected(bool toggle)
	{
		IsSelected = toggle;
	}
	bool GetSelected() const
	{
		return IsSelected;
	}
	std::vector<std::shared_ptr<GameElement>>& GetChildren()
	{
		return GameElementChildren;
	}


	void AttachGameElement(const std::shared_ptr<GameElement>& child)
	{
		if (!child) {

			ENGINE_LOG("Trying to attach nullptr Game Element to: " + GetName(), LogCategory::GameElement, LogType::Error);
			return;
		}
		child->ParentGameElement = GetThis<GameElement>();
		GameElementChildren.push_back(child);
		child->RootComponent->SetParentComponent(this->RootComponent);
	}

	void Serialize(nlohmann::ordered_json& out) override;
	void Deserialize(nlohmann::ordered_json& in) override;

	//component registration and creation
protected:
	template <typename T,typename = std::enable_if_t<std::is_base_of_v<GameComponent, T>>>
	std::shared_ptr<T> CreateComponent(const std::shared_ptr<GameElement>& Owner, const std::string& Name)
	{
		static_assert(std::is_base_of<GameComponent, T>::value, "T must derive from Base");
		std::shared_ptr<T> NewGameComponent = std::make_shared<T>();

		//setting main values
		NewGameComponent->SetName(Name);
		NewGameComponent->SetOwner(Owner);


		//constexpr ensures that the compiler only compiles the correct branch of the if statement skipping the other ones
		//otherwise the compiler will try to compile all paths, which will cause errors because the type traits
		//isd based of, is not a runtime function but a compile time check


		//differentiation between the main types of components, for list storage reasons and attachment 
		if constexpr (std::is_base_of<DataComponent, T>())
		{
			ListOfDataComponents.push_back(NewGameComponent);
			ENGINE_LOG("Created DataComponent: " + Name + " for Element: " + Owner->GetName(),LogCategory::GameElement,LogType::Success);
		}
		else if constexpr (std::is_base_of<TransformComponent, T>())
		{
			ListOfTransformComponents.push_back(NewGameComponent);
			ENGINE_LOG("Created TransformComponent: " + Name + " for Element: " + Owner->GetName(), LogCategory::GameElement, LogType::Success);
		}

		//adding renderable components to extra list to call render function
		if constexpr (std::is_base_of<MeshComponent, T>())
		{
			ListOfRenderComponents.push_back(NewGameComponent);
			ENGINE_LOG("Added MeshComponent: " + Name + " to Render List",LogCategory::GameElement);
		}

		return NewGameComponent;
	}


	


};
REGISTER_GAME_ELEMENT(GameElement);
// registry for scene saving and loading