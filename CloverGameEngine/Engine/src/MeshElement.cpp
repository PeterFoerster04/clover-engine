#include "MeshElement.h"
#include "MeshComponent.h"




void MeshElement::AddComponents()
{
	Super::AddComponents();

	MeshComp = CreateComponent<MeshComponent>(GetThis<MeshElement>(), "MeshComponent");
	MeshComp->SetParentComponent(RootComponent);


}

int MeshElement::Init()
{
	Super::Init();



	return 0;
}

void MeshElement::Start()
{
	Super::Start();
}

void MeshElement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int MeshElement::DeInit()
{
	Super::DeInit();
	return 0;
}
