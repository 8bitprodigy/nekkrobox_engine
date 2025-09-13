

#pragma once

#include "../actor/xActLib.h"

//todo -- rename to actBatch

extern void resetActBatch(void);


extern void addSolidBatch(xActor * a);
extern void addAddBatch(xActor * a);
extern void addBlendBatch(xActor * a);

extern void addDecalBatch(xActor * a);
extern void addLightDecalBatch(xActor * a);


extern void renderSolidBatch(void);
extern void renderAddBatch(void);
extern void renderBlendBatch(void);

extern void renderDecalBatch(void);
extern void renderLightDecalBatch(void);
