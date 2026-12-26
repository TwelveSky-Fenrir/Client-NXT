#pragma once

static const float fradian = (D3DX_PI / 180.0f);
static const float fagree = (180.0f / D3DX_PI);

//https://stackoverflow.com/a/554215
inline static double round(double number)
{
    return number < 0.0 ? ceil(number - 0.5) : floor(number + 0.5);
}
inline static float roundf(float number)
{
    return number < 0.0f ? ceilf(number - 0.5f) : floorf(number + 0.5f);
}
