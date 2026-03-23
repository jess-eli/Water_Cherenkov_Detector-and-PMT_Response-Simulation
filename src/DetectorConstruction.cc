#include "DetectorConstruction.hh"
#include "PMTHit.hh"

#include "G4SystemOfUnits.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "SensitiveDetector.hh"
#include "G4SDManager.hh" 

#include "G4OpticalSurface.hh"
#include "G4LogicalSkinSurface.hh"
#include "G4MaterialPropertiesTable.hh"

DetectorConstruction::DetectorConstruction()
 : G4VUserDetectorConstruction()
{
}


DetectorConstruction::~DetectorConstruction()
{
}

G4VPhysicalVolume *DetectorConstruction::Construct()
{
    G4bool checkOverlaps = true;

    G4NistManager *nist = G4NistManager::Instance();

    G4Material *worldMat = nist->FindOrBuildMaterial("G4_AIR");

    G4double xWorld = 4. * m;
    G4double yWorld = 4. * m;
    G4double zWorld = 4. * m;

    G4Box *solidWorld = new G4Box("solidWorld", 0.5 * xWorld, 0.5 * yWorld, 0.5 * zWorld);

    G4LogicalVolume *logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicalWorld");

    G4VPhysicalVolume *physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, checkOverlaps);

    G4double radiusInnerPlastic = 0.425*m;
    G4double thicknessPlastic = 0.005*m;
    G4double radiusOuterPlastic = radiusInnerPlastic + thicknessPlastic;
    G4double heightPlastic = 0.6*m;

    G4Material* plasticMat = nist->FindOrBuildMaterial("G4_POLYETHYLENE"); 

    G4Tubs* solidPlasticCylinder = new G4Tubs("solidPlasticCylinder", 
                                              radiusInnerPlastic, 
                                              radiusOuterPlastic, 
                                              heightPlastic/2, 
                                              0.*deg, 360.*deg);

    G4LogicalVolume* logicPlasticCylinder = new G4LogicalVolume(solidPlasticCylinder,
                                                                plasticMat, 
                                                                "logicPlasticCylinder");

    G4VPhysicalVolume* physPlasticCylinder = new G4PVPlacement(0, G4ThreeVector(), logicPlasticCylinder, "physPlasticCylinder", logicWorld, false, 0, checkOverlaps);
    

    G4VisAttributes* plasticVisAtt = new G4VisAttributes(G4Colour(1.0,1.0,1.0)); 
    plasticVisAtt->SetVisibility(true);
    plasticVisAtt->SetForceSolid(false); 
    logicPlasticCylinder->SetVisAttributes(plasticVisAtt);

    G4double heightPlasticCone = 0.26*m;
    G4double thicknessPlasticCone = thicknessPlastic; 

    G4double radiusConeInnerBottom = radiusInnerPlastic; 
    G4double radiusConeOuterBottom = radiusInnerPlastic + thicknessPlasticCone; 
    
    G4double radiusConeInnerTop = (0.45*m) / 2.0;           
    G4double radiusConeOuterTop = radiusConeInnerTop + thicknessPlasticCone; 
    
    G4Cons* solidPlasticCone = new G4Cons("solidPlasticCone",    
                                          radiusConeInnerBottom, 
                                          radiusConeOuterBottom,
                                          radiusConeInnerTop,
                                          radiusConeOuterTop,
                                          heightPlasticCone/2.0,
                                          0.*deg,
                                          360.*deg);

    G4LogicalVolume* logicPlasticCone = new G4LogicalVolume(solidPlasticCone,
                                                            plasticMat, 
                                                            "logicPlasticCone");

    
    G4double zPosCone = (heightPlastic / 2.0) + (heightPlasticCone / 2.0); 

    G4VPhysicalVolume* physPlasticCone = new G4PVPlacement(0, G4ThreeVector(0, 0, zPosCone),
                                                           logicPlasticCone,
                                                           "physPlasticCone",
                                                           logicWorld,
                                                           false,
                                                           0,
                                                           checkOverlaps);
    
    logicPlasticCone->SetVisAttributes(plasticVisAtt);

    G4double radiusInnerPlasticMiniCy = radiusConeInnerTop;
    G4double thicknessPlasticMiniCy = thicknessPlastic;
    G4double radiusOuterPlasticMiniCy = radiusInnerPlasticMiniCy + thicknessPlasticMiniCy;
    G4double heightPlasticMiniCy = 0.13*m;

    G4Tubs* solidPlasticMiniCy = new G4Tubs("solidPlasticCylinder", 
                                              radiusInnerPlasticMiniCy,
                                              radiusOuterPlasticMiniCy,
                                              heightPlasticMiniCy/2,
                                              0.*deg, 360.*deg);

    G4LogicalVolume* logicPlasticMiniCy = new G4LogicalVolume(solidPlasticMiniCy,
                                                                plasticMat,
                                                                "logicPlasticCylinder");
                                    
    G4double zPosMiniCy = zPosCone + heightPlasticCone/2 + (heightPlasticMiniCy / 2.0);

    G4VPhysicalVolume* physPlasticMiniCy = new G4PVPlacement(0, G4ThreeVector(0., 0., zPosMiniCy), logicPlasticMiniCy, "physPlasticMiniCy", logicWorld, false, 0, checkOverlaps);
    
    G4VisAttributes* test2VisAtt = new G4VisAttributes(G4Colour(0.10,0.95,0.2)); 
    test2VisAtt->SetVisibility(true);
    test2VisAtt->SetForceSolid(false);
    logicPlasticMiniCy->SetVisAttributes(plasticVisAtt);



    G4double faceThickness = thicknessPlastic;

    G4Tubs* solidCylinderUpperFace = new G4Tubs("solidCylinderUpperFace",
                                      0.,
                                      radiusOuterPlasticMiniCy, 
                                      0.5*faceThickness,
                                      0.*deg,
                                      360.*deg);
    
    G4LogicalVolume* logicCylinderUpperFace = new G4LogicalVolume(solidCylinderUpperFace,
                                                        plasticMat,  
                                                        "logicCylinderUpperFace");
    
    G4double UpperfacePosZ = zPosMiniCy + heightPlasticMiniCy/2 + 0.5*faceThickness; 
    
    G4VPhysicalVolume* physCylinderUpperFace = new G4PVPlacement(0,
                                                                 G4ThreeVector(0., 0., UpperfacePosZ),
                                                                 logicCylinderUpperFace,
                                                                 "physCylinderUpperFace",
                                                                 logicWorld,
                                                                 false,
                                                                 0,
                                                                 checkOverlaps);
    
    logicCylinderUpperFace->SetVisAttributes(plasticVisAtt);


     G4Tubs* solidCylinderLowerFace = new G4Tubs("solidCylinderLowerFace",
                                       0.,
                                       radiusOuterPlastic,
                                       0.5*faceThickness,
                                       0.*deg,
                                       360.*deg);

     G4LogicalVolume* logicCylinderLowerFace = new G4LogicalVolume(solidCylinderLowerFace,
                                                         plasticMat,  
                                                         "logicCylinderLowerFace");

     G4double LowerfacePosZ = -1.*(0.5*heightPlastic + 0.5*faceThickness); 

     G4VPhysicalVolume* physCylinderLowerFace = new G4PVPlacement(0,
                                                                  G4ThreeVector(0., 0., LowerfacePosZ),
                                                                  logicCylinderLowerFace,
                                                                  "physCylinderLowerFace",
                                                                  logicWorld,
                                                                  false,
                                                                  0,
                                                                  checkOverlaps);

     logicCylinderLowerFace->SetVisAttributes(plasticVisAtt);
    G4double radiusCylinder = radiusInnerPlastic;
    G4double heightCylinder = heightPlastic;

    G4Tubs* solidCylinder = new G4Tubs("solidCylinder",
                                       0.,
                                       radiusCylinder,
                                       0.5*heightCylinder,
                                       0.*deg,
                                       360.*deg);

    G4Material* waterMat = nist->FindOrBuildMaterial("G4_WATER");

    G4MaterialPropertiesTable* waterMPT = new G4MaterialPropertiesTable(); 

    const G4int nEntries = 2;
    G4double photonEnergy[nEntries] = {1.9 * eV, 4.1 * eV};

    G4double rindex[nEntries] = {1.33, 1.33};

    waterMPT->AddProperty("RINDEX", photonEnergy, rindex, nEntries);

    waterMat->SetMaterialPropertiesTable(waterMPT);

    G4LogicalVolume* logicCylinder = new G4LogicalVolume(solidCylinder,
                                                         waterMat,
                                                         "logicCylinder");

    G4VPhysicalVolume* physWaterCylinder = new G4PVPlacement(0,
                                                             G4ThreeVector(),
                                                             logicCylinder,
                                                             "physWaterCylinder",
                                                             logicWorld,
                                                             false,
                                                             0,
                                                             checkOverlaps);
    

     G4VisAttributes* cylinderVisAtt = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 0.5));
     cylinderVisAtt->SetVisibility(true);
     cylinderVisAtt->SetForceSolid(true);
     logicCylinder->SetVisAttributes(cylinderVisAtt);

    G4double heightWaterCone = heightPlasticCone;
    
    G4double radiusWaterConeInnerBottom = 0.0;
    G4double radiusWaterConeOuterBottom = radiusConeInnerBottom;
    
    G4double radiusWaterConeInnerTop = 0.0;
    G4double radiusWaterConeOuterTop = radiusConeInnerTop;

    G4Cons* solidWaterCone = new G4Cons("solidPlasticCone",
                                          radiusWaterConeInnerBottom,
                                          radiusWaterConeOuterBottom,
                                          radiusWaterConeInnerTop,
                                          radiusWaterConeOuterTop,
                                          heightWaterCone/2.0,
                                          0.*deg,
                                          360.*deg);

    G4LogicalVolume* logicWaterCone = new G4LogicalVolume(solidWaterCone,
                                                            waterMat,
                                                            "logicPlasticCone");

    G4VPhysicalVolume* physWaterCone = new G4PVPlacement(0, 
                                                         G4ThreeVector(0, 0, zPosCone),
                                                         logicWaterCone,
                                                         "physWaterCone",
                                                         logicWorld,
                                                         false,
                                                         0,
                                                         checkOverlaps);
    

    logicWaterCone->SetVisAttributes(cylinderVisAtt);

    G4double radiusWaterMiniCy = radiusInnerPlasticMiniCy; 
    G4double heightWaterMiniCy = heightPlasticMiniCy;

    G4Tubs* solidWaterMiniCy = new G4Tubs("solidWaterMiniCy",
                                       0.,
                                       radiusWaterMiniCy,
                                       0.5*heightWaterMiniCy,
                                       0.*deg,
                                       360.*deg);

    G4LogicalVolume* logicWaterMiniCy = new G4LogicalVolume(solidWaterMiniCy,
                                                         waterMat,
                                                         "logicWaterMiniCy");

    G4VPhysicalVolume* physWaterMiniCy = new G4PVPlacement(0,
                                                           G4ThreeVector(0., 0., zPosMiniCy),
                                                           logicWaterMiniCy,
                                                           "physWaterMiniCy",
                                                           logicWorld,
                                                           false,
                                                           0,
                                                           checkOverlaps);

    logicWaterMiniCy->SetVisAttributes(cylinderVisAtt);


    G4OpticalSurface* whitePaintSurface = new G4OpticalSurface("WhitePaintSurface");
    whitePaintSurface->SetType(dielectric_dielectric);
    whitePaintSurface->SetModel(unified); 
    whitePaintSurface->SetFinish(ground);

    G4MaterialPropertiesTable* surfaceMPT = new G4MaterialPropertiesTable();

    const G4int num = 2;
    G4double ephoton[num] = {1.9 * eV, 4.1 * eV};
    G4double reflectivity[num] = {0.98, 0.98};

    surfaceMPT->AddProperty("REFLECTIVITY", ephoton, reflectivity, num);

    G4double specularlobe[num] = {0.0, 0.0};
    G4double specularspike[num] = {0.0, 0.0};
    G4double backscatter[num] = {0.0, 0.0};

    surfaceMPT->AddProperty("SPECULARLOBECONSTANT", ephoton, specularlobe, num);
    surfaceMPT->AddProperty("SPECULARSPIKECONSTANT", ephoton, specularspike, num);
    surfaceMPT->AddProperty("BACKSCATTERCONSTANT", ephoton, backscatter, num);
    
    whitePaintSurface->SetMaterialPropertiesTable(surfaceMPT);

     const G4int nGlass = 2;
     G4double realIndexGlass[nGlass] = {1.50, 1.50};
     G4double imagIndexGlass[nGlass] = {0.0 , 0.0 };

     G4double absLengthGlass[nGlass] = {20.*mm, 20.*mm};

     G4double effGlass[nGlass] = {1.0 , 1.0 };

     G4Material* glassMat = nist->FindOrBuildMaterial("G4_Pyrex_Glass");
     auto glassMPT = new G4MaterialPropertiesTable();

     glassMPT->AddProperty("RINDEX", photonEnergy, realIndexGlass, nGlass);
     glassMPT->AddProperty("IMAGINARYRINDEX", photonEnergy, imagIndexGlass, nGlass);
     glassMPT->AddProperty("ABSLENGTH", photonEnergy, absLengthGlass, nGlass);
     glassMPT->AddProperty("EFFICIENCY", photonEnergy, effGlass,       nGlass);

     glassMat->SetMaterialPropertiesTable(glassMPT);

 
     G4double pmtRadius = 0.101*m;


     G4Sphere* solidPMT = new G4Sphere("solidPMT",
                                       0.,
                                       pmtRadius,
                                       0.*deg, 360.*deg,
                                       90.*deg, 90.*deg);

     G4LogicalVolume* logicPMT = new G4LogicalVolume(solidPMT,
                                                     glassMat,
                                                     "logicPMT");

     G4double pmtPosZ = heightWaterMiniCy/2 ;

     new G4PVPlacement(0,
                       G4ThreeVector(0., 0., pmtPosZ),
                       logicPMT,
                       "physPMT",
                       logicWaterMiniCy,
                       false,
                       0,
                       checkOverlaps);

     G4VisAttributes* pmtVisAtt = new G4VisAttributes(G4Colour(1.0, 0.0, 0.0, 1.0));
     pmtVisAtt->SetForceSolid(true);
     logicPMT->SetVisAttributes(pmtVisAtt);


     G4Sphere* solidLowerPMT = new G4Sphere("solidLowerPMT",
                                       0.,
                                       pmtRadius,
                                       0.*deg, 360.*deg,
                                       0.*deg, 90.*deg);

     G4LogicalVolume* logicLowerPMT = new G4LogicalVolume(solidLowerPMT,
                                                     glassMat,
                                                     "logicLowerPMT");

     G4double pmtLowerPosZ = -0.5*heightCylinder;

     new G4PVPlacement(0,
                       G4ThreeVector(0., 0., pmtLowerPosZ),
                       logicLowerPMT,
                       "physLowerPMT",
                       logicCylinder,
                       false,
                       0,
                       checkOverlaps);

     G4VisAttributes* pmtLowerVisAtt = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0, 1.0));
     pmtLowerVisAtt->SetForceSolid(true);
     logicLowerPMT->SetVisAttributes(pmtLowerVisAtt);

     G4double pmtRadiusprime = 0.102*m;

     G4Sphere* solidPMTprime = new G4Sphere("solidPMTprime",
                                       pmtRadius,
                                       pmtRadiusprime,
                                       0.*deg, 360.*deg,
                                       90.*deg, 90.*deg);

    
     G4LogicalVolume* logicPMTprime = new G4LogicalVolume(solidPMTprime,
                                                     glassMat,
                                                     "logicPMTprime");

     
     new G4PVPlacement(0,
                       G4ThreeVector(0., 0., pmtPosZ),
                       logicPMTprime,
                       "physPMTprime",
                       logicWaterMiniCy,
                       false,
                       0,
                       checkOverlaps);

     G4VisAttributes* pmtVisAttprime = new G4VisAttributes(G4Colour(1.0, 1.0, 0.0, 0.5));
     pmtVisAttprime->SetForceSolid(true);
     logicPMTprime->SetVisAttributes(pmtVisAttprime);

     G4Sphere* solidLowerPMTprime = new G4Sphere("solidLowerPMTprime",
                                       pmtRadius,
                                       pmtRadiusprime,
                                       0.*deg, 360.*deg,
                                       0.*deg, 90.*deg);

    
     G4LogicalVolume* logicLowerPMTprime = new G4LogicalVolume(solidLowerPMTprime,
                                                     glassMat,
                                                     "logicLowerPMTprime");

     
     new G4PVPlacement(0,
                       G4ThreeVector(0., 0., pmtLowerPosZ),
                       logicLowerPMTprime,
                       "physLowerPMTprime",
                       logicCylinder,
                       false,
                       0,
                       checkOverlaps);

     G4VisAttributes* pmtLowerVisAttprime = new G4VisAttributes(G4Colour(0.0, 1.0, 1.5, 0.5));
     pmtLowerVisAttprime->SetForceSolid(true);
     logicLowerPMTprime->SetVisAttributes(pmtLowerVisAttprime);

     new G4LogicalBorderSurface("Paint_Cyl_Water",
                                physWaterCylinder,
                                physPlasticCylinder,
                                whitePaintSurface);

     new G4LogicalBorderSurface("Paint_Cone_Water",
                                physWaterCone,
                                physPlasticCone,
                                whitePaintSurface);

     new G4LogicalBorderSurface("Paint_MiniCy_Water",
                                 physWaterMiniCy,
                                 physPlasticMiniCy,
                                 whitePaintSurface);

     new G4LogicalBorderSurface("Paint_BottomCap_Water",
                                 physWaterCylinder, 
                                 physCylinderLowerFace,
                                 whitePaintSurface);

     new G4LogicalBorderSurface("Paint_TopCap_Water",
                                 physWaterMiniCy,
                                 physCylinderUpperFace,
                                 whitePaintSurface);


     return physWorld;
     }

     void DetectorConstruction::ConstructSDandField()
{
    G4SDManager* SDman = G4SDManager::GetSDMpointer();
    
    auto pmt1_SD = new PMTHit::SensitiveDetector("PMT1_SD", "PMT1_HitsCollection");
    SDman->AddNewDetector(pmt1_SD);
    SetSensitiveDetector("logicPMTprime", pmt1_SD);
    
    auto pmt2_SD = new PMTHit::SensitiveDetector("PMT2_SD", "PMT2_HitsCollection");
    SDman->AddNewDetector(pmt2_SD);
    SetSensitiveDetector("logicLowerPMTprime", pmt2_SD);
}