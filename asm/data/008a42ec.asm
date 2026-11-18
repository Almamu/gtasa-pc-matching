.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern IntroRectangles_init:near
extern IntroTextLines_init:near
extern sub_84a660:near
extern sub_84a680:near
extern sub_84a6a0:near
extern sub_84a6c0:near
extern sub_84a6e0:near
extern sub_84a700:near
extern sub_84a720:near
extern sub_84a7e0:near
extern sub_84a800:near
extern sub_84a820:near
extern sub_84a840:near
extern sub_84a860:near
extern sub_84a880:near
extern textures_init:near
extern unknown_libname_128:near
_DATA segment byte public use32 'DATA'
dd offset sub_84a660
dd offset sub_84a680
dd offset sub_84a6a0
dd offset sub_84a6c0
dd offset sub_84a6e0
dd offset sub_84a700
dd offset sub_84a720
dd offset unknown_libname_128
dd offset IntroTextLines_init
dd offset IntroRectangles_init
dd offset textures_init
dd offset sub_84a7e0
dd offset sub_84a800
dd offset sub_84a820
dd offset sub_84a840
dd offset sub_84a860
dd offset sub_84a880
_DATA ends
end
