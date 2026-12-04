#include "so_long.h"

void	load_textures(t_game *game)
{
	game->textures.wall = mlx_xpm_file_to_image(game->mlx, WALL_TEXTURE,
			&game->img_width, &game->img_height);
	game->textures.floor = mlx_xpm_file_to_image(game->mlx, FLOOR_TEXTURE,
			&game->img_width, &game->img_height);
	game->textures.player = mlx_xpm_file_to_image(game->mlx, PLAYER_TEXTURE,
			&game->img_width, &game->img_height);
	game->textures.exit = mlx_xpm_file_to_image(game->mlx, EXIT_TEXTURE,
			&game->img_width, &game->img_height);
	game->textures.collectible = mlx_xpm_file_to_image(game->mlx,
			COLLECTIBLE_TEXTURE, &game->img_width, &game->img_height);
	game->textures.enemy = mlx_xpm_file_to_image(game->mlx,
			ENEMY_TEXTURE, &game->img_width, &game->img_height);
	if (!game->textures.wall || !game->textures.floor
		|| !game->textures.player || !game->textures.exit
		|| !game->textures.collectible || !game->textures.enemy)
	{
		ft_error("Error: Failed to load textures");
		exit(EXIT_FAILURE);
	}
}

void	render_tile(t_game *game, int x, int y)
{
	if (game->map[y][x] == '0')
		mlx_put_image_to_window(game->mlx, game->window,
			game->textures.floor, x * TILE_SIZE, y * TILE_SIZE);
	if (game->map[y][x] == '1')
		mlx_put_image_to_window(game->mlx, game->window,
			game->textures.wall, x * TILE_SIZE, y * TILE_SIZE);
	if (game->map[y][x] == 'P')
		mlx_put_image_to_window(game->mlx, game->window,
			game->textures.player, x * TILE_SIZE, y * TILE_SIZE);
	if (game->map[y][x] == 'C')
		mlx_put_image_to_window(game->mlx, game->window,
			game->textures.collectible, x * TILE_SIZE, y * TILE_SIZE);
	if (game->map[y][x] == 'E')
		mlx_put_image_to_window(game->mlx, game->window,
			game->textures.exit, x * TILE_SIZE, y * TILE_SIZE);
	if (game->map[y][x] == 'X')
	mlx_put_image_to_window(game->mlx, game->window,
		game->textures.enemy, x * TILE_SIZE, y * TILE_SIZE);
}

void	render_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			render_tile(game, x, y);
			x++;
		}
		y++;
	}
	display_moves(game);
	if (game->state != STATE_PLAY)
		draw_end_screen(game);
}

void	handle_movement(int keycode, t_game *game, int x, int y)
{
	char	next;

	next = game->map[y][x];
	if (next == '1' || (next == 'E'
			&& game->collectibles != game->total_collectibles))
		return ;
	game->move_count++;
	if (next == 'X')
	{
		lose_game(game);
		return;
	}
	if (keycode == W_KEY)
		move_up(game);
	else if (keycode == S_KEY)
		move_down(game);
	else if (keycode == A_KEY)
		move_left(game);
	else if (keycode == D_KEY)
		move_right(game);
}

static void	respawn(t_game *game)
{
	game->map[game->player.y][game->player.x] = '0';
	game->player.x = game->start_x;
	game->player.y = game->start_y;
	game->map[game->start_y][game->start_x] = 'P';
	game->invincible_until = game->frame + INVINCIBLE_TICKS;
}

void	lose_game(t_game *game)
{
	if (game->frame < game->invincible_until)
		return;
	game->lives--;
	if (game->lives <= 0)
	{
		game->state = STATE_LOST;
		render_map(game);
		return ;		
	}
	respawn(game);
}