# Calls summed in one expression go in reverse declaration order

Family: order

**Symptom:** a sum of three calls, like `CTimeCycle::GetAmbientRed_BeforeBrightness() + GetAmbientGreen_BeforeBrightness()
+ GetAmbientBlue_BeforeBrightness()` in `CPhysical::GetLightingFromCol` (5447b0), calls them in another order than the
original's, and writing the sum in another order doesn't change ours at all: `R + G + B`, `G + R + B` and `B + R + G` all
called Blue, Green, Red.

**Try:** the order of the declarations. cl 13 called them in the reverse of the order they're declared in the class:
Blue, Green, Red with Red, Green, Blue declared, and Blue, Red, Green once Green was declared first, which matched
(#973, a FAKEMATCH until it's known which order the header really had).
