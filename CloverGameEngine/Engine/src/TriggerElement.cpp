#include "TriggerElement.h"

#include "TriggerComponent.h"

void TriggerElement::AddComponents()
{
	Super::AddComponents();

	TriggerComp = CreateComponent<TriggerComponent>(GetThis<TriggerElement>(), "TriggerComponent");
	TriggerComp->SetParentComponent(RootComponent);
}

int TriggerElement::Init()
{
	Super::Init();
	return 0;
}

void TriggerElement::Start()
{
	Super::Start();
}

void TriggerElement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int TriggerElement::DeInit()
{
	Super::DeInit();
	return 0;
}
