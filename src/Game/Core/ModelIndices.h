#pragma once

#include "dma.h"

extern UInt16 MI_HARVESTERBODYPART1;
extern UInt16 MI_HARVESTERBODYPART2;
extern UInt16 MI_HARVESTERBODYPART3;
extern UInt16 MI_HARVESTERBODYPART4;
extern UInt16 MI_MONEY;
extern UInt16 MI_NITRO_BOTTLE_SMALL;
extern UInt16 MI_NITRO_BOTTLE_LARGE;
extern UInt16 MI_NITRO_BOTTLE_DOUBLE;
extern UInt16 MI_HYDRAULICS;
extern UInt16 MI_STEREO_UPGRADE;
extern UInt16 MI_OFFROAD_WHEEL;
extern UInt16 MI_PICKUP_ADRENALINE;
extern UInt16 MI_JELLYFISH;
extern UInt16 MI_JELLYFISH01;
extern UInt16 MI_COLLECTABLE1;
extern UInt16 MI_CARMINE;
extern UInt16 MI_NAUTICALMINE;
extern UInt16 MI_BRIEFCASE;
extern UInt16 MI_BEACHBALL;
extern UInt16 MI_BUOY;
extern UInt16 MI_ROADWORKBARRIER1;
extern UInt16 MI_ROADBLOCKFUCKEDCAR1;
extern UInt16 MI_ROADBLOCKFUCKEDCAR2;
extern UInt16 MI_BEACHBALL;
extern UInt16 MI_BEACHTOWEL01;
extern UInt16 MI_BEACHTOWEL04;
extern UInt16 MI_SAMSITE;
extern UInt16 MI_SAMSITE2;
extern UInt16 MI_TRAINCROSSING;
// Android calls these MI_FIRE_HYDRANT, MI_MLAMPPOST, MI_SINGLESTREETLIGHTS1 to 3, MI_DOUBLESTREETLIGHTS, MI_TRAINCROSSING1, MI_MAGNOCRANE,
// MI_CRANETROLLEY and MI_QUARRYCRANE_ARM: these are the binary's names for them
extern UInt16 miFireHydrant;
extern UInt16 MI_PARKINGMETER;
extern UInt16 miParkingmeterG;  // Android's MI_PARKINGMETER2
extern UInt16 miMagnocrane5SFS;
extern UInt16 miBonyrdwindsock;
extern UInt16 miMlamppost;
extern UInt16 miLamppost1;
extern UInt16 miLamppost2;
extern UInt16 miLamppost3;
extern UInt16 miDoublestreetlight1;
extern UInt16 miTraincross1;
extern UInt16 miMagnoCrane03;
extern UInt16 miTwrCraneM02;
extern UInt16 miQuarryCranearm;
extern UInt16 MI_TRAFFICLIGHTS;
extern UInt16 MI_ESCALATORSTEP;
extern UInt16 MI_ESCALATORSTEP8;
extern UInt16 MI_TRAFFICLIGHTS_VERTICAL;
extern UInt16 MI_TRAFFICLIGHTS_MIAMI;
extern UInt16 MI_TRAFFICLIGHTS_VEGAS;
extern UInt16 MI_TRAFFICLIGHTS_TWOVERTICAL;
extern UInt16 MI_TRAFFICLIGHTS_3;
extern UInt16 MI_TRAFFICLIGHTS_4;
extern UInt16 MI_TRAFFICLIGHTS_5;
extern UInt16 MI_TRAFFICLIGHTS_GAY;
extern UInt16 MI_PHONEBOOTH1;
extern UInt16 MI_FLARE;
extern UInt16 MI_OBJECTFORMAGNOCRANE1;
extern UInt16 MI_OBJECTFORMAGNOCRANE2;
extern UInt16 MI_OBJECTFORMAGNOCRANE3;
extern UInt16 MI_OBJECTFORMAGNOCRANE4;
extern UInt16 MI_OBJECTFORMAGNOCRANE5;
extern UInt16 MI_OBJECTFORBUILDINGSITECRANE1;
extern UInt16 MI_CRANE_HARNESS;
extern UInt16 MI_CRANE_MAGNET;
extern UInt16 MI_QUARY_ROCK1;
extern UInt16 MI_QUARY_ROCK2;
extern UInt16 MI_QUARY_ROCK3;
extern UInt16 MI_DEAD_TIED_COP;
extern UInt16 MI_WRECKING_BALL;
extern UInt16 MI_WONG_DISH;
extern UInt16 MI_KMB_ROCK;
extern UInt16 MI_KMB_PLANK;
extern UInt16 MI_KMB_BOMB;
extern UInt16 MI_MINI_MAGNET;
extern UInt16 MI_PARKBENCH;
// Android calls these MI_WASTEBIN, MI_BIN, MI_POSTBOX1, MI_NEWSSTAND, MI_TRAFFICCONE, MI_DUMP1, MI_BUSSIGN1,
// MI_NOPARKINGSIGN1, MI_PHONESIGN, MI_BOLLARDLIGHT, MI_PARKTABLE, MI_TELPOLE02, MI_BARRIER1, MI_STREETLAMP1 and
// MI_STREETLAMP2 (CWorld::RepositionOneObject tests them in Android's order): these are the binary's
// names for them
extern UInt16 miWastebin;
extern UInt16 miBin1;
extern UInt16 miPostbox1;
extern UInt16 miNewsstand1;
extern UInt16 miTrafficcone;
extern UInt16 miDump1;
extern UInt16 miBussign1;
extern UInt16 miNoparkingsign;
extern UInt16 miPhonesign;
extern UInt16 miBollardlight;
extern UInt16 miParktable1;
extern UInt16 miTelgrphpole02;
extern UInt16 miRoadworkbarrier;
extern UInt16 miStreetlamp1;
extern UInt16 miStreetlamp2;

void TestModelIndices();
