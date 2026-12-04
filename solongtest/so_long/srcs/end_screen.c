#include "so_long.h"

static void	draw_banner(t_game *g, int w, int h)
{
	int	x;
	int	y;
	int	x0;
	int	y0;

	x0 = (g->width * TILE_SIZE - w) / 2;
	y0 = (g->height * TILE_SIZE - h) / 2;
	y = y0;
	while (y < y0 + h)
	{
		x = x0;
		while (x < x0 + w)
		{
			mlx_pixel_put(g->mlx, g->window, x, y, 0x000000);
			x++;
		}
		y++;
	}
}

static void	center_text(t_game *g, int y, int color, char *s)
{
	int	x;

	x = (g->width * TILE_SIZE - (int)ft_strlen(s) * 6) / 2;
	mlx_string_put(g->mlx, g->window, x, y, color, s);
}

void	draw_end_screen(t_game *g)
{
	int	cy;

	cy = g->height * TILE_SIZE / 2;
	draw_banner(g, 260, 100);
	if (g->state == STATE_WON)
		center_text(g, cy - 15, 0x00FF00, "YOU WON!");
	else
		center_text(g, cy - 15, 0xFF0000, "GAME OVER");
	center_text(g, cy + 15, 0xFFFFFF, "Press ESC to quit");
}