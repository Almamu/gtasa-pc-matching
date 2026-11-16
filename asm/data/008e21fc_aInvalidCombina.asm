.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _D3D9System:near
extern __rwD3D9Im2DRenderIndexedPrimitive:near
extern __rwD3D9Im2DRenderLine:near
extern __rwD3D9Im2DRenderPrimitive:near
extern __rwD3D9Im2DRenderTriangle:near
extern __rwD3D9RWGetRenderState:near
extern __rwD3D9RWSetRenderState:near
extern sub_80e270:near
extern sub_80e970:near
public aInvalidCombina
public __rwStreamFreeListBlockSize
public __rwStreamFreeListPreallocBlocks
public aRb_0
public aWb_0
public aAb
public _cameraTKList
public __rwCameraFreeListBlockSize
public __rwCameraFreeListPreallocBlocks
public aInvalidProject
public _frameTKList
public __rwFrameFreeListBlockSize
public __rwFrameFreeListPreallocBlocks
public __rwMatrixFreeListBlockSize
public __rwMatrixFreeListPreallocBlocks
public _engineTKList
public aOnlyRenderingS
public _textureTKList
public _texDictTKList
public __rwTextureFreeListBlockSize
public __rwTextureFreeListPreallocBlocks
public __rwTexDictionaryFreeListBlockSize
public __rwTexDictionaryFreeListPreallocBlocks
public aNull_1
public _DefaultVBSize
public _AmbientSaturated
public unk_8e241c
public unk_8e2420
public unk_8e2424
public __RwD3DAdapterType
public _MaxMultisamplingLevels
public _SelectedMultisamplingLevels
public _MaxMultisamplingLevelsNonMask
public _SelectedMultisamplingLevelsNonMask
public _FullScreenRefreshRateInHz
public __rwD3D9LastFVFUsed
public __rwD3D9LastVertexDeclarationUsed
public __rwD3D9LastVertexShaderUsed
public __rwD3D9LastPixelShaderUsed
public __rwD3D9LastIndexBufferUsed
public __RwD3D9D3D9ProjTransform
public unk_8e246c
public unk_8e2478
public unk_8e247c
public unk_8e2480
public unk_8e2484
public unk_8e2488
public unk_8e248c
public unk_8e2490
public unk_8e2494
public ?rwD3D9DriverDevice@?1??_rwDeviceGetHandle@@9@9
public unk_8e24d0
public unk_8e24d4
public unk_8e24d8
public unk_8e24e0
public unk_8e24e4
public unk_8e24e8
public unk_8e24f0
public unk_8e24f4
public unk_8e24f8
public unk_8e2500
public unk_8e2504
public unk_8e2508
public aD3d9
public _rasterTKList
public __rwRasterFreeListBlockSize
public __rwRasterFreeListPreallocBlocks
public d3dmaterial
public unk_8e253c
public unk_8e2540
public unk_8e2544
public unk_8e2548
public unk_8e254c
public unk_8e2550
public unk_8e2568
public unk_8e256c
public unk_8e2570
public aConversionFromR
public aConversionFromN
public aConversionFromC
public aConversionToCom
public _FreeListsEnabled
public unk_8e2670
public entriesPerBlock
public numBlocksToPreallocate
public unk_8e2690
public unk_8e2694
public __rxHeapInitialSize
public __rxPipelineMaxNodes
public __rxPipesFreeListBlockSize
public __rxPipesFreeListPreallocBlocks
public __rwFrameListDirtyListUpdate
public __rwPluginRegFreeListBlockSize
public __rwPluginRegListPreallocBlocks
public aHeapResizedFrom
public unk_8e26d8
public unk_8e26dc
public unk_8e26e0
public unk_8e26e4
public unk_8e26e8
public unk_8e26ec
public unk_8e26f0
public unk_8e26f4
public unk_8e26f6
public unk_8e26f8
public unk_8e26fc
public unk_8e2700
public unk_8e2704
public unk_8e2708
public unk_8e270a
public unk_8e270c
public unk_8e2710
public unk_8e2712
public unk_8e2714
public unk_8e2718
public unk_8e271c
public unk_8e2720
public unk_8e2724
public unk_8e2728
public unk_8e272a
public aAmdIsbetter
public aAuthenticamd_0
public unk_8e274c
public unk_8e2750
public unk_8e2754
public unk_8e2758
public aIntelPentiumIi
public unk_8e2774
public unk_8e2778
public unk_8e277c
public unk_8e2780
public unk_8e2784
public unk_8e2788
public unk_8e278c
public unk_8e2790
public unk_8e2794
public unk_8e2798
public unk_8e279c
public unk_8e27a0
public unk_8e27a4
public unk_8e27a8
public unk_8e27ac
public unk_8e27b0
public unk_8e27b4
public unk_8e27b8
public unk_8e27bc
public unk_8e27c0
public unk_8e27c4
public unk_8e27c8
public unk_8e27cc
public unk_8e27d0
public unk_8e27d4
public unk_8e27d8
public unk_8e27dc
public unk_8e27e0
public unk_8e27e4
public unk_8e27e8
public unk_8e27ec
public aGenuineintel_0
public aMicrosoftWindowsMill
public aSe
public aMicrosoftWindows98
public aOsr2
public aMicrosoftWindows95
public aServicePackD
public aServicePackD_D
public aD_D
public aMicrosoftWindowsNt
public aMicrosoftWindows2000
public aMicrosoftWindowsXp
public aMicrosoftWindows_net
public aImminstance_csl
public unk_8e2918
public aNoded3d9submitnoligh
public unk_8e2978
public __rpMatFXMaterialDataFreeListBlockSize
public __rpMatFXMaterialDataFreeListPreallocBlocks
public unk_8e29c0
public unk_8e29c4
public ?texMat@?1??ApplyAnimTextureMatrix@@9@9
public unk_8e29cc
public unk_8e29d8
public unk_8e29dc
public unk_8e29e8
public unk_8e29ec
_DATA segment byte public use32 'DATA'
aInvalidCombina:
db 049h,06Eh,076h,061h,06Ch,069h,064h,020h,063h,06Fh,06Dh,062h,069h,06Eh,061h,074h
db 069h,06Fh,06Eh,020h,074h,079h,070h,065h,00h,00h,00h,00h
__rwStreamFreeListBlockSize:
db 010h,00h,00h,00h
__rwStreamFreeListPreallocBlocks:
db 01h,00h,00h,00h
aRb_0:
db 072h,062h,00h,00h
aWb_0:
db 077h,062h,00h,00h
aAb:
db 061h,062h,00h,00h
_cameraTKList:
db 084h,01h,00h,00h,084h,01h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
__rwCameraFreeListBlockSize:
db 04h,00h,00h,00h
__rwCameraFreeListPreallocBlocks:
db 01h,00h,00h,00h
aInvalidProject:
db 049h,06Eh,076h,061h,06Ch,069h,064h,020h,070h,072h,06Fh,06Ah,065h,063h,074h,069h
db 06Fh,06Eh,020h,074h,079h,070h,065h,020h,073h,070h,065h,063h,069h,066h,069h,065h
db 064h,00h,00h,00h
_frameTKList:
db 0A4h,00h,00h,00h,0A4h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
__rwFrameFreeListBlockSize:
db 032h,00h,00h,00h
__rwFrameFreeListPreallocBlocks:
db 01h,00h,00h,00h
__rwMatrixFreeListBlockSize:
db 00h,01h,00h,00h
__rwMatrixFreeListPreallocBlocks:
db 01h,00h,00h,00h
_engineTKList:
db 058h,01h,00h,00h,058h,01h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,01h,02h,02h,03h,03h,03h,03h
db 04h,04h,04h,04h,04h,04h,04h,04h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,07h,07h,07h,07h,07h,07h,07h,07h
db 07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h
db 07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h
db 07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h,07h
db 07h,07h,07h,07h,07h,07h,07h,07h,08h,08h,08h,08h,08h,08h,08h,08h
db 08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h
db 08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h
db 08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h
db 08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h
db 08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h
db 08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h
db 08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h,08h
db 08h,08h,08h,08h,08h,08h,08h,08h
aOnlyRenderingS:
db 04Fh,06Eh,06Ch,079h,020h,072h,065h,06Eh,064h,065h,072h,069h,06Eh,067h,020h,073h
db 075h,062h,020h,073h,079h,073h,074h,065h,06Dh,00h,00h,00h
_textureTKList:
db 058h,00h,00h,00h,058h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_texDictTKList:
db 018h,00h,00h,00h,018h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
__rwTextureFreeListBlockSize:
db 080h,00h,00h,00h
__rwTextureFreeListPreallocBlocks:
db 01h,00h,00h,00h
__rwTexDictionaryFreeListBlockSize:
db 05h,00h,00h,00h
__rwTexDictionaryFreeListPreallocBlocks:
db 01h,00h,00h,00h
aNull_1:
db 028h,06Eh,075h,06Ch,06Ch,029h,00h,00h
_DefaultVBSize:
db 00h,00h,02h,00h
_AmbientSaturated:
db 00h,00h,00h,00h
unk_8e241c:
db 00h,00h,00h,00h
unk_8e2420:
db 00h,00h,00h,00h
unk_8e2424:
db 00h,00h,080h,03Fh
__RwD3DAdapterType:
db 01h,00h,00h,00h
_MaxMultisamplingLevels:
db 01h,00h,00h,00h
_SelectedMultisamplingLevels:
db 01h,00h,00h,00h
_MaxMultisamplingLevelsNonMask:
db 01h,00h,00h,00h
_SelectedMultisamplingLevelsNonMask:
db 01h,00h,00h,00h
_FullScreenRefreshRateInHz:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastFVFUsed:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastVertexDeclarationUsed:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastVertexShaderUsed:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastPixelShaderUsed:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastIndexBufferUsed:
db 0FFh,0FFh,0FFh,0FFh,00h,00h,00h,00h
__RwD3D9D3D9ProjTransform:
db 00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h
unk_8e246c:
db 00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h
unk_8e2478:
db 00h,00h,00h,00h
unk_8e247c:
db 00h,00h,00h,00h
unk_8e2480:
db 00h,00h,080h,03Fh
unk_8e2484:
db 00h,00h,00h,00h
unk_8e2488:
db 00h,00h,00h,00h
unk_8e248c:
db 00h,00h,00h,00h
unk_8e2490:
db 00h,00h,00h,00h
unk_8e2494:
db 00h,00h,080h,03Fh
?rwD3D9DriverDevice@?1??_rwDeviceGetHandle@@9@9:
db 00h,00h,080h,03Fh
dd offset _D3D9System
db 00h,00h,00h,00h,00h,00h,080h,03Fh
dd offset __rwD3D9RWSetRenderState
dd offset __rwD3D9RWGetRenderState
dd offset __rwD3D9Im2DRenderLine
dd offset __rwD3D9Im2DRenderTriangle
dd offset __rwD3D9Im2DRenderPrimitive
dd offset __rwD3D9Im2DRenderIndexedPrimitive
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8e24d0:
db 00h,00h,00h,00h
unk_8e24d4:
db 00h,00h,00h,00h
unk_8e24d8:
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8e24e0:
db 00h,00h,00h,00h
unk_8e24e4:
db 00h,00h,00h,00h
unk_8e24e8:
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8e24f0:
db 00h,00h,00h,00h
unk_8e24f4:
db 00h,00h,00h,00h
unk_8e24f8:
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8e2500:
db 00h,00h,00h,00h
unk_8e2504:
db 00h,00h,00h,00h
unk_8e2508:
db 00h,00h,00h,00h,00h,00h,080h,03Fh
aD3d9:
db 044h,033h,044h,039h,00h,00h,00h,00h
_rasterTKList:
db 034h,00h,00h,00h,034h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
__rwRasterFreeListBlockSize:
db 080h,00h,00h,00h
__rwRasterFreeListPreallocBlocks:
db 01h,00h,00h,00h
d3dmaterial:
db 00h,00h,00h,00h
unk_8e253c:
db 00h,00h,00h,00h
unk_8e2540:
db 00h,00h,00h,00h
unk_8e2544:
db 00h,00h,080h,03Fh
unk_8e2548:
db 00h,00h,00h,00h
unk_8e254c:
db 00h,00h,00h,00h
unk_8e2550:
db 00h,00h,00h,00h,00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,080h,03Fh
unk_8e2568:
db 00h,00h,00h,00h
unk_8e256c:
db 00h,00h,00h,00h
unk_8e2570:
db 00h,00h,00h,00h,00h,00h,080h,03Fh,00h,00h,00h,00h
aConversionFromR:
db 043h,06Fh,06Eh,076h,065h,072h,073h,069h,06Fh,06Eh,020h,066h,072h,06Fh,06Dh,020h
db 072h,061h,073h,074h,065h,072h,073h,020h,074h,06Fh,020h,034h,062h,069h,074h,020h
db 069h,06Dh,061h,067h,065h,073h,020h,069h,073h,020h,06Eh,06Fh,074h,020h,073h,075h
db 070h,070h,06Fh,072h,074h,065h,064h,00h,00h,00h,00h,00h
aConversionFromN:
db 043h,06Fh,06Eh,076h,065h,072h,073h,069h,06Fh,06Eh,020h,066h,072h,06Fh,06Dh,020h
db 06Eh,06Fh,06Eh,020h,070h,061h,06Ch,065h,074h,074h,069h,073h,065h,064h,020h,072h
db 061h,073h,074h,065h,072h,073h,020h,074h,06Fh,020h,038h,062h,069h,074h,020h,069h
db 06Dh,061h,067h,065h,073h,020h,069h,073h,020h,06Eh,06Fh,074h,020h,073h,075h,070h
db 070h,06Fh,072h,074h,065h,064h,00h,00h
aConversionFromC:
db 043h,06Fh,06Eh,076h,065h,072h,073h,069h,06Fh,06Eh,020h,066h,072h,06Fh,06Dh,020h
db 063h,06Fh,06Dh,070h,072h,065h,073h,073h,065h,064h,020h,072h,061h,073h,074h,065h
db 072h,073h,020h,069h,073h,020h,06Eh,06Fh,074h,020h,073h,075h,070h,070h,06Fh,072h
db 074h,065h,064h,02Eh,00h,00h,00h,00h
aConversionToCom:
db 043h,06Fh,06Eh,076h,065h,072h,073h,069h,06Fh,06Eh,020h,074h,06Fh,020h,063h,06Fh
db 06Dh,070h,072h,065h,073h,073h,065h,064h,020h,072h,061h,073h,074h,065h,072h,073h
db 020h,069h,073h,020h,06Eh,06Fh,074h,020h,073h,075h,070h,070h,06Fh,072h,074h,065h
db 064h,02Eh,00h,00h
_FreeListsEnabled:
db 01h,00h,00h,00h
unk_8e2670:
db 01Ch,00h,00h,00h,01Ch,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
entriesPerBlock:
db 080h,00h,00h,00h
numBlocksToPreallocate:
db 01h,00h,00h,00h
unk_8e2690:
db 03h,00h,00h,00h
unk_8e2694:
db 01h,00h,00h,00h
__rxHeapInitialSize:
db 00h,010h,00h,00h
__rxPipelineMaxNodes:
db 040h,00h,00h,00h
__rxPipesFreeListBlockSize:
db 040h,00h,00h,00h
__rxPipesFreeListPreallocBlocks:
db 01h,00h,00h,00h
__rwFrameListDirtyListUpdate:
db 01h,00h,00h,00h
__rwPluginRegFreeListBlockSize:
db 040h,00h,00h,00h
__rwPluginRegListPreallocBlocks:
db 01h,00h,00h,00h
aHeapResizedFrom:
db 048h,065h,061h,070h,020h,072h,065h,073h,069h,07Ah,065h,064h,020h,066h,072h,06Fh
db 06Dh,020h,025h,064h,020h,074h,06Fh,020h,025h,064h,020h,062h,079h,074h,065h,073h
db 00h,00h,00h,00h
unk_8e26d8:
db 010h,00h,00h,00h
unk_8e26dc:
db 01h,00h,00h,00h
unk_8e26e0:
db 06h,00h,00h,00h
unk_8e26e4:
db 041h,04Dh,044h,020h
unk_8e26e8:
db 034h,038h,036h,00h
unk_8e26ec:
db 041h,04Dh,044h,020h
unk_8e26f0:
db 04Bh,036h,020h,049h
unk_8e26f4:
db 049h,049h
unk_8e26f6:
db 00h,00h
unk_8e26f8:
db 041h,04Dh,044h,020h
unk_8e26fc:
db 04Bh,036h,020h,032h
unk_8e2700:
db 00h,00h,00h,00h
unk_8e2704:
db 041h,04Dh,044h,020h
unk_8e2708:
db 04Bh,036h
unk_8e270a:
db 00h,00h
unk_8e270c:
db 041h,04Dh,044h,020h
unk_8e2710:
db 04Bh,035h
unk_8e2712:
db 00h,00h
unk_8e2714:
db 041h,04Dh,044h,020h
unk_8e2718:
db 044h,075h,072h,06Fh
unk_8e271c:
db 06Eh,00h,00h,00h
unk_8e2720:
db 041h,04Dh,044h,020h
unk_8e2724:
db 041h,074h,068h,06Ch
unk_8e2728:
db 06Fh,06Eh
unk_8e272a:
db 00h,00h
aAmdIsbetter:
db 041h,04Dh,044h,020h,049h,053h,042h,045h,054h,054h,045h,052h,00h,00h,00h,00h
aAuthenticamd_0:
db 041h,075h,074h,068h,065h,06Eh,074h,069h,063h,041h,04Dh,044h,00h,00h,00h,00h
unk_8e274c:
db 049h,06Eh,074h,065h
unk_8e2750:
db 06Ch,020h,050h,065h
unk_8e2754:
db 06Eh,074h,069h,075h
unk_8e2758:
db 06Dh,020h,034h,00h
aIntelPentiumIi:
db 049h,06Eh,074h,065h,06Ch,020h,050h,065h,06Eh,074h,069h,075h,06Dh,020h,049h,049h
db 049h,020h,058h,065h,06Fh,06Eh,00h,00h
unk_8e2774:
db 049h,06Eh,074h,065h
unk_8e2778:
db 06Ch,020h,050h,065h
unk_8e277c:
db 06Eh,074h,069h,075h
unk_8e2780:
db 06Dh,020h,049h,049h
unk_8e2784:
db 049h,00h,00h,00h
unk_8e2788:
db 049h,06Eh,074h,065h
unk_8e278c:
db 06Ch,020h,043h,065h
unk_8e2790:
db 06Ch,065h,072h,06Fh
unk_8e2794:
db 06Eh,00h,00h,00h
unk_8e2798:
db 049h,06Eh,074h,065h
unk_8e279c:
db 06Ch,020h,050h,065h
unk_8e27a0:
db 06Eh,074h,069h,075h
unk_8e27a4:
db 06Dh,020h,049h,049h
unk_8e27a8:
db 00h,00h,00h,00h
unk_8e27ac:
db 049h,06Eh,074h,065h
unk_8e27b0:
db 06Ch,020h,050h,065h
unk_8e27b4:
db 06Eh,074h,069h,075h
unk_8e27b8:
db 06Dh,020h,050h,072h
unk_8e27bc:
db 06Fh,00h,00h,00h
unk_8e27c0:
db 049h,06Eh,074h,065h
unk_8e27c4:
db 06Ch,020h,050h,065h
unk_8e27c8:
db 06Eh,074h,069h,075h
unk_8e27cc:
db 06Dh,020h,04Dh,04Dh
unk_8e27d0:
db 058h,00h,00h,00h
unk_8e27d4:
db 049h,06Eh,074h,065h
unk_8e27d8:
db 06Ch,020h,050h,065h
unk_8e27dc:
db 06Eh,074h,069h,075h
unk_8e27e0:
db 06Dh,00h,00h,00h
unk_8e27e4:
db 049h,06Eh,074h,065h
unk_8e27e8:
db 06Ch,020h,034h,038h
unk_8e27ec:
db 036h,00h,00h,00h
aGenuineintel_0:
db 047h,065h,06Eh,075h,069h,06Eh,065h,049h,06Eh,074h,065h,06Ch,00h,00h,00h,00h
aMicrosoftWindowsMill:
db 04Dh,069h,063h,072h,06Fh,073h,06Fh,066h,074h,020h,057h,069h,06Eh,064h,06Fh,077h
db 073h,020h,04Dh,069h,06Ch,06Ch,065h,06Eh,06Eh,069h,075h,06Dh,020h,045h,064h,069h
db 074h,069h,06Fh,06Eh,00h,00h,00h,00h
aSe:
db 053h,045h,020h,00h
aMicrosoftWindows98:
db 04Dh,069h,063h,072h,06Fh,073h,06Fh,066h,074h,020h,057h,069h,06Eh,064h,06Fh,077h
db 073h,020h,039h,038h,020h,00h,00h,00h
aOsr2:
db 04Fh,053h,052h,032h,020h,00h,00h,00h
aMicrosoftWindows95:
db 04Dh,069h,063h,072h,06Fh,073h,06Fh,066h,074h,020h,057h,069h,06Eh,064h,06Fh,077h
db 073h,020h,039h,035h,020h,00h,00h,00h
aServicePackD:
db 053h,065h,072h,076h,069h,063h,065h,020h,050h,061h,063h,06Bh,020h,025h,064h,00h
aServicePackD_D:
db 053h,065h,072h,076h,069h,063h,065h,020h,050h,061h,063h,06Bh,020h,025h,064h,02Eh
db 025h,064h,00h,00h
aD_D:
db 025h,064h,02Eh,025h,064h,020h,00h,00h
aMicrosoftWindowsNt:
db 04Dh,069h,063h,072h,06Fh,073h,06Fh,066h,074h,020h,057h,069h,06Eh,064h,06Fh,077h
db 073h,020h,04Eh,054h,020h,00h,00h,00h
aMicrosoftWindows2000:
db 04Dh,069h,063h,072h,06Fh,073h,06Fh,066h,074h,020h,057h,069h,06Eh,064h,06Fh,077h
db 073h,020h,032h,030h,030h,030h,020h,00h
aMicrosoftWindowsXp:
db 04Dh,069h,063h,072h,06Fh,073h,06Fh,066h,074h,020h,057h,069h,06Eh,064h,06Fh,077h
db 073h,020h,058h,050h,020h,00h,00h,00h
aMicrosoftWindows_net:
db 04Dh,069h,063h,072h,06Fh,073h,06Fh,066h,074h,020h,057h,069h,06Eh,064h,06Fh,077h
db 073h,020h,02Eh,04Eh,045h,054h,020h,053h,065h,072h,076h,065h,072h,020h,032h,030h
db 030h,033h,020h,066h,061h,06Dh,069h,06Ch,079h,02Ch,020h,00h,00h,00h,00h,00h
aImminstance_csl:
db 049h,06Dh,06Dh,049h,06Eh,073h,074h,061h,06Eh,063h,065h,02Eh,063h,073h,06Ch,00h
unk_8e2918:
dd offset aImminstance_csl
dd offset sub_80e970
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
aNoded3d9submitnoligh:
db 06Eh,06Fh,064h,065h,044h,033h,044h,039h,053h,075h,062h,06Dh,069h,074h,04Eh,06Fh
db 04Ch,069h,067h,068h,074h,02Eh,063h,073h,06Ch,00h,00h,00h,00h,00h,00h,00h
unk_8e2978:
dd offset aNoded3d9submitnoligh
dd offset sub_80e270
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
__rpMatFXMaterialDataFreeListBlockSize:
db 080h,00h,00h,00h
__rpMatFXMaterialDataFreeListPreallocBlocks:
db 01h,00h,00h,00h
unk_8e29c0:
db 01h,00h,00h,00h
unk_8e29c4:
db 01h,00h,00h,00h
?texMat@?1??ApplyAnimTextureMatrix@@9@9:
db 00h,00h,00h,00h
unk_8e29cc:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8e29d8:
db 00h,00h,00h,00h
unk_8e29dc:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8e29e8:
db 00h,00h,00h,00h
unk_8e29ec:
db 00h,00h,00h,00h,00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
_DATA ends
end
