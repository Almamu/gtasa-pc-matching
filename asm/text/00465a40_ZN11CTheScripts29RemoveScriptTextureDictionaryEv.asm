.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CSprite2d6DeleteEv:near
extern _ZN9CTxdStore11FindTxdSlotEPKc:near
extern _ZN9CTxdStore11ms_pTxdPoolE:byte
extern _ZN9CTxdStore9RemoveTxdEi:near
extern _ZN11CTheScripts13ScriptSpritesE:byte
extern aScript:byte
public _ZN11CTheScripts29RemoveScriptTextureDictionaryEv
public loc_465a50
public loc_465a84
public loc_465a8c
public loc_465a98
.text segment byte public use32 'CODE'
_ZN11CTheScripts29RemoveScriptTextureDictionaryEv:
push esi
push edi
mov esi, offset _ZN11CTheScripts13ScriptSpritesE
mov edi, 080h
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_465a50:
mov ecx, esi
call near ptr _ZN9CSprite2d6DeleteEv
add esi, 4
dec edi
jne short loc_465a50
push offset aScript
call near ptr _ZN9CTxdStore11FindTxdSlotEPKc
add esp, 4
cmp eax, -1
pop edi
pop esi
je short loc_465a98
mov ecx, dword ptr ds:[_ZN9CTxdStore11ms_pTxdPoolE]
mov edx, dword ptr [ecx + 4]
cmp byte ptr [eax + edx*1], 0
jns short loc_465a84
xor ecx, ecx
jmp short loc_465a8c
loc_465a84:
mov ecx, dword ptr [ecx]
lea edx, [eax + eax*2]
lea ecx, [ecx + edx*4]
loc_465a8c:
cmp dword ptr [ecx], 0
je short loc_465a98
push eax
call near ptr _ZN9CTxdStore9RemoveTxdEi
pop ecx
loc_465a98:
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
