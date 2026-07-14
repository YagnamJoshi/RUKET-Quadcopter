#ifndef MIXER_CONFIG_H
#define MIXER_CONFIG_H

#include "ESCConfig.h"

/*
============================================================
                    Mixer Direction Signs
============================================================

Change these if the drone responds in the wrong direction.

Roll:
+1 = Normal
-1 = Reverse

Pitch:
+1 = Normal
-1 = Reverse

Yaw:
+1 = Normal
-1 = Reverse
*/

#define MIXER_ROLL_SIGN      1
#define MIXER_PITCH_SIGN     1
#define MIXER_YAW_SIGN       1

/*
============================================================
                    Mixer Output Limits
============================================================

These define the minimum and maximum motor outputs
produced by the mixer.

Initially they match the ESC limits but are separated
so the mixer remains independent of future ESC changes.
*/

#define MIXER_MIN_OUTPUT     ESC_IDLE
#define MIXER_MAX_OUTPUT     ESC_MAX

#endif