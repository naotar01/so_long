#include "so_long.h"

int	is_rectangular(char **map)
{
	if (is_rectangular_x(map) != 0 || is_rectangular_y(map) != 0)
		return (ft_error("Map is not rectangular"));
	return (0);
}

int	has_valid_walls(char **map)
{
	int	y;
	int	x;
	int	width;
	int	height;

	if (!map || !map[0])
		return (ft_error("Map is empty"));
	height = 0;
	while (map[height])
		height++;
	width = ft_strlen(map[0]);
	y = -1;
	while (++y < height)
	{
		if (map[y][0] != '1' || map[y][width - 1] != '1')
			return (ft_error("Map is not properly enclosed by walls"));
	}
	x = -1;
	while (++x < width)
	{
		if (map[0][x] != '1' || map[height - 1][x] != '1')
			return (ft_error("Map is not properly enclosed by walls"));
	}
	return (0);
}

int	validate_content(char **map, int *player, int *exit, int *collectible, int *enemy)
{
	int	y;
	int	x;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'P')
				(*player)++;
			else if (map[y][x] == 'E')
				(*exit)++;
			else if (map[y][x] == 'C')
				(*collectible)++;
			else if (map[y][x] == 'X')
				(*enemy)++;
			else if (map[y][x] != '0' && map[y][x] != '1')
				return (ft_error("Invalid map content"));
			x++;
		}
		y++;
	}
	return (0);
}

int	is_valid_map(char **map)
{
	int	player;
	int	exit;
	int	collectible;
	int	enemy;

	if (!map)
		return (ft_error("Map is NULL"));
	player = 0;
	exit = 0;
	collectible = 0;
	enemy = 0;
	if (validate_content(map, &player, &exit, &collectible, &enemy) != 0)
		return (1);
	if (player != 1 || exit != 1 || collectible < 1 || enemy < 1)
		return (ft_error("Map must have 1 player/1 exit/least 1 collectible/least 1 enemy"));
	return (0);
}

int	check_map_validity(char **map)
{
	if (is_rectangular(map) != 0)
		return (1);
	if (has_valid_walls(map) != 0)
		return (1);
	if (!is_valid_map(map))
		return (1);
	return (0);
}
