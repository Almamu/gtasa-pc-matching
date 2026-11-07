.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ControlsManager:byte
extern _ZN24CControllerConfigManager26MakeControllerActionsBlankEv:near
extern _ZN8CFileMgr4ReadEiPci:near
extern _ZN8CFileMgr4SeekEiii:near
extern TopLineEmptyFile:byte
extern strncmp:near
extern unk_b70d08:byte
extern unk_b70d28:byte
public _ZN24CControllerConfigManager12LoadSettingsEi
public loc_5305a0
public loc_5305a2
public loc_5305f0
public loc_5305f7
public loc_53061e
public loc_53062a
.text segment byte public use32 'CODE'
_ZN24CControllerConfigManager12LoadSettingsEi:
sub esp, 038h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 048h]
xor ebp, ebp
cmp esi, ebp
push edi
mov dword ptr [esp + 010h], ebp
je near ptr loc_53061e
push 01Dh
lea eax, [esp + 018h]
push eax
push esi
call near ptr _ZN8CFileMgr4ReadEiPci
push 01Ah
lea ecx, [esp + 024h]
push offset TopLineEmptyFile
push ecx
call near ptr strncmp
add esp, 018h
test eax, eax
je near ptr loc_53061e
push ebp
push ebp
push esi
call near ptr _ZN8CFileMgr4SeekEiii
push 4
lea edx, [esp + 020h]
push edx
push esi
call near ptr _ZN8CFileMgr4ReadEiPci
mov eax, dword ptr [esp + 028h]
add esp, 018h
cmp eax, 6
jl near ptr loc_53061e
mov dword ptr [esp + 04Ch], ebp
xor ebx, ebx
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5305a0:
xor edi, edi
loc_5305a2:
push 4
lea eax, [esp + 050h]
push eax
push esi
call near ptr _ZN8CFileMgr4ReadEiPci
mov eax, dword ptr [esp + 058h]
add esp, 0Ch
cmp eax, edi
jne short loc_53062a
push 1
push 8
push esi
call near ptr _ZN8CFileMgr4SeekEiii
add esp, 0Ch
inc edi
cmp edi, 03Bh
jl short loc_5305a2
inc ebx
cmp ebx, 4
jl short loc_5305a0
push ebp
push 4
push esi
call near ptr _ZN8CFileMgr4SeekEiii
add esp, 0Ch
mov ecx, offset ControlsManager
call near ptr _ZN24CControllerConfigManager26MakeControllerActionsBlankEv
mov ebp, offset unk_b70d08
mov edi, edi
loc_5305f0:
mov edi, ebp
mov ebx, 03Bh
loc_5305f7:
push 1
push 4
push esi
call near ptr _ZN8CFileMgr4SeekEiii
push 8
push edi
push esi
call near ptr _ZN8CFileMgr4ReadEiPci
add esp, 018h
add edi, 020h
dec ebx
jne short loc_5305f7
add ebp, 8
cmp ebp, offset unk_b70d28
jl short loc_5305f0
loc_53061e:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 038h
ret 4
loc_53062a:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 038h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
