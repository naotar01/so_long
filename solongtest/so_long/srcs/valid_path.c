#include "so_long.h"

char	**copy_map(char **map, int width, int height)
{
	char	**new_map;
	int		i;
	int		j;

	new_map = malloc(sizeof(char *) * (height + 1));
	if (!new_map)
		return (NULL);
	i = 0;
	while (i < height)
	{
		new_map[i] = malloc(sizeof(char) * (width + 1));
		if (!new_map[i])
			return (free_map(new_map), NULL);
		j = 0;
		while (map[i][j])
		{
			new_map[i][j] = map[i][j];
			j++;
		}
		new_map[i][j] = '\0';
		i++;
	}
	new_map[i] = NULL;
	return (new_map);
}

void	flood_fill(char **map, int x, int y)
{
	if (!map || map[y][x] == '1' || map[y][x] == 'F')
		return ;
	map[y][x] = 'F';
	flood_fill(map, x + 1, y);
	flood_fill(map, x - 1, y);
	flood_fill(map, x, y + 1);
	flood_fill(map, x, y - 1);
}

int	is_valid_path(t_game *game)
{
	char	**map_copy;
	int		valid;

	map_copy = copy_map(game->map, game->width, game->height);
	if (!map_copy)
		return (0);
	flood_fill(map_copy, game->player.x, game->player.y);
	valid = check_path_validity(game, map_copy);
	free_map(map_copy);
	return (valid);
}

int	check_path_validity(t_game *game, char **map_copy)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->height)
	{
		j = 0;
		while (map_copy[i][j])
		{
			if ((game->map[i][j] == 'C' && map_copy[i][j] != 'F') ||
				(game->map[i][j] == 'E' && map_copy[i][j] != 'F'))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}
