#include "TestElementSubclass.h"
#include "MeshComponent.h"

void TestElementSubclass::AddComponents()
{
	Super::AddComponents();

	MeshComp = CreateComponent<MeshComponent>(GetThis<TestElementSubclass>(), "MeshComponent");
	RootComponent = MeshComp;


}

int TestElementSubclass::Init()
{
	Super::Init();



	return 0;
}

void TestElementSubclass::Start()
{
	Super::Start();
}

void TestElementSubclass::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	
}

int TestElementSubclass::DeInit()
{
	Super::DeInit();
	return 0;
}
