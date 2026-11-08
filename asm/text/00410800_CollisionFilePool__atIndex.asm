.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CColStore11ms_pColPoolE:byte
public _ZN9CColStore14GetBoundingBoxEi
public loc_410816
.text segment byte public use32 'CODE'
_ZN9CColStore14GetBoundingBoxEi:
mov ecx, dword ptr ds:[_ZN9CColStore11ms_pColPoolE]
mov edx, dword ptr [ecx + 4]
mov eax, dword ptr [esp + 4]
cmp byte ptr [edx + eax*1], 0
jns short loc_410816
xor eax, eax
ret
loc_410816:
mov edx, dword ptr [ecx]
imul eax, eax, 02Ch
add eax, edx
ret
db 090h,090h
.text ends
end
