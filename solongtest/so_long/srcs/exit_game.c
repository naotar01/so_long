#include "so_long.h"

int	close_window(void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (game->textures.wall)
		mlx_destroy_image(game->mlx, game->textures.wall);
	if (game->textures.floor)
		mlx_destroy_image(game->mlx, game->textures.floor);
	if (game->textures.player)
		mlx_destroy_image(game->mlx, game->textures.player);
	if (game->textures.exit)
		mlx_destroy_image(game->mlx, game->textures.exit);
	if (game->textures.collectible)
		mlx_destroy_image(game->mlx, game->textures.collectible);
	if (game->textures.enemy)
		mlx_destroy_image(game->mlx, game->textures.enemy);
	if (game->window)
		mlx_destroy_window(game->mlx, game->window);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	free(game->enemies);
	ft_free_split(game->map);
	exit(0);
	return (0);
}

int	count_collectibles(char **map)
{
	int	x;
	int	y;
	int	total_collectibles;

	total_collectibles = 0;
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'C')
			{
				total_collectibles++;
			}
			x++;
		}
		y++;
	}
	return (total_collectibles);
}

void	collect_item(t_game *game)
{
	game->collectibles++;
}

void	check_exit(t_game *game)
{
	if (game->collectibles == game->total_collectibles)
	{
		game->state = STATE_WON;
		render_map(game);
	}
}
