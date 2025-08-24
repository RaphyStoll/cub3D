#include "cub3d.h"

int is_door_passable(t_data *data, int x, int y)
{
    for (int i = 0; i < data->door_count; i++)
    {
        if (data->doors[i].x == x && data->doors[i].y == y)
            return (data->doors[i].open_percentage >= 0.99);
    }
    return 0;
}

void toggle_door(t_data *data)
{
    int door_index;
    if (is_adjacent_to_door(data, &door_index))
    {
        if (data->doors[door_index].open_percentage < 0.99)
            data->doors[door_index].open_percentage = 1.0;
        else
            data->doors[door_index].open_percentage = 0.0;
    }
}
