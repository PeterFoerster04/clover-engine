#include "SkyBoxElement.h"
#include "SkyBoxComponent.h"

void SkyBoxElement::AddComponents()
{
	Super::AddComponents();

	SkyBoxComp = CreateComponent<SkyBoxComponent>(GetThis<SkyBoxElement>(), "SkyBoxComp");
	SkyBoxComp->SetParentComponent(RootComponent);
}

int SkyBoxElement::Init()
{
	Super::Init();

	return 0;
}

void SkyBoxElement::Start()
{
	Super::Start();
}

void SkyBoxElement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int SkyBoxElement::DeInit()
{
	Super::DeInit();
	return 0;
}

