#pragma once

#include "../common/Vec.h"

class Light
{
public:
    enum class LightType
    {
        Ambient,
        Point,
        Directional
    };

    LightType light_type;
    float intensity;
    Vec3f position;

    Light(LightType light_type, float intensity, const Vec3f &position = {0, 0, 0}) : light_type(light_type),
                                                                                      intensity(intensity),
                                                                                      position(position)
    {
    }
};