.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z13RwTextureReadPKcS0_:near
extern _ZN9CTxdStore11FindTxdSlotEPKc:near
extern _ZN9CTxdStore13PopCurrentTxdEv:near
extern _ZN9CTxdStore13SetCurrentTxdEiPKc:near
extern _ZN9CTxdStore14PushCurrentTxdEv:near
extern gpHandManTex:byte
extern _texShadBike:byte
extern gpShadowExplosionTex:byte
extern _texShadHeli:byte
extern _texShadPed:byte
extern _texShadRCBaron:byte
extern gpCrackedGlassTex:byte
extern aBloodpool_64:byte
extern aHandman:byte
extern aHeadlight:byte
extern aHeadlight1:byte
extern aLamp_shad_64:byte
extern aParticle:byte
extern aShad_bike:byte
extern aShad_car:byte
extern aShad_exp:byte
extern aShad_heli:byte
extern aShad_ped:byte
extern aShad_rcbaron:byte
extern aWincrack_32:byte
extern gpBloodPoolTex:byte
extern gpPostShadowTex:byte
extern gpShadowCarTex:byte
extern gpShadowHeadLightsTex:byte
extern gpShadowHeadLightsTex2:byte
extern unk_c403a8:byte
extern unk_c403aa:byte
extern unk_c403ac:byte
extern unk_c403ae:byte
extern unk_c403b0:byte
extern unk_c403b2:byte
extern unk_c403b4:byte
extern unk_c403b6:byte
extern unk_c403b8:byte
extern unk_c403ba:byte
extern unk_c403bc:byte
extern unk_c403be:byte
extern unk_c403c0:byte
extern unk_c403c2:byte
extern unk_c403c4:byte
extern unk_c403c6:byte
extern unk_c403c8:byte
extern unk_c403ca:byte
extern unk_c403cc:byte
extern unk_c403ce:byte
extern unk_c403d0:byte
extern unk_c403d2:byte
extern unk_c403d4:byte
extern unk_c403d6:byte
extern unk_c403d8:byte
extern unk_c40df0:byte
extern unk_c40e44:byte
extern unk_c4a01c:byte
extern unk_c4a034:byte
extern unk_c4ac34:byte
extern unk_c4ac62:byte
extern unk_c4b6e2:byte
public _ZN8CShadows4InitEv
public loc_706e80
public loc_706ea0
public loc_706ec0
.text segment byte public use32 'CODE'
_ZN8CShadows4InitEv:
push ebx
call near ptr _ZN9CTxdStore14PushCurrentTxdEv
push offset aParticle
call near ptr _ZN9CTxdStore11FindTxdSlotEPKc
push eax
call near ptr _ZN9CTxdStore13SetCurrentTxdEiPKc
xor ebx, ebx
push ebx
push offset aShad_car
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aShad_ped
mov dword ptr ds:[gpShadowCarTex], eax
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aShad_heli
mov dword ptr ds:[_texShadPed], eax
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aShad_bike
mov dword ptr ds:[_texShadHeli], eax
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aShad_rcbaron
mov dword ptr ds:[_texShadBike], eax
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aShad_exp
mov dword ptr ds:[_texShadRCBaron], eax
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aHeadlight
mov dword ptr ds:[gpShadowExplosionTex], eax
call near ptr _Z13RwTextureReadPKcS0_
add esp, 040h
push ebx
push offset aHeadlight1
mov dword ptr ds:[gpShadowHeadLightsTex], eax
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aBloodpool_64
mov dword ptr ds:[gpShadowHeadLightsTex2], eax
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aHandman
mov dword ptr ds:[gpBloodPoolTex], eax
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aWincrack_32
mov dword ptr ds:[gpHandManTex], eax
call near ptr _Z13RwTextureReadPKcS0_
push ebx
push offset aLamp_shad_64
mov dword ptr ds:[gpCrackedGlassTex], eax
call near ptr _Z13RwTextureReadPKcS0_
add esp, 028h
mov dword ptr ds:[gpPostShadowTex], eax
call near ptr _ZN9CTxdStore13PopCurrentTxdEv
mov eax, 2
mov ecx, 3
mov word ptr ds:[unk_c403aa], ax
mov word ptr ds:[unk_c403b0], cx
mov word ptr ds:[unk_c403b2], ax
mov eax, 4
mov word ptr ds:[unk_c403b8], cx
mov ecx, 5
mov word ptr ds:[unk_c403b6], ax
mov word ptr ds:[unk_c403bc], cx
mov word ptr ds:[unk_c403be], ax
mov word ptr ds:[unk_c403c4], cx
mov eax, 6
mov ecx, 7
mov word ptr ds:[unk_c403a8], bx
mov word ptr ds:[unk_c403ac], 1
mov word ptr ds:[unk_c403ae], bx
mov word ptr ds:[unk_c403b4], bx
mov word ptr ds:[unk_c403ba], bx
mov word ptr ds:[unk_c403c0], bx
mov word ptr ds:[unk_c403c2], ax
mov word ptr ds:[unk_c403c6], bx
mov word ptr ds:[unk_c403c8], cx
mov word ptr ds:[unk_c403ca], ax
mov eax, 8
mov word ptr ds:[unk_c403ce], ax
mov word ptr ds:[unk_c403d6], ax
mov word ptr ds:[unk_c403cc], bx
mov word ptr ds:[unk_c403d0], cx
mov word ptr ds:[unk_c403d2], bx
mov word ptr ds:[unk_c403d4], 9
mov eax, offset unk_c4a034
nop
loc_706e80:
mov dword ptr [eax - 4], ebx
mov dword ptr [eax], ebx
add eax, 040h
cmp eax, offset unk_c4ac34
jl short loc_706e80
mov dword ptr ds:[unk_c403d8], offset unk_c40df0
mov eax, offset unk_c40e44
mov edi, edi
loc_706ea0:
lea ecx, [eax + 014h]
mov dword ptr [eax], ecx
add eax, 068h
cmp eax, offset unk_c4a01c
jl short loc_706ea0
mov dword ptr ds:[unk_c4a01c], ebx
mov eax, offset unk_c4ac62
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_706ec0:
mov byte ptr [eax], bl
add eax, 038h
cmp eax, offset unk_c4b6e2
jl short loc_706ec0
pop ebx
ret
db 090h,090h
.text ends
end
