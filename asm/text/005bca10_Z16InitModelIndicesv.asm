.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern MI_BEACHBALL:byte
extern MI_BEACHTOWEL01:byte
extern MI_BEACHTOWEL04:byte
extern MI_BRIEFCASE:byte
extern MI_CARMINE:byte
extern MI_COLLECTABLE1:byte
extern MI_ESCALATORSTEP:byte
extern MI_ESCALATORSTEP8:byte
extern MI_EXPLODINGBARREL:byte
extern MI_GLASS1:byte
extern MI_GLASS8:byte
extern MI_HORSESHOE:byte
extern MI_HYDRAULICS:byte
extern MI_JELLYFISH:byte
extern MI_JELLYFISH01:byte
extern MI_MONEY:byte
extern MI_NAUTICALMINE:byte
extern MI_OYSTER:byte
extern MI_PARKBENCH:byte
extern MI_PARKINGMETER:byte
extern MI_PHONEBOOTH1:byte
extern MI_PICKUP_ADRENALINE:byte
extern MI_PICKUP_BODYARMOUR:byte
extern MI_PICKUP_BONUS:byte
extern MI_PICKUP_BRIBE:byte
extern MI_PICKUP_CAMERA:byte
extern MI_PICKUP_CLOTHES:byte
extern MI_PICKUP_HEALTH:byte
extern MI_PICKUP_INFO:byte
extern MI_PICKUP_KILLFRENZY:byte
extern MI_PICKUP_PROPERTY:byte
extern MI_PICKUP_PROPERTY_FORSALE:byte
extern MI_PICKUP_REVENUE:byte
extern MI_PICKUP_SAVEGAME:byte
extern MI_ROADBLOCKFUCKEDCAR1:byte
extern MI_ROADBLOCKFUCKEDCAR2:byte
extern MI_ROADWORKBARRIER1:byte
extern MI_STEREO_UPGRADE:byte
extern MI_TELLY:byte
extern MI_TRAFFICLIGHTS:byte
extern MI_TRAFFICLIGHTS_MIAMI:byte
extern MI_TRAFFICLIGHTS_VEGAS:byte
extern MI_TRAFFICLIGHTS_VERTICAL:byte
extern _mi2player:byte
extern _miApRadar101:byte
extern _miBballCol:byte
extern _miBeachtowel02:byte
extern _miBeachtowel03:byte
extern _miBin1:byte
extern _miBlimpDay:byte
extern _miBlimpNight:byte
extern _miBoatcraneleg0:byte
extern _miBollardlight:byte
extern _miBussign1:byte
extern MI_TRAFFICLIGHTS_3:byte
extern MI_TRAFFICLIGHTS_4:byte
extern MI_TRAFFICLIGHTS_5:byte
extern _miDocCraneCab0:byte
extern _miDocCraneCab01:byte
extern _miDocCraneCab02:byte
extern _miDocCraneCab03:byte
extern _miDolphin:byte
extern _miDoublestreetlight1:byte
extern _miDump1:byte
extern _miFireHydrant:byte
extern _miFish1s:byte
extern _miFish1single:byte
extern _miFish2s:byte
extern _miFish2single:byte
extern _miFish3s:byte
extern _miFish3single:byte
extern MI_TRAFFICLIGHTS_GAY:byte
extern _miGunPara:byte
extern _miHotroomfan:byte
extern _miHtlFanRotateDy:byte
extern _miHtlFanRotateNt:byte
extern _miImyBbox:byte
extern _miImySmashWall:byte
extern MI_POOL_CUE_BALL:byte
extern MI_PICKUP_2P_KILLFRENZY:byte
extern _miLODnetopa0:byte
extern _miLamppost1:byte
extern _miLamppost1_1:byte
extern _miLamppost2:byte
extern _miLamppost3:byte
extern _miLittlehaPolice:byte
extern _miLotion:byte
extern _miLoungeTowelUp:byte
extern _miLoungeWoodDn:byte
extern _miLoungeWoodUp:byte
extern _miMallFans:byte
extern _miMlamppost:byte
extern MI_TRAFFICLIGHTS_TWOVERTICAL:byte
extern _miNewsstand1:byte
extern _miNoparkingsign:byte
extern _miOdLightbeam:byte
extern _miParaPack:byte
extern _miParkingmeterG:byte
extern _miPhonesign:byte
extern _miPostbox1:byte
extern _miPunchbagnu:byte
extern _miRcbomb:byte
extern _miRoadworkbarrier:byte
extern _miSandcastle1:byte
extern _miSandcastle2:byte
extern _miShark:byte
extern _miStreetlamp1:byte
extern _miStreetlamp2:byte
extern _miSubmarine:byte
extern _miTelgrphpole02:byte
extern _miTrafficcone:byte
extern _miTrafficlight1_0:byte
extern _miTurtle:byte
extern _miWastebin:byte
extern _miYtMainBody:byte
extern _miYtMainBody2:byte
public _Z16InitModelIndicesv
.text segment byte public use32 'CODE'
_Z16InitModelIndicesv:
mov eax, 0FFFFh
mov word ptr ds:[MI_TRAFFICLIGHTS], ax
mov word ptr ds:[MI_TRAFFICLIGHTS_VERTICAL], ax
mov word ptr ds:[MI_TRAFFICLIGHTS_MIAMI], ax
mov word ptr ds:[MI_TRAFFICLIGHTS_VEGAS], ax
mov word ptr ds:[MI_TRAFFICLIGHTS_TWOVERTICAL], ax
mov word ptr ds:[_miLamppost1], ax
mov word ptr ds:[_miLamppost2], ax
mov word ptr ds:[_miLamppost3], ax
mov word ptr ds:[_miDoublestreetlight1], ax
mov word ptr ds:[_miStreetlamp1], ax
mov word ptr ds:[_miStreetlamp2], ax
mov word ptr ds:[_miDocCraneCab0], ax
mov word ptr ds:[_miDocCraneCab01], ax
mov word ptr ds:[_miDocCraneCab02], ax
mov word ptr ds:[_miDocCraneCab03], ax
mov word ptr ds:[_miBoatcraneleg0], ax
mov word ptr ds:[_miLODnetopa0], ax
mov word ptr ds:[MI_PARKINGMETER], ax
mov word ptr ds:[_miParkingmeterG], ax
mov word ptr ds:[_miMallFans], ax
mov word ptr ds:[_miHtlFanRotateNt], ax
mov word ptr ds:[_miHtlFanRotateDy], ax
mov word ptr ds:[_miHotroomfan], ax
mov word ptr ds:[MI_PHONEBOOTH1], ax
mov word ptr ds:[_miWastebin], ax
mov word ptr ds:[_miBin1], ax
mov word ptr ds:[_miPostbox1], ax
mov word ptr ds:[_miNewsstand1], ax
mov word ptr ds:[_miTrafficcone], ax
mov word ptr ds:[_miDump1], ax
mov word ptr ds:[MI_ROADWORKBARRIER1], ax
mov word ptr ds:[MI_ROADBLOCKFUCKEDCAR1], ax
mov word ptr ds:[MI_ROADBLOCKFUCKEDCAR2], ax
mov word ptr ds:[_miBussign1], ax
mov word ptr ds:[_miNoparkingsign], ax
mov word ptr ds:[_miPhonesign], ax
mov word ptr ds:[_miFireHydrant], ax
mov word ptr ds:[MI_COLLECTABLE1], ax
mov word ptr ds:[MI_MONEY], ax
mov word ptr ds:[MI_CARMINE], ax
mov word ptr ds:[MI_NAUTICALMINE], ax
mov word ptr ds:[MI_TELLY], ax
mov word ptr ds:[MI_BRIEFCASE], ax
mov word ptr ds:[MI_GLASS1], ax
mov word ptr ds:[MI_GLASS8], ax
mov word ptr ds:[MI_EXPLODINGBARREL], ax
mov word ptr ds:[MI_PICKUP_ADRENALINE], ax
mov word ptr ds:[MI_PICKUP_BODYARMOUR], ax
mov word ptr ds:[MI_PICKUP_INFO], ax
mov word ptr ds:[MI_PICKUP_HEALTH], ax
mov word ptr ds:[MI_PICKUP_PROPERTY], ax
mov word ptr ds:[MI_PICKUP_PROPERTY_FORSALE], ax
mov word ptr ds:[MI_PICKUP_BONUS], ax
mov word ptr ds:[MI_PICKUP_BRIBE], ax
mov word ptr ds:[MI_PICKUP_KILLFRENZY], ax
mov word ptr ds:[MI_PICKUP_CAMERA], ax
mov word ptr ds:[_miGunPara], ax
mov word ptr ds:[MI_PICKUP_REVENUE], ax
mov word ptr ds:[MI_PICKUP_SAVEGAME], ax
mov word ptr ds:[MI_PICKUP_CLOTHES], ax
mov word ptr ds:[MI_PICKUP_2P_KILLFRENZY], ax
mov word ptr ds:[_mi2player], ax
mov word ptr ds:[_miBollardlight], ax
mov word ptr ds:[_miParaPack], ax
mov word ptr ds:[MI_OYSTER], ax
mov word ptr ds:[MI_HORSESHOE], ax
mov word ptr ds:[_miLamppost1_1], ax
mov word ptr ds:[_miMlamppost], ax
mov word ptr ds:[_miRoadworkbarrier], ax
mov word ptr ds:[_miLittlehaPolice], ax
mov word ptr ds:[_miTelgrphpole02], ax
mov word ptr ds:[_miTrafficlight1_0], ax
mov word ptr ds:[MI_PARKBENCH], ax
mov word ptr ds:[_miOdLightbeam], ax
mov word ptr ds:[_miApRadar101], ax
mov word ptr ds:[_miRcbomb], ax
mov word ptr ds:[MI_BEACHBALL], ax
mov word ptr ds:[_miSandcastle1], ax
mov word ptr ds:[_miSandcastle2], ax
mov word ptr ds:[MI_JELLYFISH], ax
mov word ptr ds:[MI_JELLYFISH01], ax
mov word ptr ds:[_miFish1single], ax
mov word ptr ds:[_miFish1s], ax
mov word ptr ds:[_miFish2single], ax
mov word ptr ds:[_miFish2s], ax
mov word ptr ds:[_miFish3single], ax
mov word ptr ds:[_miFish3s], ax
mov word ptr ds:[_miTurtle], ax
mov word ptr ds:[_miDolphin], ax
mov word ptr ds:[_miShark], ax
mov word ptr ds:[_miSubmarine], ax
mov word ptr ds:[MI_ESCALATORSTEP], ax
mov word ptr ds:[MI_ESCALATORSTEP8], ax
mov word ptr ds:[_miLoungeWoodUp], ax
mov word ptr ds:[_miLoungeTowelUp], ax
mov word ptr ds:[_miLoungeWoodDn], ax
mov word ptr ds:[_miLotion], ax
mov word ptr ds:[MI_BEACHTOWEL01], ax
mov word ptr ds:[_miBeachtowel02], ax
mov word ptr ds:[_miBeachtowel03], ax
mov word ptr ds:[MI_BEACHTOWEL04], ax
mov word ptr ds:[_miBlimpNight], ax
mov word ptr ds:[_miBlimpDay], ax
mov word ptr ds:[_miYtMainBody], ax
mov word ptr ds:[_miYtMainBody2], ax
mov word ptr ds:[MI_TRAFFICLIGHTS_3], ax
mov word ptr ds:[MI_TRAFFICLIGHTS_4], ax
mov word ptr ds:[MI_TRAFFICLIGHTS_5], ax
mov word ptr ds:[MI_TRAFFICLIGHTS_GAY], ax
mov word ptr ds:[_miImySmashWall], ax
mov word ptr ds:[MI_HYDRAULICS], ax
mov word ptr ds:[MI_STEREO_UPGRADE], ax
mov word ptr ds:[_miBballCol], ax
mov word ptr ds:[MI_POOL_CUE_BALL], ax
mov word ptr ds:[_miPunchbagnu], ax
mov word ptr ds:[_miImyBbox], ax
ret
db 090h,090h
.text ends
end
