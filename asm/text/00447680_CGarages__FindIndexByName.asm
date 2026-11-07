.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN8CGarages10NumGaragesE:byte
extern strcasecmp:near
extern unk_96c08c:byte
public CGarages__FindIndexByName
public _ZN8CGarages15FindGarageIndexEPc
public loc_447693
public loc_4476ba
public loc_4476c1
.text segment byte public use32 'CODE'
CGarages__FindIndexByName:
_ZN8CGarages15FindGarageIndexEPc:
mov eax, dword ptr ds:[_ZN8CGarages10NumGaragesE]
push esi
xor esi, esi
test eax, eax
push edi
jbe short loc_4476ba
mov edi, dword ptr [esp + 0Ch]
xor eax, eax
loc_447693:
imul eax, eax, 0D8h
add eax, offset unk_96c08c
push eax
push edi
call near ptr strcasecmp
add esp, 8
test eax, eax
je short loc_4476c1
mov ecx, dword ptr ds:[_ZN8CGarages10NumGaragesE]
inc esi
movsx eax, si
cmp eax, ecx
jb short loc_447693
loc_4476ba:
pop edi
or ax, 0FFFFh
pop esi
ret
loc_4476c1:
pop edi
mov ax, si
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
