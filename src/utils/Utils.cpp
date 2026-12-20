#include "utils/Utils.hpp"

namespace Utils
{
    float sign(float x)
    {
        if (x > 0)
            return 1.f;
        if (x < 0)
            return -1.f;
        return 0.f;
    }

    float abs(float x)
    {
        if (x >= 0)
            return x;
        else
            return -x;
    }

    float max(float x, float y)
    {
        if (x >= y)
            return x;
        else
            return y;
    }
    
    float min(float x, float y)
        {
        if (x >= y)
            return y;
        else
            return x;
    }
}
