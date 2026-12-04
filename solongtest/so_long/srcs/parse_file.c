#include "so_long.h"

int	is_valid_filename(const char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4 || ft_strcmp(filename + len - 4, ".ber") != 0)
		return (0);
	return (1);
}

void	check_file(const char *filename)
{
	int		fd;
	char	buffer;
	size_t	bytes_read;

	if (!is_valid_filename(filename))
		ft_error("Invalid file extension. The file must end with .ber.");
	fd = open(filename, O_RDONLY);
	if (fd == -1)
		ft_error("Could not open the file.");
	bytes_read = read(fd, &buffer, 1);
	if (bytes_read == 0)
	{
		close(fd);
		ft_error("The file is empty.");
	}
	close(fd);
}

int	is_rectangular_x(char **map)
{
	int	x;
	int	width;

	x = 0;
	if (!map || !map[0])
		return (ft_error("Error: Invalid map"));
	width = ft_strlen(map[0]);
	while (map[x])
	{
		if (ft_strlen(map[x]) != width)
			return (1);
		x++;
	}
	return (0);
}

int	is_rectangular_y(char **map)
{
	int	x;
	int	y;
	int	width;

	x = 0;
	width = -1;
	while (map[x])
	{
		y = 0;
		while (map[x][y])
			y++;
		if (width != -1 && y != width)
			return (1);
		if (width == -1)
			width = y;
		x++;
	}
	return (0);
}
