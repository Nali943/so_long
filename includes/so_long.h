/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/05 16:20:26 by idjakovi          #+#    #+#             */
/*   Updated: 2024/10/22 16:56:02 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H
# define SIZE_TILE 90
# define WIN_NAME "so_long_Ilan"
# define WALL '1'
# define FLOOR '0'
# define START 'P'
# define EXIT 'E'
# define COLLECT 'C'
# define BOOL short int
# define TRUE 1
# define FALSE 0

# include "ft_printf.h"
# include "get_next_line.h"
# include <fcntl.h>
# include <mlx.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

typedef struct s_point
{
	size_t		x;
	size_t		y;
}				t_point;

typedef struct s_sprite
{
	int			sprite_w;
	int			sprite_h;
	void		*img;
}				t_sprite;

typedef struct s_player
{
	t_point		pos;
	t_point		start_pos;
}				t_player;

typedef struct s_tile
{
	char		type;
	short int	value;
}				t_tile;

typedef struct s_map
{
	char		*map_path;
	char		**grid;
	t_tile		**tiles;
	size_t		map_h;
	size_t		map_w;
	int			fd;
	short int	accessible_exit;
	int			accessible_collectibles;
}				t_map;

typedef struct s_move
{
	int			minus_x;
	int			plus_x;
	int			minus_y;
	int			plus_y;
}				t_move;

typedef struct s_vars
{
	t_sprite	w_sp;
	t_sprite	c_sp;
	t_sprite	s_sp;
	t_sprite	e_sp;
	t_sprite	f_sp;
	t_sprite	p_sp;
	void		*mlx;
	void		*win;
	void		*img;
	char		*addr;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
	t_map		map;
	t_player	player;
	int			collectibles;
	int			exit_found;
	int			start_found;
	BOOL		won;
	BOOL		exit_unlocked;
	int			flag;
	int			collected;
	int			moves;
}				t_vars;

// main.c
int				render(t_vars *vars);
void			main_bis(t_vars *vars);

// utils :
size_t			get_len_map_w(char *line_map);
void			free_tiles(t_vars *vars);
int				check_map_ber(char *s);
void			check_path(t_point p, t_vars *vars);
void			map_error(char *str);

// close window
int				close_window(t_vars *vars);
void			ft_free_tab(char **tab);
int				unknown_character(char c);

// map parser :
int				map_parser(t_map *map, t_vars *vars);
int				fill_grid(t_vars *vars);
void			fill_grid_2(t_vars *vars);
void			allocate_line(t_vars *vars, t_point grid_pos);
int				fill_tiles(t_vars *vars, char *line, t_point grid_pos);

// map parser utils :
void			initiate_map_filling(t_vars *vars, t_point *p);
void			check_s_e_and_c(t_vars *vars, char c, t_point cursor);
int				check_walls(t_vars *vars);
void			check_map(t_vars *vars);
void			check_map2(t_vars *vars);

// game_utils :
void			init_game(t_vars *vars, char *map_path);
void			load_sprites(t_vars *vars);
int				key_handler(int keycode, t_vars *vars);
int				np_pos(t_vars *vars, t_point np);
void			draw_moves(t_vars *vars, t_move move);

// draw :
void			draw_background(t_vars *vars);
void			draw_map(t_vars *vars);
void			draw_player(t_vars *vars);
void			put_sp(t_vars *vars, t_point start, char type);
void			print_moves(t_vars *vars);

#endif
