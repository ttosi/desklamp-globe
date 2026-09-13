#pragma once
#include "effects/effect.h"
class PulseRingsEffect : public Effect { public: using Effect::Effect; void render(uint32_t now) override; };
