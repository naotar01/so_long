#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
	{
		ft_error("Usage: ./so_long <map_file>");
		return (1);
	}
	check_file(argv[1]);
	init_game(&game, argv[1]);
	if (!check_map_validity(game.map))
	{
		close_window(&game);
		return (1);
	}
	if (!is_valid_path(&game))
	{
		ft_error("no valid path is found!");
		close_window(&game);
		return (1);
	}
	mlx_hook(game.window, 17, 0, close_window, &game);
	mlx_key_hook(game.window, key_hook, &game);
	mlx_loop_hook(game.mlx, update_enemies, &game);
	mlx_loop(game.mlx);
	ft_free_split(game.map);
	return (0);
}
