#include "cub3d.h"
#include <stdio.h>

void render_sprites_in_mirrors(t_data *data)
{
    int i, j, k;
    int mirror_x, mirror_y;

    printf("=== SPRITE MIRROR RENDERING START ===\n");
    fflush(stdout);
    
    if (!data || !data->map.grid)
    {
        printf("ERROR: render_sprites_in_mirrors called with NULL data!\n");
        return ;
    }
    
    printf("Player position: (%.2f, %.2f)\n", data->player.pos_x, data->player.pos_y);
    printf("Sprite count: %d, Enemy count: %d\n", data->sprite_count, data->enemy_count);
    printf("Map dimensions: %dx%d\n", data->map.width, data->map.height);
    
    printf("Sprites in data->sprites array:\n");
    for (i = 0; i < data->sprite_count; i++)
    {
        printf("  Sprite %d: type=%c, pos=(%.2f, %.2f), active=%s\n", 
            i, data->sprites[i].type, data->sprites[i].pos_x, data->sprites[i].pos_y,
            data->sprites[i].is_active ? "YES" : "NO");
    }
    
    for (i = 0; i < data->map.height; i++)
    {
        for (j = 0; j < data->map.width; j++)
        {
            if (data->map.grid[i][j] == 'M')
            {
                mirror_x = j;
                mirror_y = i;
                
                printf("\n*** FOUND MIRROR at (%d, %d) ***\n", mirror_x, mirror_y);

                for (k = 0; k < data->sprite_count; k++)
                {
                    printf("  Sprite %d at (%.2f, %.2f) - Active: %s\n", 
                        k, data->sprites[k].pos_x, data->sprites[k].pos_y,
                        data->sprites[k].is_active ? "YES" : "NO");
                    
                    if (data->sprites[k].is_active)
                    {
                        double virtual_x = 2 * mirror_x - data->sprites[k].pos_x;
                        double virtual_y = data->sprites[k].pos_y;
                        
                        printf("    -> Virtual position in mirror: (%.2f, %.2f)\n", virtual_x, virtual_y);
                        
                        if (virtual_x >= 0 && virtual_x < data->map.width && 
                            virtual_y >= 0 && virtual_y < data->map.height)
                        {
                            printf("    -> Mirror sprite is within map bounds - could be visible!\n");
                        }
                        else
                        {
                            printf("    -> Mirror sprite is outside map bounds\n");
                        }
                    }
                }
            }
        }
    }
    
    printf("=== END RENDERING SPRITES IN MIRRORS ===\n\n");
    fflush(stdout);
}
