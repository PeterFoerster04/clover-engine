#include "EngineUIInspector.h"

#include <imgui.h>
#include "EngineUIManager.h"
#include "GameElement.h"

#include "GlmTransformMath.h"
#include "MeshComponent.h"

int EngineUIInspector::Init()
{
	
	return 0;
}

void EngineUIInspector::RenderWindow()
{
	
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(10.0f,10.0f));


	ImGui::Begin(WindowTitle.c_str());


	if (UIManager.lock()->SelectedGameElements.empty())
	{
		ImGui::End();
		ImGui::PopStyleVar();
		return;
	}

	std::string ElementName = UIManager.lock()->SelectedGameElements.back()->GetName();
	ImGui::Text(ElementName.c_str());
	DrawComponentTreePanel();
	DrawTransformPanel();
	
		
	ImGui::End();

	ImGui::PopStyleVar();
	
}

bool EngineUIInspector::IsMatrixValid(const glm::mat4& mat)
{
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			float val = mat[i][j];
			if (!std::isfinite(val)) // catches NaN, +Inf, -Inf
				return false;
		}
	}
	return glm::determinant(mat) != 0.0f; 
}

bool EngineUIInspector::DrawTransformPanel()
{
	ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
	bool opened = ImGui::TreeNodeEx("Transform", flags);

	if (!opened) return false;

	std::string ElementName = UIManager.lock()->SelectedGameElements.back()->GetName();
	glm::mat4 modelMatrix = UIManager.lock()->SelectedGameElements.back()->GetWorldTransform().ToMatrix();


	bool ValueChanged = false;

	glm::vec3 scale, translation, skew;
	glm::vec4 perspective;
	glm::quat rotation;


	// Decompose the matrix
	glm::decompose(modelMatrix, scale, rotation, translation, skew, perspective);

	// Convert quaternion to Euler angles (in degrees for ImGui display)
	glm::vec3 eulerAngles = glm::degrees(glm::eulerAngles(rotation));

	//|= if the bool is true it stays true, if not it becomes true
	//&translation.x passing reference to the first value of the vector of 3 values

	ImGui::Text("Position");
	ImGui::PushID("Position");
	ValueChanged |= ImGui::DragFloat3("##drag", &translation.x, 0.1f);
	ImGui::PopID();

	ImGui::Text("Rotation");
	ImGui::PushID("Rotation");
	ValueChanged |= ImGui::DragFloat3("##drag", &eulerAngles.x, 0.1f, -360, 360, "%.2f");
	ImGui::PopID();

	ImGui::Text("Scale");
	ImGui::PushID("Scale");
	ValueChanged |= ImGui::DragFloat3("##drag", &scale.x, 0.1f);
	ImGui::PopID();


	if (ValueChanged)
	{

		// Clamp and sanitize values before using them
		for (int i = 0; i < 3; ++i)
		{
			if (!std::isfinite(scale[i]) || scale[i] < ScaleMinValue)
				scale[i] = ScaleMinValue;
			if (!std::isfinite(translation[i]))
				translation[i] = 0.0f;
			if (!std::isfinite(eulerAngles[i]))
				eulerAngles[i] = 0.0f;
		}
		//in some cases negative scale caused the matrix to rest to 0, therefore hard sanitizing was needed

		// Recompose the matrix from edited values
		glm::mat4 t = glm::translate(glm::mat4(1.0f), translation);
		glm::mat4 r = glm::toMat4(glm::quat(glm::radians(eulerAngles)));
		glm::mat4 s = glm::scale(glm::mat4(1.0f), scale);

		glm::mat4 newMatrix = t * r * s;

		if (!IsMatrixValid(newMatrix))
		{
			ENGINE_LOG("Invalid transform, matrix reset.", LogCategory::UI, LogType::Warning);
			ImGui::End();
			ImGui::PopStyleVar();
			return false;
		}

		modelMatrix = t * r * s;

		//ENGINE_LOG("BEFORE SetWorldTransform");
		//std::cout << "Input Pos: " << translation.x <<" "<< translation.y <<" "<< translation.z << "\n";
		//std::cout << "Input Rot: " << eulerAngles.x << " " << eulerAngles.y << " " << eulerAngles.z << "\n";
		//std::cout << "Input Scl: " << scale.x << " " << scale.y << " " << scale.z << "\n";

		UIManager.lock()->SelectedGameElements.back()->SetWorldTransform(Transform::MatrixToTransform(newMatrix));
		if(!UIManager.lock()->SelectedGameElements.back()->ListOfRenderComponents.empty()) UIManager.lock()->SelectedGameElements.back()->ListOfRenderComponents[0]->SyncTransformToPhysicsTransform();

		//Transform resulting = UIManager.lock()->SelectedGameElements.back()->GetWorldTransform();
		//ENGINE_LOG("AFTER SetWorldTransform");
		//std::cout << "Result Pos: " << resulting.Position.X << " " << resulting.Position.Y << " " << resulting.Position.Z << "\n";
		//std::cout << "Result Rot: " << resulting.Rotation.pitch << " " << resulting.Rotation.yaw << " " << resulting.Rotation.roll << "\n";
		//std::cout << "Result Scl: " << resulting.Scale.X << " " << resulting.Scale.Y << " " << resulting.Scale.Z << "\n";
	}
	ImGui::TreePop();
	return true;
}

void EngineUIInspector::DrawComponentTreePanel()
{

	ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
	bool opened = ImGui::TreeNodeEx("ComponentTree", flags);

	if (!opened) return;
	//call first time for the root and then recursively for children
	DrawComponentTree(UIManager.lock()->SelectedGameElements.back()->RootComponent);

	ImGui::TreePop();

}

void EngineUIInspector::DrawComponentTree(const std::shared_ptr<TransformComponent>& component)
{
	ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
	bool opened = ImGui::TreeNodeEx(component->GetName().c_str(), flags);

	if (!opened) return;

	for (const std::shared_ptr<TransformComponent>& child : component->ChildComponents)
	{
		DrawComponentTree(child);
		ImGui::TreePop();
	}
	if(component->ChildComponents.empty())
	{
		ImGui::TreePop();
	}

	
}
