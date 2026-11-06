.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CPopulation20MaxNumberOfPedsInUseE:byte
extern _ZN10CCullZones9FewerPedsEv:near
extern _ZN11CPopulation14ms_nNumCivMaleE:byte
extern _ZN11CPopulation16ms_nNumCivFemaleE:byte
extern _ZN11CPopulation20PedDensityMultiplierE:byte
extern _ZN11CPopulation25NumberOfPedsInUseInteriorE:byte
extern _ZN5CGame8currAreaE:byte
extern __ftol2:near
extern fOne:byte
extern unk_858cc8:byte
extern unk_c0bc40:byte
public _sub_612240
public loc_61225c
public loc_612276
public loc_61227c
public loc_61229e
.text segment byte public use32 'CODE'
_sub_612240:
push ecx
fild dword ptr ds:[_ZN11CPopulation20MaxNumberOfPedsInUseE]
fcom dword ptr ds:[unk_c0bc40]
fnstsw ax
test ah, 5
jnp short loc_61225c
fstp st(0)
fld dword ptr ds:[unk_c0bc40]
loc_61225c:
call near ptr __ftol2
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
call near ptr _ZN10CCullZones9FewerPedsEv
test al, al
je short loc_612276
fld dword ptr ds:[unk_858cc8]
jmp short loc_61227c
loc_612276:
fld dword ptr ds:[fOne]
loc_61227c:
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fmul dword ptr ds:[_ZN11CPopulation20PedDensityMultiplierE]
fmul st(0), st(1)
call near ptr __ftol2
fstp st(0)
mov ecx, dword ptr ds:[_ZN5CGame8currAreaE]
test ecx, ecx
je short loc_61229e
mov eax, dword ptr ds:[_ZN11CPopulation25NumberOfPedsInUseInteriorE]
loc_61229e:
mov ecx, dword ptr ds:[_ZN11CPopulation16ms_nNumCivFemaleE]
mov edx, dword ptr ds:[_ZN11CPopulation14ms_nNumCivMaleE]
sub eax, ecx
sub eax, edx
add eax, 2
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
