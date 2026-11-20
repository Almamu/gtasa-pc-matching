.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _timerFunction
public timerDef
public _renderTimerPauseTimeLow
public _renderTimerPauseTimeHigh
public _renderStartTimeLow
public _renderStartTimeHigh
public _enableTimedebug
public _renderTimerPauseCount
public _ZN6CTimer11m_CodePauseE
public _ZN6CTimer11m_UserPauseE
public _ZN6CTimer14m_FrameCounterE
public _ZN6CTimer8game_FPSE
public _ZN6CTimer15ms_fOldTimeStepE
public _ZN6CTimer22ms_fTimeStepNonClippedE
public _ZN6CTimer12ms_fTimeStepE
public _ZN6CTimer19ms_fSlowMotionScaleE
public _ZN6CTimer13ms_fTimeScaleE
public _ZN6CTimer40m_snPreviousTimeInMillisecondsNonClippedE
public _ZN6CTimer33m_snPPPPreviousTimeInMillisecondsE
public _ZN6CTimer32m_snPPPreviousTimeInMillisecondsE
public _ZN6CTimer31m_snPPreviousTimeInMillisecondsE
public _ZN6CTimer30m_snPreviousTimeInMillisecondsE
public _ZN6CTimer31m_snTimeInMillisecondsPauseModeE
public CTimer__m_snTimeInMillisecondsNonClipped
public _ZN6CTimer22m_snTimeInMillisecondsE
public _ZN6CTimer17bSlowMotionActiveE
public _ZN6CTimer21bSkipProcessThisFrameE
_BSS segment byte public use32 'BSS'
_timerFunction:
db 4 dup (?)
timerDef:
db 4 dup (?)
_renderTimerPauseTimeLow:
db 4 dup (?)
_renderTimerPauseTimeHigh:
db 4 dup (?)
_renderStartTimeLow:
db 4 dup (?)
_renderStartTimeHigh:
db 4 dup (?)
_enableTimedebug:
db 4 dup (?)
_renderTimerPauseCount:
db 4 dup (?)
_ZN6CTimer11m_CodePauseE:
db 1 dup (?)
_ZN6CTimer11m_UserPauseE:
db 3 dup (?)
_ZN6CTimer14m_FrameCounterE:
db 4 dup (?)
_ZN6CTimer8game_FPSE:
db 4 dup (?)
_ZN6CTimer15ms_fOldTimeStepE:
db 4 dup (?)
_ZN6CTimer22ms_fTimeStepNonClippedE:
db 4 dup (?)
_ZN6CTimer12ms_fTimeStepE:
db 4 dup (?)
_ZN6CTimer19ms_fSlowMotionScaleE:
db 4 dup (?)
_ZN6CTimer13ms_fTimeScaleE:
db 4 dup (?)
_ZN6CTimer40m_snPreviousTimeInMillisecondsNonClippedE:
db 4 dup (?)
_ZN6CTimer33m_snPPPPreviousTimeInMillisecondsE:
db 4 dup (?)
_ZN6CTimer32m_snPPPreviousTimeInMillisecondsE:
db 4 dup (?)
_ZN6CTimer31m_snPPreviousTimeInMillisecondsE:
db 4 dup (?)
_ZN6CTimer30m_snPreviousTimeInMillisecondsE:
db 4 dup (?)
_ZN6CTimer31m_snTimeInMillisecondsPauseModeE:
db 4 dup (?)
CTimer__m_snTimeInMillisecondsNonClipped:
db 4 dup (?)
_ZN6CTimer22m_snTimeInMillisecondsE:
db 4 dup (?)
_ZN6CTimer17bSlowMotionActiveE:
db 1 dup (?)
_ZN6CTimer21bSkipProcessThisFrameE:
db 3 dup (?)
_BSS ends
end
