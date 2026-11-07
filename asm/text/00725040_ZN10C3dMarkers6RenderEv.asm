.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern TheCamera:byte
extern _Z14RwFrameDestroyP7RwFrame:near
extern _Z15RpAtomicDestroyP8RpAtomic:near
extern _Z17SetAmbientColoursP10RwRGBAReal:near
extern _Z19ActivateDirectionalv:near
extern _Z21SetDirectionalColoursP10RwRGBAReal:near
extern _ZN10C3dMarkers16NumActiveMarkersE:byte
extern _ZN10C3dMarkers17IgnoreRenderLimitE:byte
extern _ZN10C3dMarkers17User3dMarkersDrawEv:near
extern _ZN9C3dMarker6RenderEv:near
extern color:byte
extern fTrainPlaneLODDistance:byte
extern sub_7211f0:near
extern unk_b6fa74:byte
extern unk_c7dd88:byte
extern unk_c7f188:byte
extern unk_c80434:byte
public _ZN10C3dMarkers6RenderEv
public loc_725071
public loc_725095
public loc_7250b6
public loc_7250c9
public loc_7250f7
.text segment byte public use32 'CODE'
_ZN10C3dMarkers6RenderEv:
push ebx
push esi
xor ebx, ebx
push edi
mov dword ptr ds:[_ZN10C3dMarkers16NumActiveMarkersE], ebx
call near ptr _Z19ActivateDirectionalv
push offset color
call near ptr _Z17SetAmbientColoursP10RwRGBAReal
push offset unk_c80434
call near ptr _Z21SetDirectionalColoursP10RwRGBAReal
add esp, 8
call near ptr _ZN10C3dMarkers17User3dMarkersDrawEv
mov esi, offset unk_c7dd88
loc_725071:
cmp byte ptr [esi + 023h], bl
je short loc_7250c9
fld dword ptr [esi + 044h]
fcomp dword ptr ds:[fTrainPlaneLODDistance]
fnstsw ax
test ah, 5
jnp short loc_725095
cmp byte ptr ds:[_ZN10C3dMarkers17IgnoreRenderLimitE], bl
jne short loc_725095
cmp word ptr [esi + 020h], 4
jne short loc_7250b6
loc_725095:
push offset unk_b6fa74
push 040000000h
push esi
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
je short loc_7250b6
lea ecx, [esi - 030h]
call near ptr _ZN9C3dMarker6RenderEv
loc_7250b6:
mov eax, dword ptr ds:[_ZN10C3dMarkers16NumActiveMarkersE]
inc eax
mov byte ptr [esi + 022h], bl
mov byte ptr [esi + 023h], bl
mov dword ptr ds:[_ZN10C3dMarkers16NumActiveMarkersE], eax
jmp short loc_7250f7
loc_7250c9:
mov eax, dword ptr [esi + 018h]
cmp eax, ebx
je short loc_7250f7
mov dword ptr [esi + 024h], ebx
mov dword ptr [esi + 030h], ebx
mov byte ptr [esi + 022h], bl
mov byte ptr [esi + 023h], bl
mov word ptr [esi + 020h], 0101h
mov edi, dword ptr [eax + 4]
push eax
call near ptr _Z15RpAtomicDestroyP8RpAtomic
push edi
call near ptr _Z14RwFrameDestroyP7RwFrame
add esp, 8
mov dword ptr [esi + 018h], ebx
loc_7250f7:
add esi, 0A0h
cmp esi, offset unk_c7f188
jl near ptr loc_725071
pop edi
pop esi
pop ebx
jmp near ptr sub_7211f0
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
