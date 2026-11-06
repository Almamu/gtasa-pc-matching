.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern GetBoatAtomicObjectCB:near
extern TheCamera:byte
extern _Z13RpAtomicCloneP8RpAtomic:near
extern _Z13RwFrameCreatev:near
extern _Z13RwFrameGetLTMP7RwFrame:near
extern _Z16RpAtomicSetFrameP8RpAtomicP7RwFrame:near
extern _Z20RwFrameForAllObjectsP7RwFramePFP8RwObjectS2_PvES3_:near
extern _ZN10CExplosion12AddExplosionEP7CEntityS1_14eExplosionType7CVectorjhfh:near
extern _ZN18CVisibilityPlugins23SetAtomicRenderCallbackEP8RpAtomicPFS1_S1_E:near
extern _ZN18CVisibilityPlugins25SetClumpForAllAtomicsFlagEP7RpClumpi:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CCamera8CamShakeEffff:near
extern _ZN7CDarkel26RegisterCarBlownUpByPlayerEP8CVehiclei:near
extern _ZN7CEntity16AttachToRwObjectEP8RwObjectb:near
extern _ZN7CObject12RefModelInfoEi:near
extern _ZN7CObject14nNoTempObjectsE:byte
extern _ZN7CObjectC2Ev:near
extern _ZN7CObjectnwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CVehicle17KillPedsInVehicleEv:near
extern _ZN8CVehicle22ChangeLawEnforcerStateEh:near
extern _eh_handler_6f21b0:near
extern _vectorOpPlus:near
extern fZero:byte
extern unk_859020:byte
public _ZN5CBoat9BlowUpCarEP7CEntityh
public loc_6f222d
public loc_6f2236
public loc_6f223b
public loc_6f223e
public loc_6f2290
public loc_6f2293
public loc_6f2321
public loc_6f2323
public loc_6f2443
public loc_6f2446
public loc_6f248d
public loc_6f2499
public loc_6f249c
public loc_6f24e1
public loc_6f2531
.text segment byte public use32 'CODE'
_ZN5CBoat9BlowUpCarEP7CEntityh:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_6f21b0
push eax
mov dword ptr fs:[0], esp
sub esp, 018h
push ebx
push ebp
mov ebx, ecx
test byte ptr [ebx + 042Ah], 020h
push esi
push edi
je near ptr loc_6f2531
fld dword ptr [ebx + 04Ch]
mov al, byte ptr [ebx + 036h]
mov ebp, dword ptr [ebx + 040h]
fadd dword ptr ds:[unk_859020]
mov ecx, dword ptr [ebx + 018h]
and al, 7
or al, 028h
fstp dword ptr [ebx + 04Ch]
push 04000h
or ebp, 020000000h
push ecx
mov byte ptr [ebx + 036h], al
mov dword ptr [ebx + 040h], ebp
call near ptr _ZN18CVisibilityPlugins25SetClumpForAllAtomicsFlagEP7RpClumpi
mov eax, dword ptr [ebx + 014h]
xor esi, esi
add esp, 8
cmp eax, esi
mov dword ptr [ebx + 04C0h], esi
mov word ptr [ebx + 04DEh], si
lea edx, [eax + 030h]
jne short loc_6f2236
lea edx, [ebx + 4]
lea ecx, [ebx + 4]
loc_6f222d:
cmp eax, esi
je short loc_6f223b
add eax, 030h
jmp short loc_6f223e
loc_6f2236:
lea ecx, [eax + 030h]
jmp short loc_6f222d
loc_6f223b:
lea eax, [ebx + 4]
loc_6f223e:
mov edx, dword ptr [edx + 8]
mov ecx, dword ptr [ecx + 4]
push edx
mov edx, dword ptr [eax]
push ecx
push edx
push 03ECCCCCDh
mov ecx, offset TheCamera
call near ptr _ZN7CCamera8CamShakeEffff
mov ecx, ebx
call near ptr _ZN8CVehicle17KillPedsInVehicleEv
mov cl, byte ptr [ebx + 04A8h]
mov al, byte ptr [ebx + 0428h]
and cl, 0E7h
mov byte ptr [ebx + 04A8h], cl
and al, 0AFh
push esi
mov ecx, ebx
mov byte ptr [ebx + 0428h], al
call near ptr _ZN8CVehicle22ChangeLawEnforcerStateEh
mov eax, dword ptr [ebx + 014h]
cmp eax, esi
je short loc_6f2290
add eax, 030h
jmp short loc_6f2293
loc_6f2290:
lea eax, [ebx + 4]
loc_6f2293:
mov ecx, dword ptr [esp + 03Ch]
push ecx
mov ecx, dword ptr [eax]
push 0BF800000h
push 1
push esi
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 054h]
push 6
push ecx
push ebx
mov dword ptr [edx + 8], eax
call near ptr _ZN10CExplosion12AddExplosionEP7CEntityS1_14eExplosionType7CVectorjhfh
push esi
push ebx
call near ptr _ZN7CDarkel26RegisterCarBlownUpByPlayerEP8CVehiclei
mov eax, dword ptr [ebx + 05B4h]
add esp, 030h
cmp eax, esi
je near ptr loc_6f2531
lea edx, [esp + 03Ch]
push edx
push offset GetBoatAtomicObjectCB
push eax
mov dword ptr [esp + 048h], esi
call near ptr _Z20RwFrameForAllObjectsP7RwFramePFP8RwObjectS2_PvES3_
mov eax, dword ptr [esp + 048h]
add esp, 0Ch
cmp eax, esi
je near ptr loc_6f2531
push 017Ch
call near ptr _ZN7CObjectnwEj
add esp, 4
mov dword ptr [esp + 038h], eax
cmp eax, esi
mov dword ptr [esp + 030h], esi
je short loc_6f2321
mov ecx, eax
call near ptr _ZN7CObjectC2Ev
mov ebp, eax
jmp short loc_6f2323
loc_6f2321:
xor ebp, ebp
loc_6f2323:
cmp ebp, esi
mov dword ptr [esp + 030h], 0FFFFFFFFh
je near ptr loc_6f2531
mov eax, dword ptr [ebp]
push 017Bh
mov ecx, ebp
call dword ptr [eax + 018h]
movsx ecx, word ptr [ebx + 022h]
push ecx
mov ecx, ebp
call near ptr _ZN7CObject12RefModelInfoEi
mov edx, dword ptr [ebx + 05B4h]
push edx
call near ptr _Z13RwFrameGetLTMP7RwFrame
mov esi, eax
call near ptr _Z13RwFrameCreatev
mov edi, eax
mov eax, dword ptr [esp + 040h]
push eax
mov dword ptr [esp + 040h], edi
call near ptr _Z13RpAtomicCloneP8RpAtomic
mov dword ptr [esp + 044h], eax
add edi, 010h
mov ecx, 010h
rep movsd
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 044h]
push ecx
push edx
call near ptr _Z16RpAtomicSetFrameP8RpAtomicP7RwFrame
mov eax, dword ptr [esp + 04Ch]
xor esi, esi
push esi
push eax
call near ptr _ZN18CVisibilityPlugins23SetAtomicRenderCallbackEP8RpAtomicPFS1_S1_E
mov ecx, dword ptr [esp + 054h]
add esp, 018h
push 1
push ecx
mov ecx, ebp
call near ptr _ZN7CEntity16AttachToRwObjectEP8RwObjectb
or dword ptr [ebp + 01Ch], 080000h
mov dword ptr [ebp + 08Ch], 041200000h
mov dword ptr [ebp + 090h], 041C80000h
mov dword ptr [ebp + 098h], 03F7D70A4h
mov dword ptr [ebp + 09Ch], 03DCCCCCDh
mov dword ptr [ebp + 0A0h], 03DDA740Fh
inc word ptr ds:[_ZN7CObject14nNoTempObjectsE]
mov edx, dword ptr [ebp]
push esi
mov ecx, ebp
mov byte ptr [ebp + 013Ch], 3
call dword ptr [edx + 010h]
and dword ptr [ebp + 0140h], 0FFFFFFFEh
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 04E20h
mov dword ptr [ebp + 0150h], eax
lea ecx, [ebx + 044h]
mov eax, dword ptr [ecx]
lea edx, [ebp + 044h]
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov dword ptr [edx + 4], eax
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 8], ecx
mov edx, dword ptr [ebx + 014h]
fld dword ptr [edx + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6f2443
mov dword ptr [ebp + 04Ch], 03E99999Ah
jmp short loc_6f2446
loc_6f2443:
mov dword ptr [ebp + 04Ch], esi
loc_6f2446:
fld dword ptr [ebx + 050h]
lea eax, [ebp + 050h]
db 0DCh,0C0h ; fadd st(0), st(0)
mov ecx, eax
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
fld dword ptr [ebx + 054h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 020h]
fld dword ptr [ebx + 058h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 020h]
db 0DCh,0C0h ; fadd st(0), st(0)
mov dword ptr [ecx + 4], edx
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
mov dword ptr [ecx + 8], edx
mov dword ptr [eax], 03F000000h
mov eax, dword ptr [ebx + 014h]
cmp eax, esi
lea ecx, [eax + 030h]
jne short loc_6f248d
lea ecx, [ebx + 4]
loc_6f248d:
mov eax, dword ptr [ebp + 014h]
cmp eax, esi
je short loc_6f2499
add eax, 030h
jmp short loc_6f249c
loc_6f2499:
lea eax, [ebp + 4]
loc_6f249c:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 010h]
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [ebx + 014h]
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6f24e1
add ecx, 020h
push ecx
lea ecx, [esp + 014h]
call near ptr _vectorOpPlus
loc_6f24e1:
fld dword ptr [esp + 018h]
mov eax, dword ptr [ebp + 014h]
fld dword ptr [esp + 014h]
push ebp
fld dword ptr [esp + 014h]
fadd dword ptr [eax + 030h]
fstp dword ptr [eax + 030h]
fadd dword ptr [eax + 034h]
fstp dword ptr [eax + 034h]
fadd dword ptr [eax + 038h]
fstp dword ptr [eax + 038h]
call near ptr _ZN6CWorld3AddEP7CEntity
mov ecx, dword ptr [ebx + 05B4h]
lea eax, [esp + 040h]
push eax
push offset GetBoatAtomicObjectCB
push ecx
mov dword ptr [esp + 04Ch], esi
call near ptr _Z20RwFrameForAllObjectsP7RwFramePFP8RwObjectS2_PvES3_
mov eax, dword ptr [esp + 04Ch]
add esp, 010h
cmp eax, esi
je short loc_6f2531
mov byte ptr [eax + 2], 0
loc_6f2531:
mov ecx, dword ptr [esp + 028h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 024h
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
