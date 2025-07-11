#include "types.h"
#include "cub3d.h"

int shade_color(int color, int side)
{
    if (side == 1)
        return (color >> 1) & 0x7F7F7F;
    return color;
}
