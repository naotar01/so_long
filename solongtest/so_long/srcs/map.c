#include "so_long.h"

char	**load_map(char *map)
{
	char	*all_lines;
	char	**map_array;
	int		fd;

	fd = open(map, O_RDONLY);
	if (fd < 0)
		ft_error("Unable to open the map file");
	all_lines = read_map_file(fd);
	close(fd);
	if (!all_lines || all_lines[0] == '\0')
	{
		free(all_lines);
		ft_error("Map is empty");
	}
	map_array = ft_split(all_lines, '\n');
	free(all_lines);
	return (map_array);
}

char	*read_map_file(int fd)
{
	char	*line;
	char	*all_lines;
	char	*temp;

	all_lines = ft_strdup("");
	if (!all_lines)
		ft_error("Memory allocation failed");
	line = get_next_line(fd);
	while (line)
	{
		temp = ft_strjoin(all_lines, line);
		free(all_lines);
		if (!temp)
		{
			free(line);
			ft_error("Memory allocation failed");
		}
		all_lines = temp;
		free(line);
		line = get_next_line(fd);
	}
	return (all_lines);
}

void	free_map(char **map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

int	get_map_width(char **map)
{
	int	width;

	width = 0;
	while (map[0][width] != '\0')
		width++;
	return (width);
}

int	get_map_height(char **map)
{
	int	height;

	height = 0;
	while (map[height])
		height++;
	return (height);
}
