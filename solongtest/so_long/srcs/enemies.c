#include "so_long.h"

static void	move_enemy(t_game *game, t_enemy *e)
{
	char	next;

	next = game->map[e->y + e->dy][e->x + e->dx];
	if (next == 'P')
		lose_game(game);
	else if (next == '0')
	{
		game->map[e->y][e->x] = '0';
		e->x += e->dx;
		e->y += e->dy;
		game->map[e->y][e->x] = 'X';
	}
	else
	{
		e->dx = -e->dx;
		e->dy = -e->dy;
	}
}

int	update_enemies(void *param)
{
	t_game	*game;
	int		i;

	game = (t_game *)param;
	if (game->state != STATE_PLAY)
		return (0);
	game->frame++;
	if (game->frame % ENEMY_SPEED != 0)
		return (0);
	i = 0;
	while (i < game->enemy_count)
	{
		move_enemy(game, &game->enemies[i]);
		i++;
	}
	render_map(game);
	return (0);
}

static int	count_enemies(char **map)
{
	int	x;
	int	y;
	int	n;

	n = 0;
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'X')
				n++;
			x++;
		}
		y++;
	}
	return (n);
}

static void	set_dir(t_game *game, t_enemy *e)
{
	e->dx = 0;
	e->dy = 0;
	if (game->map[e->y][e->x + 1] == '0'
		|| game->map[e->y][e->x - 1] == '0')
		e->dx = 1;
	else if (game->map[e->y + 1][e->x] == '0'
		|| game->map[e->y - 1][e->x] == '0')
		e->dy = 1;
}

static void	fill_enemies(t_game *game)
{
	int	x;
	int	y;
	int	i;

	i = 0;
	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'X')
			{
				game->enemies[i].x = x;
				game->enemies[i].y = y;
				set_dir(game, &game->enemies[i]);
				i++;
			}
			x++;
		}
		y++;
	}
}

void	init_enemies(t_game *game)
{
	game->enemy_count = count_enemies(game->map);
	if (game->enemy_count == 0)
		return ;
	game->enemies = malloc(sizeof(t_enemy) * game->enemy_count);
	if (!game->enemies)
	{
		ft_error("Error: malloc failed");
		close_window(game);
	}
	fill_enemies(game);
}