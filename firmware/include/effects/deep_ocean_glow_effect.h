#pragma once
#include "effects/effect.h"
class DeepOceanGlowEffect : public Effect { public: using Effect::Effect; void render(uint32_t now) override; };
