.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CTheScripts29EntitiesWaitingForScriptBrainE:byte
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
public _ZN11CTheScripts36RemoveFromWaitingForScriptBrainArrayEP7CEntitys
public loc_46abd7
public loc_46abed
public loc_46abf9
.text segment byte public use32 'CODE'
_ZN11CTheScripts36RemoveFromWaitingForScriptBrainArrayEP7CEntitys:
push ebx
push ebp
mov bp, word ptr [esp + 010h]
push esi
push edi
mov edi, dword ptr [esp + 014h]
mov esi, offset _ZN11CTheScripts29EntitiesWaitingForScriptBrainE
mov ebx, 096h
loc_46abd7:
mov ecx, dword ptr [esi]
cmp ecx, edi
jne short loc_46abf9
cmp word ptr [esi + 4], bp
jne short loc_46abf9
test ecx, ecx
je short loc_46abed
push esi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_46abed:
mov dword ptr [esi], 0
mov word ptr [esi + 4], 0FFFFh
loc_46abf9:
add esi, 8
dec ebx
jne short loc_46abd7
pop edi
pop esi
pop ebp
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
