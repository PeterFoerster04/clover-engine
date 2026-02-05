#include "LightElement.h"
#include "LightComponent.h"

void LightElement::AddComponents()
{
	Super::AddComponents();

	LightComp = CreateComponent<LightComponent>(GetThis<LightElement>(), "LightComp");
	LightComp->SetParentComponent(RootComponent);
}

int LightElement::Init()
{
	Super::Init();

	return 0;
}

void LightElement::Start()
{
	Super::Start();
}

void LightElement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int LightElement::DeInit()
{
	Super::DeInit();
	return 0;
}
