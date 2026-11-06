.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern pDirect:byte
extern unk_c02cb0:byte
extern unk_c02cb4:byte
extern unk_c02cb8:byte
extern unk_c02cbc:byte
extern unk_c02cc0:byte
extern unk_c02cc4:byte
extern unk_c02cc8:byte
extern unk_c02ccc:byte
extern unk_c02cd0:byte
extern unk_c02cd4:byte
extern unk_c02cd8:byte
extern unk_c02cdc:byte
extern unk_c02ce0:byte
extern unk_c02cf0:byte
extern unk_c02cf4:byte
extern unk_c02cf8:byte
extern unk_c02cfc:byte
extern unk_c02d00:byte
extern unk_c02d04:byte
extern unk_c02d08:byte
extern unk_c02d0c:byte
public _ZN7CClouds13RenderHorizonEv
.text segment byte public use32 'CODE'
_ZN7CClouds13RenderHorizonEv:
sub esp, 0Ch
xor eax, eax
push edi
mov ecx, 01Ah
mov edi, offset unk_c02cb0
rep stosd
mov eax, dword ptr ds:[pDirect]
mov eax, dword ptr [eax + 4]
add eax, 030h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 4], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 8], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 4]
mov dword ptr [esp + 0Ch], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 4]
mov edx, dword ptr [esp + 8]
mov eax, dword ptr [esp + 0Ch]
mov dword ptr ds:[unk_c02cf0], ecx
mov dword ptr ds:[unk_c02cf4], edx
mov dword ptr ds:[unk_c02cf8], eax
mov dword ptr ds:[unk_c02cb0], 3
mov dword ptr ds:[unk_c02cb4], 03E800000h
mov dword ptr ds:[unk_c02cb8], 03E800000h
mov dword ptr ds:[unk_c02cbc], 03E800000h
mov dword ptr ds:[unk_c02cc0], 03F800000h
mov dword ptr ds:[unk_c02cd4], 03F400000h
mov dword ptr ds:[unk_c02cd8], 03F400000h
mov dword ptr ds:[unk_c02cdc], 03F400000h
mov dword ptr ds:[unk_c02ce0], 03F800000h
mov dword ptr ds:[unk_c02cc4], 03F266666h
mov dword ptr ds:[unk_c02cc8], 03F266666h
mov dword ptr ds:[unk_c02ccc], 03F266666h
mov dword ptr ds:[unk_c02cd0], 03F800000h
mov dword ptr ds:[unk_c02cfc], 0447A0000h
mov dword ptr ds:[unk_c02d00], 0
mov dword ptr ds:[unk_c02d04], 03F800000h
mov dword ptr ds:[unk_c02d08], 0
mov dword ptr ds:[unk_c02d0c], 0
pop edi
add esp, 0Ch
ret
.text ends
end
