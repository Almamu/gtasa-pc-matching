.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskComplexStuckInAir__ctor:near
extern _ZN13CEventHandler21ComputeDamageResponseEP6CEventP5CTaskS3_S3_:near
extern _ZN13CEventHandler21ComputeOnFireResponseEP6CEventP5CTaskS3_:near
extern _ZN13CEventHandler20ComputeDeathResponseEP6CEventP5CTaskS3_:near
extern _ZN13CEventHandler24ComputePedFriendResponseEP6CEventP5CTaskS3_:near
extern _ZN13CEventHandler27ComputeKnockOffBikeResponseEP6CEventP5CTaskS3_:near
extern _ZN13CEventHandler32ComputeCreatePartnerTaskResponseEP6CEventP5CTaskS3_:near
extern _ZN13CEventHandler34ComputePotentialPedCollideResponseEP6CEventP5CTaskS3_:near
extern _ZN13CEventHandler40ComputeVehiclePotentialCollisionResponseEP6CEventP5CTaskS3_:near
extern _ZN24CTaskComplexInAirAndLandC2Ebb:near
extern _ZN5CTasknwEj:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _eh_handler_4c3870:near
extern dummy_4BA990:near
extern dummy_4BAF80:near
extern dummy_4BAFE0:near
extern dummy_4BB050:near
extern dummy_4BB0C0:near
extern dummy_4BC150:near
extern dummy_4BC1D0:near
extern sub_4b8ce0:near
extern sub_4b92b0:near
extern sub_4b9470:near
extern sub_4b96d0:near
extern sub_4b97b0:near
extern sub_4b98e0:near
extern sub_4b99f0:near
extern sub_4b9aa0:near
extern sub_4b9b50:near
extern sub_4b9be0:near
extern sub_4b9c90:near
extern sub_4b9d40:near
extern sub_4b9f80:near
extern sub_4ba7c0:near
extern sub_4ba8b0:near
extern sub_4baa30:near
extern sub_4baad0:near
extern sub_4bac10:near
extern sub_4bae30:near
extern sub_4bb280:near
extern sub_4bb2e0:near
extern sub_4bb740:near
extern sub_4bb800:near
extern sub_4bbb90:near
extern sub_4bbc30:near
extern sub_4bbcd0:near
extern sub_4bbe30:near
extern sub_4bbf50:near
extern sub_4bbfb0:near
extern sub_4bc050:near
extern sub_4bc230:near
extern sub_4bc710:near
extern sub_4bcc30:near
extern sub_4bd6a0:near
extern sub_4bdb80:near
extern sub_4be7d0:near
extern sub_4bf2b0:near
extern sub_4c1590:near
extern sub_4c1910:near
extern sub_4c19a0:near
extern sub_4c2840:near
extern sub_4c2fc0:near
extern sub_4c3430:near
extern sub_4c35f0:near
public _ZN13CEventHandler24ComputeEventResponseTaskEP6CEventP5CTask
public loc_4c38c4
public loc_4c38ee
public loc_4c38fd
public loc_4c390c
public loc_4c391b
public loc_4c392a
public loc_4c3939
public loc_4c3948
public loc_4c3957
public loc_4c396b
public loc_4c397a
public loc_4c3989
public loc_4c3998
public loc_4c39a7
public loc_4c39b6
public loc_4c39c5
public loc_4c39d4
public loc_4c39e3
public loc_4c39f2
public loc_4c3a01
public loc_4c3a10
public loc_4c3a1f
public loc_4c3a2e
public loc_4c3a3d
public loc_4c3a4c
public loc_4c3a5b
public loc_4c3a6a
public loc_4c3a79
public loc_4c3ab5
public loc_4c3ade
public loc_4c3ae8
public loc_4c3af7
public loc_4c3b06
public loc_4c3b15
public loc_4c3b24
public loc_4c3b33
public loc_4c3b42
public loc_4c3b51
public loc_4c3b60
public loc_4c3b6f
public loc_4c3b7e
public loc_4c3b8d
public loc_4c3b9c
public loc_4c3bab
public loc_4c3bba
public loc_4c3bc9
public loc_4c3bd8
public loc_4c3be7
public loc_4c3bf6
public loc_4c3c05
public loc_4c3c14
public loc_4c3c23
public loc_4c3c32
public loc_4c3c3e
public loc_4c3c4a
public loc_4c3c56
public loc_4c3c62
public loc_4c3c6e
public loc_4c3c7a
public loc_4c3c86
public loc_4c3c92
public loc_4c3c9e
public loc_4c3caa
public def_4C38E7
public jpt_4C38E7
public loc_4c3dc8
.text segment byte public use32 'CODE'
_ZN13CEventHandler24ComputeEventResponseTaskEP6CEventP5CTask:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_4c3870
push eax
mov dword ptr fs:[0], esp
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi]
xor ebp, ebp
mov dword ptr [esi + 020h], ebp
mov dword ptr [esi + 024h], ebp
mov dword ptr [esi + 028h], ebp
mov dword ptr [esi + 02Ch], ebp
mov dword ptr [esi + 030h], ebp
mov eax, dword ptr [eax + 047Ch]
push edi
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov ebx, eax
cmp ebx, ebp
je short loc_4c38c4
mov ecx, dword ptr [esi]
mov eax, dword ptr [ecx + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov ebp, eax
loc_4c38c4:
mov edi, dword ptr [esp + 020h]
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 4]
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 4]
dec eax
cmp eax, 05Dh
db 0Fh,087h,0D4h,03h,00h,00h ; ja 0x4c3cb4
db 0Fh,0B6h,088h ; movzx ecx, byte ptr [eax + 0x4c3dc8]
dd offset loc_4c3dc8
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x4c3ccc]
dd offset jpt_4C38E7
loc_4c38ee:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bd6a0
jmp near ptr def_4C38E7
loc_4c38fd:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bdb80
jmp near ptr def_4C38E7
loc_4c390c:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4be7d0
jmp near ptr def_4C38E7
loc_4c391b:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b8ce0
jmp near ptr def_4C38E7
loc_4c392a:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b92b0
jmp near ptr def_4C38E7
loc_4c3939:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bf2b0
jmp near ptr def_4C38E7
loc_4c3948:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bcc30
jmp near ptr def_4C38E7
loc_4c3957:
mov edx, dword ptr [esp + 024h]
push edx
push ebp
push ebx
push edi
mov ecx, esi
call near ptr _ZN13CEventHandler21ComputeDamageResponseEP6CEventP5CTaskS3_S3_
jmp near ptr def_4C38E7
loc_4c396b:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr _ZN13CEventHandler20ComputeDeathResponseEP6CEventP5CTaskS3_
jmp near ptr def_4C38E7
loc_4c397a:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b9470
jmp near ptr def_4C38E7
loc_4c3989:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr _ZN13CEventHandler40ComputeVehiclePotentialCollisionResponseEP6CEventP5CTaskS3_
jmp near ptr def_4C38E7
loc_4c3998:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b96d0
jmp near ptr def_4C38E7
loc_4c39a7:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bc710
jmp near ptr def_4C38E7
loc_4c39b6:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b97b0
jmp near ptr def_4C38E7
loc_4c39c5:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b98e0
jmp near ptr def_4C38E7
loc_4c39d4:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b99f0
jmp near ptr def_4C38E7
loc_4c39e3:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b9aa0
jmp near ptr def_4C38E7
loc_4c39f2:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4c1910
jmp near ptr def_4C38E7
loc_4c3a01:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b9b50
jmp near ptr def_4C38E7
loc_4c3a10:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b9be0
jmp near ptr def_4C38E7
loc_4c3a1f:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr _ZN13CEventHandler34ComputePotentialPedCollideResponseEP6CEventP5CTaskS3_
jmp near ptr def_4C38E7
loc_4c3a2e:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4c1590
jmp near ptr def_4C38E7
loc_4c3a3d:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b9f80
jmp near ptr def_4C38E7
loc_4c3a4c:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr _ZN13CEventHandler27ComputeKnockOffBikeResponseEP6CEventP5CTaskS3_
jmp near ptr def_4C38E7
loc_4c3a5b:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4c2840
jmp near ptr def_4C38E7
loc_4c3a6a:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4ba7c0
jmp near ptr def_4C38E7
loc_4c3a79:
mov eax, dword ptr [esi]
test byte ptr [eax + 046Ch], 1
jne near ptr def_4C38E7
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 0
je short loc_4c3ade
push 0
push 0
mov ecx, eax
call near ptr _ZN24CTaskComplexInAirAndLandC2Ebb
mov dword ptr [esi + 024h], eax
jmp near ptr def_4C38E7
loc_4c3ab5:
push 0Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 1
je short loc_4c3ade
mov ecx, eax
call near ptr CTaskComplexStuckInAir__ctor
mov dword ptr [esi + 024h], eax
jmp near ptr def_4C38E7
loc_4c3ade:
xor eax, eax
mov dword ptr [esi + 024h], eax
jmp near ptr def_4C38E7
loc_4c3ae8:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4ba8b0
jmp near ptr def_4C38E7
loc_4c3af7:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr _ZN13CEventHandler24ComputePedFriendResponseEP6CEventP5CTaskS3_
jmp near ptr def_4C38E7
loc_4c3b06:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4c19a0
jmp near ptr def_4C38E7
loc_4c3b15:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bc050
jmp near ptr def_4C38E7
loc_4c3b24:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b9c90
jmp near ptr def_4C38E7
loc_4c3b33:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4b9d40
jmp near ptr def_4C38E7
loc_4c3b42:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr dummy_4BA990
jmp near ptr def_4C38E7
loc_4c3b51:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4baa30
jmp near ptr def_4C38E7
loc_4c3b60:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4baad0
jmp near ptr def_4C38E7
loc_4c3b6f:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bac10
jmp near ptr def_4C38E7
loc_4c3b7e:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr _ZN13CEventHandler21ComputeOnFireResponseEP6CEventP5CTaskS3_
jmp near ptr def_4C38E7
loc_4c3b8d:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bae30
jmp near ptr def_4C38E7
loc_4c3b9c:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr dummy_4BAF80
jmp near ptr def_4C38E7
loc_4c3bab:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr dummy_4BAFE0
jmp near ptr def_4C38E7
loc_4c3bba:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr dummy_4BB050
jmp near ptr def_4C38E7
loc_4c3bc9:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr dummy_4BB0C0
jmp near ptr def_4C38E7
loc_4c3bd8:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr _ZN13CEventHandler32ComputeCreatePartnerTaskResponseEP6CEventP5CTaskS3_
jmp near ptr def_4C38E7
loc_4c3be7:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bb280
jmp near ptr def_4C38E7
loc_4c3bf6:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bb2e0
jmp near ptr def_4C38E7
loc_4c3c05:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bb740
jmp near ptr def_4C38E7
loc_4c3c14:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4c2fc0
jmp near ptr def_4C38E7
loc_4c3c23:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bb800
jmp near ptr def_4C38E7
loc_4c3c32:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4c3430
jmp short def_4C38E7
loc_4c3c3e:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bbb90
jmp short def_4C38E7
loc_4c3c4a:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bbc30
jmp short def_4C38E7
loc_4c3c56:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bbcd0
jmp short def_4C38E7
loc_4c3c62:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bbe30
jmp short def_4C38E7
loc_4c3c6e:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bbfb0
jmp short def_4C38E7
loc_4c3c7a:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4c35f0
jmp short def_4C38E7
loc_4c3c86:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bbf50
jmp short def_4C38E7
loc_4c3c92:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr dummy_4BC150
jmp short def_4C38E7
loc_4c3c9e:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr sub_4bc230
jmp short def_4C38E7
loc_4c3caa:
push ebp
push ebx
push edi
mov ecx, esi
call near ptr dummy_4BC1D0
def_4C38E7:
mov ecx, dword ptr [esp + 010h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0Ch
ret 8
db 08Dh,049h,00h ; lea ecx, [ecx]
jpt_4C38E7:
dd offset loc_4c38ee
dd offset loc_4c38fd
dd offset loc_4c390c
dd offset loc_4c391b
dd offset loc_4c392a
dd offset loc_4c3939
dd offset loc_4c3948
dd offset loc_4c3a4c
dd offset loc_4c3957
dd offset loc_4c396b
dd offset loc_4c397a
dd offset loc_4c3989
dd offset loc_4c3a1f
dd offset def_4C38E7
dd offset loc_4c39a7
dd offset loc_4c3c05
dd offset loc_4c3a2e
dd offset loc_4c39b6
dd offset loc_4c39c5
dd offset loc_4c39d4
dd offset loc_4c39e3
dd offset loc_4c39f2
dd offset loc_4c3a01
dd offset loc_4c3a10
dd offset loc_4c3a3d
dd offset loc_4c3a5b
dd offset loc_4c3a6a
dd offset loc_4c3a79
dd offset loc_4c3ae8
dd offset loc_4c3b06
dd offset loc_4c3af7
dd offset loc_4c3c14
dd offset loc_4c3c23
dd offset loc_4c3c32
dd offset loc_4c3c3e
dd offset loc_4c3c4a
dd offset loc_4c3c56
dd offset loc_4c3c62
dd offset loc_4c3b60
dd offset loc_4c3b6f
dd offset loc_4c3b51
dd offset loc_4c3b42
dd offset loc_4c3998
dd offset loc_4c3b7e
dd offset loc_4c3c6e
dd offset loc_4c3b33
dd offset loc_4c3b24
dd offset loc_4c3b8d
dd offset loc_4c3c7a
dd offset loc_4c3b9c
dd offset loc_4c3c86
dd offset loc_4c3be7
dd offset loc_4c3bd8
dd offset loc_4c3b15
dd offset loc_4c3c92
dd offset loc_4c3c9e
dd offset loc_4c3bf6
dd offset loc_4c3bab
dd offset loc_4c3bba
dd offset loc_4c3bc9
dd offset loc_4c3ab5
dd offset loc_4c3caa
dd offset def_4C38E7
loc_4c3dc8:
db 00h,01h,02h,03h,04h,05h,06h,07h,08h,09h,0Ah,0Bh,0Ch,0Dh,0Eh,0Fh
db 010h,011h,012h,013h,014h,03Eh,03Eh,03Eh,015h,016h,017h,018h,03Eh,03Eh,019h,01Ah
db 01Bh,03Eh,01Ch,01Dh,01Dh,01Eh,01Eh,03Eh,01Fh,020h,021h,022h,023h,024h,03Eh,017h
db 025h,026h,027h,028h,029h,03Eh,03Eh,02Ah,03Eh,02Bh,02Ch,0Dh,03Eh,02Dh,02Eh,02Fh
db 030h,031h,032h,03Eh,033h,034h,03Eh,035h,01Fh,036h,037h,03Eh,03Eh,03Eh,038h,03Eh
db 039h,03Eh,03Eh,03Eh,03Eh,03Eh,03Eh,03Ah,03Bh,03Eh,03Eh,03Eh,03Ch,03Dh,090h,090h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
