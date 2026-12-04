#ifndef SO_LONG_H
# define SO_LONG_H

# include "./get_next_line.h"
# include "../mlx/mlx.h"
# include <X11/X.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>

# define ESC_KEY 65307
# define W_KEY 119
# define S_KEY 115
# define A_KEY 97
# define D_KEY 100
# define ENEMY_SPEED 50000
# define START_LIVES 3
# define INVINCIBLE_TICKS 80000

# define TILE_SIZE 50
# define STATE_PLAY 0
# define STATE_WON 1
# define STATE_LOST 2
# define TEXT_COLOR 0x000000

# define WALL_TEXTURE "textures/wall.xpm"
# define FLOOR_TEXTURE "textures/floor.xpm"
# define PLAYER_TEXTURE "textures/P.player.xpm"
# define EXIT_TEXTURE "textures/E.exit.xpm"
# define COLLECTIBLE_TEXTURE "textures/C.collectible.xpm"
# define ENEMY_TEXTURE "textures/enemy.xpm"

typedef struct s_player
{
	int	x;
	int	y;
}	t_player;

typedef struct s_textures
{
	void	*wall;
	void	*floor;
	void	*player;
	void	*exit;
	void	*collectible;
	void	*enemy;
}	t_textures;

typedef struct s_enemy
{
	int	x;
	int	y;
	int	dx;
	int	dy;
}	t_enemy;

typedef struct s_game
{
	void		*mlx;
	void		*window;
	t_player	player;
	char		**map;
	int			collectibles;
	int			total_collectibles;
	int			exit_reached;
	t_textures	textures;
	int			img_width;
	int			img_height;
	int			width;
	int			height;
	int			move_count;
	int			frame;
	t_enemy		*enemies;
	int			enemy_count;
	int			lives;
	int			start_x;
	int			start_y;
	int			invincible_until;
	int			state;
}	t_game;

int		ft_strcmp(const char *s1, const char *s2);
int		ft_error(char *message);
int		size(int n);
char	*ft_itoa(int n);
int		is_rectangular_y(char **map);
int		is_rectangular_x(char **map);
int		has_valid_walls(char **map);
int		validate_content(char **map, int *player, int *exit, int *collectible, int *enemy);
int		is_valid_map(char **map);
int		check_map_validity(char **map);
void	move_up(t_game *game);
void	move_down(t_game *game);
void	move_left(t_game *game);
void	move_right(t_game *game);
void	handle_movement(int keycode, t_game *game, int x, int y);
int		key_hook(int keycode, void *param);
char	**load_map(char *map);
char	*read_map_file(int fd);
void	free_map(char **map);
int		is_valid_filename(const char *filename);
void	check_file(const char *filename);
void	render_tile(t_game *game, int x, int y);
void	render_map(t_game *game);
int		close_window(void *param);
void	collect_item(t_game *game);
void	check_exit(t_game *game);
int		ft_printf(const char *str);
void	load_textures(t_game *game);
void	find_player_position(t_game *game);
void	display_moves(t_game *game);
int		get_map_width(char **map);
int		get_map_height(char **map);
int		count_collectibles(char **map);
void	init_game(t_game *game, char *map_file);
void	init_mlx_and_map(t_game *game, char *map_file);
void	*ft_memcpy(void *dest, const void *src, size_t t);
char	**ft_split(char const *str, char c);
int		ft_fill_split(char **s, char const *str, char c);
void	ft_free_split(char **split);
char	**copy_map(char **map, int width, int height);
int		is_valid_path(t_game *game);
int		check_path_validity(t_game *game, char **map_copy);
void	flood_fill(char **map, int x, int y);
void	lose_game(t_game *game);
int		update_enemies(void *param);
void	init_enemies(t_game *game);
void	lose_game(t_game *game);
void	draw_end_screen(t_game *g);
int		main(int argc, char **argv);

#endif