#include "JJCityBlockoutGenerator.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstanceDynamic.h"

AJJCityBlockoutGenerator::AJJCityBlockoutGenerator()
{
    PrimaryActorTick.bCanEverTick = false;
    USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);
}

void AJJCityBlockoutGenerator::BeginPlay()
{
    Super::BeginPlay();

    if (bGenerateOnBeginPlay)
    {
        BuildDistrict();
    }
}

void AJJCityBlockoutGenerator::AddBlock(
    const FVector& LocalLocation,
    const FVector& Dimensions,
    const FLinearColor& Color,
    const TCHAR* Label)
{
    // LoadObject is intentional here: ConstructorHelpers is constructor-only,
    // while this generator creates its block components during BeginPlay.
    UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(
        nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));

    if (!CubeMesh)
    {
        UE_LOG(LogTemp, Warning, TEXT("JJ Blockout: engine cube mesh not found."));
        return;
    }

    UStaticMeshComponent* Block = NewObject<UStaticMeshComponent>(this);
    if (!Block)
    {
        return;
    }

    Block->SetMobility(EComponentMobility::Movable);
    Block->SetStaticMesh(CubeMesh);
    Block->SetCollisionProfileName(TEXT("BlockAll"));
    Block->SetGenerateOverlapEvents(false);
    Block->SetupAttachment(GetRootComponent());
    AddInstanceComponent(Block);
    Block->RegisterComponent();

    const FVector ScaledDimensions = Dimensions * LayoutScale;
    Block->SetRelativeLocation(LocalLocation * LayoutScale);
    Block->SetRelativeScale3D(ScaledDimensions / 100.0f);

    UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(
        UMaterial::GetDefaultMaterial(MD_Surface), this);
    if (Material)
    {
        Material->SetVectorParameterValue(TEXT("BaseColor"), Color);
        Material->SetVectorParameterValue(TEXT("Color"), Color);
        Block->SetMaterial(0, Material);
    }

    Block->ComponentTags.Add(FName(Label));
}

void AJJCityBlockoutGenerator::BuildDistrict()
{
    // Coordinate convention: X runs inland from the coast; Y runs along the shoreline.
    // All dimensions and positions are centimeters before LayoutScale.

    // Flat land under the prototype district.
    AddBlock(FVector(3500, 0, -85), FVector(9200, 7000, 90),
        FLinearColor(0.20f, 0.25f, 0.18f), TEXT("DistrictGround"));

    // Coastal water and pale sand strip.
    AddBlock(FVector(-900, 0, -90), FVector(1800, 6200, 160),
        FLinearColor(0.025f, 0.22f, 0.32f), TEXT("CoastalWater"));
    AddBlock(FVector(150, 0, -28), FVector(420, 6200, 55),
        FLinearColor(0.72f, 0.62f, 0.43f), TEXT("Beach"));

    // Boardwalk and marina edge.
    AddBlock(FVector(560, 0, 18), FVector(260, 5900, 36),
        FLinearColor(0.28f, 0.16f, 0.10f), TEXT("Boardwalk"));
    AddBlock(FVector(1050, -2050, -12), FVector(850, 1050, 24),
        FLinearColor(0.12f, 0.18f, 0.22f), TEXT("MarinaBasin"));
    AddBlock(FVector(1050, -2050, 18), FVector(980, 90, 50),
        FLinearColor(0.42f, 0.31f, 0.19f), TEXT("MarinaPier"));

    // Main promenade / city arrival.
    AddBlock(FVector(1050, 0, 12), FVector(250, 6200, 24),
        FLinearColor(0.30f, 0.31f, 0.32f), TEXT("Promenade"));
    AddBlock(FVector(1900, 0, 8), FVector(260, 6200, 16),
        FLinearColor(0.10f, 0.10f, 0.11f), TEXT("CoastalBoulevard"));
    AddBlock(FVector(2850, 0, 8), FVector(220, 6200, 16),
        FLinearColor(0.10f, 0.10f, 0.11f), TEXT("InlandBoulevard"));

    // Grand Juice Hotel landmark and arrival court.
    AddBlock(FVector(1550, 650, 280), FVector(760, 780, 560),
        FLinearColor(0.72f, 0.68f, 0.57f), TEXT("GrandJuiceHotel"));
    AddBlock(FVector(1550, 650, 22), FVector(1050, 1100, 44),
        FLinearColor(0.36f, 0.30f, 0.22f), TEXT("HotelArrivalCourt"));

    // Central social plaza and entertainment anchors.
    AddBlock(FVector(2300, 0, 18), FVector(900, 1050, 36),
        FLinearColor(0.46f, 0.37f, 0.25f), TEXT("CityPlaza"));
    AddBlock(FVector(2550, 1750, 190), FVector(700, 760, 380),
        FLinearColor(0.40f, 0.12f, 0.18f), TEXT("EntertainmentHall"));
    AddBlock(FVector(2500, -1650, 110), FVector(680, 800, 220),
        FLinearColor(0.18f, 0.34f, 0.30f), TEXT("WaterfrontMarket"));

    // Residential neighborhood blocks, deliberately low-rise in the first slice.
    for (int32 Row = 0; Row < 3; ++Row)
    {
        for (int32 Column = 0; Column < 4; ++Column)
        {
            const float X = 3600.0f + Row * 850.0f;
            const float Y = -2200.0f + Column * 1450.0f;
            const float Height = 180.0f + ((Row + Column) % 2) * 90.0f;
            AddBlock(FVector(X, Y, Height * 0.5f), FVector(520, 620, Height),
                FLinearColor(0.48f, 0.49f, 0.46f), TEXT("ResidentialBlock"));
        }
    }

    // Distant mountain wall / resort silhouette behind the inland skyline.
    AddBlock(FVector(6500, 0, 620), FVector(1100, 6500, 1240),
        FLinearColor(0.20f, 0.27f, 0.31f), TEXT("MountainBackdrop"));
    AddBlock(FVector(6100, 1800, 180), FVector(520, 620, 360),
        FLinearColor(0.58f, 0.62f, 0.64f), TEXT("MountainResort"));
}