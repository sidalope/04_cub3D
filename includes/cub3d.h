/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 12:09:49 by abisiani          #+#    #+#             */
/*   Updated: 2026/12/02 14:14:07 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define WIN_WIDTH 600
# define WIN_HEIGHT 400
# define ERR_MALLOC "Malloc failure"
# define ERR_READ "Read failure"
# define ERR_USEAGE "Useage: ./cub3d <path>/<map name>.cub"
# define ERR_MLX_INIT "mlx initialisation failure"
# define ERR_MLX_WIN "mlx window initialisation failure"
# define ERR_MLX_IMG "mlx_new_image failed"
# define ERR_FILEOP "Cannot open file"
# define ERR_DOUBLE_CONFIG "Setting already exists. Error on line"
# define ERR_CONFIG_MISSING "Missing config line"
# define ERR_CONFIG_UNKNOWN "Unknown config line"
# define ERR_CONFIG_UNKNOWN "Unknown config line"
# define ERR_INVALID_COLOUR_CONFIG "Malformed .cub colour config. Error on line"
# define ERR_TEX_EXT "Texture must be an .xpm file"
# define ERR_MAP_NONE "No map found"
# define ERR_MAP_CHAR "Invalid character in map. Error on line"
# define ERR_MAP_PLAYERS "Map must contain exactly one player"
# define ERR_MAP_OPEN "Map is not enclosed by walls. Error on line"
# define ERR_MAP_SIZE "Map must be at least 3x3"
# define ERR_MAP_TRAILING "Unexpected content after map"
# define ERR_XPM_HEADER "XPM: invalid header"
# define ERR_XPM_COLOUR_LINE "XPM: invalid colour line"
# define ERR_XPM_COLOUR_COUNT "XPM: colour count does not match header"
# define ERR_XPM_ROW_LEN "XPM: pixel row length does not match header"
# define ERR_XPM_ROW_COUNT "XPM: pixel row count does not match header"
# define ERR_XPM_LOAD "XPM: could not load texture"

# define KEY_ESC 65307
# define FOV 0.66
# define KEY_W 119
# define KEY_S 115
# define MOVE_SPEED 0.1
# define KEY_A 97
# define KEY_D 100
# define MARGIN 0.2
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define ROT_SPEED 0.25
# define XPM_MAX 10000

# include <stdio.h>
# include <errno.h>
# include <unistd.h>
# include <fcntl.h>
# include "libft.h"
# include "mlx.h"
# include <math.h>

typedef enum e_config_line
{
	EMPTY_LINE = -2,
	INVALID_LINE = -1,
	NO_LINE,
	SO_LINE,
	WE_LINE,
	EA_LINE,
	F_LINE,
	C_LINE,
}	t_config_line;

typedef enum e_side
{
	N,
	S,
	W,
	E
}	t_side;


typedef struct s_config
{
	char	**map;
	int		map_w;
	int		map_h;
	int		spawn_x;
	int		spawn_y;
	t_side	spawn_dir;
	char	*tex[4];
	int		floor_color;
	int		ceil_color;
	char	*config_buf;
	t_list	*map_lines;
}	t_config;

/* rendering side */
typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_ray
{
	double	dir_x;
	double	dir_y;
	double	delta_x;
	double	delta_y;
	double	side_dist_x;
	double	side_dist_y;
	double	perp_dist;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
}	t_ray;

typedef struct	s_col
{
	t_img	*tex;
	int		line_h;
	int		start;
	int		end;
	int		tex_x;
	double	step;
	double	tex_pos;
}	t_col;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		screen;
	t_player	player;
	t_config	config;
	t_img		tex[4];
	int			cub_fd;
}	t_game;

// Error handling
void			exit_error(t_game *game, char *context, char *error_code);
void			exit_syserror(t_game *game, char *context, char *error_id);

// Utils
void			clean_up(t_game *game);
int				ft_atoi_cub3d(const char *str);
int				is_whitespace(char c);
char			*skip_whitespace(char *str);
void			strip_newline(char *str);
void			strip_space_and_newl(char *str);

// Initialisation
void			init(t_game *game, char *cub_file);
void			init_mlx(t_game	*game);
void			init_screen(t_game *game);
void			parse_cub_file(t_game *game);
void			parse_configs(t_game *game, int fd);
void			parse_map(t_game *game, int fd);
void			parse_colour(t_game *game, char *rgb, int index);
void			validate_textures(t_game *game);
void			validate_xpm(t_game *game, int fd);
void			validate_map(t_game *game);

// Rendering
void			put_pixel(t_img *img, int x, int y, int color);
int				render_frame(t_game *game);
int				key_press(int keycode, t_game *game);
int				close_game(t_game *game);
void			init_player(t_game *game);
void			cast_ray(t_game *g, t_ray *r, int x);
void			draw_walls(t_game *g);
void			move_player(t_game *g, int key);
void			rotate_player(t_player *p, double angle);
void			load_textures(t_game *game);
unsigned int	get_tex_pixel(t_img *tex, int x, int y);

// Debugging utils
void			debug_print_configs(t_game *game);
void			debug_print_llist(t_list **list);

#endif
