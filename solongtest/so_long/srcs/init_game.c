#include "so_long.h"

void	init_game(t_game *game, char *map_file)
{
	init_mlx_and_map(game, map_file);
	game->total_collectibles = count_collectibles(game->map);
	game->collectibles = 0;
	game->enemies = NULL;
	game->enemy_count = 0;
	game->exit_reached = 0;
	game->frame = 0;
	game->state = STATE_PLAY;
	load_textures(game);
	init_enemies(game);
	find_player_position(game);
	game->lives = START_LIVES;
	game->start_x = game->player.x;
	game->start_y = game->player.y;
	game->invincible_until = 0;
	render_map(game);
}

void	init_mlx_and_map(t_game *game, char *map_file)
{
	game->move_count = 0;
	game->mlx = mlx_init();
	if (!game->mlx)
	{
		ft_error("Error: Failed to initialize MLX");
		exit(EXIT_FAILURE);
	}
	game->map = load_map(map_file);
	if (!game->map)
	{
		ft_error("Error: Failed to load the map");
		exit(EXIT_FAILURE);
	}
	game->width = get_map_width(game->map);
	game->height = get_map_height(game->map);
	game->window = mlx_new_window(game->mlx, game->width * TILE_SIZE,
			game->height * TILE_SIZE, "So_long");
	if (!game->window)
	{
		ft_error("Error: Failed to create window");
		exit(EXIT_FAILURE);
	}
	mlx_do_key_autorepeaton(game->mlx);
}
