.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CTheScripts17ScriptSphereArrayE:byte
extern __addScriptObject:near
extern unk_a9126c:byte
extern unk_a91270:byte
extern unk_a9127c:byte
extern unk_a91280:byte
public _ZN11CTheScripts15AddScriptSphereEj7CVectorf
public loc_483b3f
public loc_483b54
.text segment byte public use32 'CODE'
_ZN11CTheScripts15AddScriptSphereEj7CVectorf:
mov al, byte ptr ds:[_ZN11CTheScripts17ScriptSphereArrayE]
xor ecx, ecx
test al, al
je short loc_483b54
xor eax, eax
lea ecx, [ecx]
loc_483b3f:
cmp eax, 0180h
jae short loc_483b54
mov dl, byte ptr [eax + unk_a91280]
add eax, 018h
inc ecx
test dl, dl
jne short loc_483b3f
loc_483b54:
mov edx, dword ptr [esp + 4]
add edx, ecx
lea eax, [ecx + ecx*2]
shl eax, 3
push esi
mov esi, dword ptr [esp + 0Ch]
mov dword ptr [eax + unk_a9126c], edx
lea edx, [eax + unk_a91270]
mov dword ptr [edx], esi
mov esi, dword ptr [esp + 010h]
mov dword ptr [edx + 4], esi
mov esi, dword ptr [esp + 014h]
mov dword ptr [edx + 8], esi
mov edx, dword ptr [esp + 018h]
push 0
push ecx
mov byte ptr [eax + _ZN11CTheScripts17ScriptSphereArrayE], 1
mov dword ptr [eax + unk_a9127c], edx
call near ptr __addScriptObject
add esp, 8
pop esi
ret
db 036h
.text ends
end
