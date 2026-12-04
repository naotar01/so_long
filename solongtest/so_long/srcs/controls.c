#include "so_long.h"

void	move_up(t_game *game)
{
	if (game->map[game->player.y - 1][game->player.x] != '1')
	{
		if (game->map[game->player.y - 1][game->player.x] == 'E'
			&& game->collectibles != game->total_collectibles)
		{
			ft_printf("You must collect all items before exiting.\n");
			return ;
		}
		if (game->map[game->player.y - 1][game->player.x] == 'E' &&
			game->collectibles == game->total_collectibles)
			check_exit(game);
		if (game->map[game->player.y - 1][game->player.x] == 'C')
			collect_item(game);
		game->map[game->player.y][game->player.x] = '0';
		game->player.y -= 1;
		game->map[game->player.y][game->player.x] = 'P';
		render_map(game);
		display_moves(game);
	}
}

void	move_down(t_game *game)
{
	if (game->map[game->player.y + 1][game->player.x] != '1')
	{
		if (game->map[game->player.y + 1][game->player.x] == 'E'
			&& game->collectibles != game->total_collectibles)
		{
			ft_printf("You must collect all items before exiting.\n");
			return ;
		}
		if (game->map[game->player.y + 1][game->player.x] == 'E'
			&& game->collectibles == game->total_collectibles)
			check_exit(game);
		if (game->map[game->player.y + 1][game->player.x] == 'C')
			collect_item(game);
		game->map[game->player.y][game->player.x] = '0';
		game->player.y += 1;
		game->map[game->player.y][game->player.x] = 'P';
		render_map(game);
		display_moves(game);
	}
}

void	move_left(t_game *game)
{
	if (game->map[game->player.y][game->player.x - 1] != '1')
	{
		if (game->map[game->player.y][game->player.x - 1] == 'E'
			&& game->collectibles != game->total_collectibles)
		{
			ft_printf("You must collect all items before exiting.\n");
			return ;
		}
		if (game->map[game->player.y][game->player.x - 1] == 'E'
			&& game->collectibles == game->total_collectibles)
			check_exit(game);
		if (game->map[game->player.y][game->player.x - 1] == 'C')
			collect_item(game);
		game->map[game->player.y][game->player.x] = '0';
		game->player.x -= 1;
		game->map[game->player.y][game->player.x] = 'P';
		render_map(game);
		display_moves(game);
	}
}

void	move_right(t_game *game)
{
	if (game->map[game->player.y][game->player.x + 1] != '1')
	{
		if (game->map[game->player.y][game->player.x + 1] == 'E'
			&& game->collectibles != game->total_collectibles)
		{
			ft_printf("You must collect all items before exiting.\n");
			return ;
		}
		if (game->map[game->player.y][game->player.x + 1] == 'E'
			&& game->collectibles == game->total_collectibles)
			check_exit(game);
		if (game->map[game->player.y][game->player.x + 1] == 'C')
			collect_item(game);
		game->map[game->player.y][game->player.x] = '0';
		game->player.x += 1;
		game->map[game->player.y][game->player.x] = 'P';
		render_map(game);
		display_moves(game);
	}
}

int	key_hook(int keycode, void *param)
{
	t_game	*game;

	game = (t_game *)param;	
	if (keycode == ESC_KEY)
		close_window(game);
	if (game->state != STATE_PLAY)
		return (0);
	else if (keycode == W_KEY)
		handle_movement(keycode, game, game->player.x, game->player.y - 1);
	else if (keycode == S_KEY)
		handle_movement(keycode, game, game->player.x, game->player.y + 1);
	else if (keycode == A_KEY)
		handle_movement(keycode, game, game->player.x - 1, game->player.y);
	else if (keycode == D_KEY)
		handle_movement(keycode, game, game->player.x + 1, game->player.y);
	return (0);
}
