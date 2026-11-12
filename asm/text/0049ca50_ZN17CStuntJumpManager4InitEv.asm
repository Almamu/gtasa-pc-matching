.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _CPool_CStuntJump__constructor:near
extern _ZN17CStuntJumpManager17mp_poolStuntJumpsE:byte
extern _ZN17CStuntJumpManager9m_bActiveE:byte
extern _Znwj:near
extern _eh_handler_49ca50:near
extern aStuntJumps:byte
public _ZN17CStuntJumpManager4InitEv
public loc_49ca92
public loc_49ca94
.text segment byte public use32 'CODE'
_ZN17CStuntJumpManager4InitEv:
push -1
push offset _eh_handler_49ca50
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push 014h
call near ptr _Znwj
add esp, 4
mov dword ptr [esp], eax
test eax, eax
mov dword ptr [esp + 0Ch], 0
je short loc_49ca92
push offset aStuntJumps
push 0100h
mov ecx, eax
call near ptr _CPool_CStuntJump__constructor
jmp short loc_49ca94
loc_49ca92:
xor eax, eax
loc_49ca94:
mov ecx, dword ptr [esp + 4]
mov dword ptr ds:[_ZN17CStuntJumpManager17mp_poolStuntJumpsE], eax
mov byte ptr ds:[_ZN17CStuntJumpManager9m_bActiveE], 1
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 051h
.text ends
end
