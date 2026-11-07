.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern dummy_4CEB70:near
extern ClumpOffset:byte
public _sub_4D6790
public loc_4d67ae
.text segment byte public use32 'CODE'
_sub_4D6790:
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [esp + 4]
mov eax, dword ptr [ecx + eax*1]
mov edx, dword ptr [eax]
test edx, edx
push esi
mov esi, dword ptr [esp + 0Ch]
lea ecx, [esi + 4]
je short loc_4d67ae
mov dword ptr [edx + 4], ecx
loc_4d67ae:
mov edx, dword ptr [eax]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx], edx
mov dword ptr [eax], ecx
mov eax, dword ptr [esp + 014h]
push eax
mov ecx, esi
call near ptr dummy_4CEB70
mov ecx, dword ptr [esp + 018h]
mov dx, word ptr [esp + 010h]
or word ptr [esi + 02Eh], dx
mov dword ptr [esi + 018h], ecx
mov eax, esi
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
