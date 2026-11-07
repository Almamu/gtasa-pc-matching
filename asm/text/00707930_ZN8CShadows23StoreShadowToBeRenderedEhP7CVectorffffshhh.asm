.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb:near
extern gpShadowExplosionTex:byte
extern _texShadHeli:byte
extern _texShadPed:byte
extern gpBloodPoolTex:byte
extern gpShadowCarTex:byte
extern gpShadowHeadLightsTex:byte
public _ZN8CShadows23StoreShadowToBeRenderedEhP7CVectorffffshhh
public loc_707945
public loc_707993
public loc_7079e2
public loc_707a31
public loc_707a7f
public loc_707ace
public loc_707b1c
public loc_707b20
.text segment byte public use32 'CODE'
_ZN8CShadows23StoreShadowToBeRenderedEhP7CVectorffffshhh:
movzx eax, byte ptr [esp + 4]
cmp eax, 6
db 0Fh,087h,0DEh,01h,00h,00h ; ja 0x707b1c
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x707b20]
dd offset loc_707b20
loc_707945:
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 020h]
push 0
push 0
push 03F800000h
push 0
push 041700000h
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr ds:[gpShadowCarTex]
push ecx
push edx
push eax
push 1
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
ret
loc_707993:
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 020h]
push 0
push 0
push 03F800000h
push 0
push 041700000h
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr ds:[_texShadPed]
push edx
push eax
push ecx
push 1
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
ret
loc_7079e2:
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 020h]
push 0
push 0
push 03F800000h
push 0
push 041700000h
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr ds:[gpShadowExplosionTex]
push eax
push ecx
push edx
push 2
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
ret
loc_707a31:
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 020h]
push 0
push 0
push 03F800000h
push 0
push 041700000h
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr ds:[_texShadHeli]
push ecx
push edx
push eax
push 1
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
ret
loc_707a7f:
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 020h]
push 0
push 0
push 03F800000h
push 0
push 041700000h
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr ds:[gpShadowHeadLightsTex]
push edx
push eax
push ecx
push 2
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
ret
loc_707ace:
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 020h]
push 0
push 0
push 03F800000h
push 0
push 041700000h
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 034h]
push edx
mov edx, dword ptr ds:[gpBloodPoolTex]
push eax
push ecx
push edx
push 1
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
loc_707b1c:
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_707b20:
dd offset loc_707b1c
dd offset loc_707945
dd offset loc_707993
dd offset loc_7079e2
dd offset loc_707a31
dd offset loc_707a7f
dd offset loc_707ace
nop
nop
nop
nop
.text ends
end
