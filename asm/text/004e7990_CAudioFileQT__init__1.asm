.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_818970:near
extern sub_81a0e0:near
extern sub_81a9e0:near
extern sub_81ab80:near
extern sub_81b680:near
extern sub_81bc60:near
extern sub_81daa0:near
public _CAudioFileQT__init__1
public _Z13GetMovieMediaPcPPP9MovieTypePPP9MediaType
public loc_4e7a4b
public loc_4e7a66
public loc_4e7a73
public loc_4e7a77
.text segment byte public use32 'CODE'
_CAudioFileQT__init__1:
_Z13GetMovieMediaPcPPP9MovieTypePPP9MediaType:
sub esp, 0128h
mov ecx, dword ptr [esp + 012Ch]
push 0
lea eax, [esp + 024h]
push eax
push ecx
mov dword ptr [esp + 010h], 0
call near ptr sub_818970
lea edx, [esp + 01Ch]
push edx
lea eax, [esp + 030h]
push eax
call near ptr sub_81daa0
add esp, 014h
test ax, ax
jne near ptr loc_4e7a77
push 1
lea ecx, [esp + 0Ch]
push ecx
lea edx, [esp + 028h]
push edx
mov dword ptr [esp + 018h], 0
call near ptr sub_81b680
add esp, 0Ch
test ax, ax
jne near ptr loc_4e7a77
mov edx, dword ptr [esp + 8]
push esi
lea eax, [esp + 7]
push eax
push 1
push 0
lea ecx, [esp + 01Ch]
push ecx
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr sub_81ab80
mov ecx, dword ptr [esp + 024h]
push ecx
mov esi, eax
call near ptr sub_81a9e0
add esp, 01Ch
test si, si
jne short loc_4e7a73
mov edx, dword ptr [esp + 8]
push 1
push 0736F756Eh
push 1
push edx
call near ptr sub_81bc60
add esp, 010h
test eax, eax
jne short loc_4e7a4b
mov eax, 0FFFFF827h
pop esi
add esp, 0128h
ret
loc_4e7a4b:
push eax
call near ptr sub_81a0e0
mov ecx, dword ptr [esp + 013Ch]
add esp, 4
test eax, eax
mov dword ptr [ecx], eax
jne short loc_4e7a66
mov esi, 0FFFFF828h
loc_4e7a66:
mov edx, dword ptr [esp + 0134h]
mov eax, dword ptr [esp + 8]
mov dword ptr [edx], eax
loc_4e7a73:
mov ax, si
pop esi
loc_4e7a77:
add esp, 0128h
ret
db 090h,090h
.text ends
end
