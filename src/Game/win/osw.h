// Partial: declarations are added as decompiled units need them.
#pragma once

// PC only, not in Android's source: the name is the asm's label at 0x746070
bool isForegroundWindow();

// PC only, not in Android: the names are the asm's labels
class CGamma
{
public:
    int32 m_field0;  // 0x0: whether the device can do it
    float m_field4;  // 0x4
    float m_field8;  // 0x8: the last gamma set
    float m_fieldc;  // 0xc: the last gamma asked for
    // nothing in it, but gamma's initialiser (855fc0) hands atexit a bare ret (856c80), which only a destructor gives.
    // cl emits a copy of each in osw.cpp, as of every inline the file uses: 747160 and 747170, just ahead of init
    CGamma() {}
    ~CGamma() {}
    void init();
    void setGamma(float fGamma, bool bApply);
};
extern CGamma gamma;
