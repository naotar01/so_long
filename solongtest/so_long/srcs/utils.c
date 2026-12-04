#include "so_long.h"

int	ft_error(char *message)
{
	write(2, "Error\n", 6);
	write(2, message, ft_strlen(message));
	write(2, "\n", 1);
	exit(1);
	return (1);
}

int	ft_printf(const char *str)
{
	int	len;

	len = 0;
	while (str[len] != '\0')
		len++;
	write(1, str, len);
	return (len);
}

void	display_moves(t_game *game)
{
	char	*move_count_str;
	char	*lives_str;

	if (!game || !game->mlx || !game->window)
		return ;
	move_count_str = ft_itoa(game->move_count);
	if (!move_count_str)
	{
		return ;
	}
	mlx_string_put(game->mlx, game->window, 10, 10, TEXT_COLOR, "Moves: ");
	mlx_string_put(game->mlx, game->window, 70, 10, TEXT_COLOR, move_count_str);
	lives_str = ft_itoa(game->lives);
	if (lives_str)
	{
		mlx_string_put(game->mlx, game->window, 10, 30, TEXT_COLOR, "Lives: ");
		mlx_string_put(game->mlx, game->window, 70, 30, TEXT_COLOR, lives_str);
		free(lives_str);
	}
	free(move_count_str);
}

void	find_player_position(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'P')
			{
				game->player.x = x;
				game->player.y = y;
				return ;
			}
			x++;
		}
		y++;
	}
}

char	*ft_strdup(const char *src)
{
	char	*dest;
	size_t	i;
	size_t	len;

	if (!src)
		return (ft_strdup(""));
	len = ft_strlen(src);
	dest = malloc((len + 1) * sizeof(char));
	if (!dest)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}
