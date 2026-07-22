/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:05:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/28 10:44:27 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <math.h>
# include <mlx.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_img
{
	void		*img;
	char		*addr;
	int			bpp;
	int			line_len;
	int			endian;
	int			w;
	int			h;
}				t_img;

typedef struct s_player
{
	double		x;
	double		y;
	double		angle;
}				t_player;

typedef struct s_ray
{
	double		px;
	double		py;
	double		dx;
	double		dy;
	double		delta_x;
	double		delta_y;
	double		side_x;
	double		side_y;
	int			step_x;
	int			step_y;
	int			mx;
	int			my;
	int			side;
	double		wall_x;
	double		dist;
	int			hit_door;
	int			door_index;
	int			door_open;
}				t_ray;

typedef struct s_tex_calc
{
	int			wall_h;
	int			y;
	int			tex_x;
	int			tex_y;
}				t_tex_calc;

typedef struct s_sprite
{
	double		x;
	double		y;
	int			collected;
	double		angle;
	t_img		tex;
	double		move_angle;
	double		move_speed;
}				t_sprite;

typedef struct s_door
{
	double		x;
	double		y;
	int			open;
	double		open_time;
	double		close_time;
}				t_door;

typedef struct s_draw_line
{
	int			x0;
	int			y0;
	int			x1;
	int			y1;
	int			color;
}				t_draw_line;

typedef struct s_line_coords
{
	int			x0;
	int			y0;
	int			x1;
	int			y1;
	int			color;
}				t_line_coords;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	int			width;
	int			height;
	const char	**map;
	int			map_w;
	int			map_h;
	t_img		frame;
	t_img		tex_north;
	t_img		tex_south;
	t_img		tex_east;
	t_img		tex_west;
	t_img		tex_door;
	char		*path_north;
	char		*path_south;
	char		*path_east;
	char		*path_west;
	int			floor_color;
	int			ceiling_color;
	int			mouse_last_x;
	int			mouse_init;
	int			mouse_down;
	t_player	player;
	t_sprite	sprites[10];
	int			num_sprites;
	t_door		doors[20];
	int			num_doors;
	int			key_w;
	int			key_a;
	int			key_s;
	int			key_d;
	int			key_l;
	int			key_r;
	int			key_up;
	int			key_down;
	int			game_finished;
}				t_game;

typedef struct s_sprite_draw
{
	double	d;
	int		h;
	int		sx;
	int		sy;
	int		px;
	int		py;
	int		tex_x;
	int		tex_y;
	int		color;
}			t_sprite_draw;

typedef struct s_line
{
	int		dx;
	int		dy;
	int		sx;
	int		sy;
	int		err;
}			t_line;

typedef struct s_minimap
{
	t_game	*game;
	int		w;
	int		h;
	int		x;
	int		y;
	int		scale;
}			t_minimap;

typedef struct s_square
{
	int		size;
	int		color;
}			t_square;

int				init_map(t_game *game, const char *cub_file);
int				place_player_on_open(t_game *game);
int				is_wall_cell(t_game *game, int x, int y);
int				is_wall_at(t_game *game, double x, double y);
void			render_frame(t_game *game);
int				init_mlx(t_game *game);
int				init_frame(t_game *game);
int				init_assets(t_game *game, const char *cub_file);
void			put_pixel(t_img *img, int x, int y, int color);
void			ft_bzero(void *ptr, size_t size);
void			init_ray(t_ray *r, t_game *game, double angle);
void			init_step(t_ray *r);
void			dda_loop(t_game *game, t_ray *r);
void			calc_hit_info(t_ray *r, double angle, double player_angle);
int				load_textures(t_game *game);
t_img			*choose_texture(t_game *game, int side);
int				get_tex_pixel(t_img *tex, int tex_x, int tex_y);
t_img			*select_wall_texture(t_game *game, t_ray *r);
void			calc_tex_xy(t_game *game, t_ray *r, t_img *tex,
					t_tex_calc *calc);
void			load_sprites(t_game *game);
void			update_sprites(t_game *game);
void			draw_sprites(t_game *game);
void			check_sprite_collision_collect(t_game *game);
void			load_doors(t_game *game);
void			update_doors(t_game *game);
int				is_door_at(t_game *game, double x, double y);
void			init_door(t_game *game, int x, int y);
void			scan_doors_row(t_game *game, int y);
void			update_door_state(t_game *game, int i);
void			draw_minimap(t_game *game);
void			draw_player_direction_minimap(t_game *game, int px, int py);
void			draw_direction_arrow(t_game *game);
int				game_run(char **argv);
int				loop_hook(void *param);
int				mouse_hook(int x, int y, void *param);
int				mouse_move(int x, int y, void *param);
int				mouse_press(int button, int x, int y, void *param);
int				mouse_release(int button, int x, int y, void *param);
int				key_press(int code, void *param);
int				key_release(int code, void *param);
int				on_destroy(t_game *game);
double			normalize_angle(double angle);
void			handle_move(t_game *game, double *dx, double *dy);
void			gamely_turn(t_game *game);
void			try_move_player(t_game *game, double dx, double dy);
int				is_blocked(t_game *game, double x, double y);
int				check_sprite_collision(t_game *game, double x, double y);

void			free_all(t_game *game);
size_t			ft_strlen(const char *s);
char			*ft_strdup(const char *s);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
size_t			ft_strlen(const char *s);
char			*ft_strrchr(const char *s, int c);
void			ft_putstr_fd(char *s, int fd);
void			free_textures(t_game *game);
void			free_paths(t_game *game);
void			free_sprites(t_game *game);
void			destroy_img(void *mlx, t_img *img);
char			*ft_strchr(const char *s, int c);
int				parse_texture(t_game *game, char *trimmed, int *state);
void			set_path(char **dest, char *trimmed, int i);
int				skip_spaces(char *s, int i);
int				get_rgb_val(char **s);
int				ft_atoi(const char *str);
int				read_line_fd(int fd, char *line, int size);
int				ft_check_ext(char *map_name, char *extension);
int				print_error_return(char *msg);
void			print_missing_elements(int state);

# define KE_W 119
# define KE_Z 122
# define KE_A 97
# define KE_S 115
# define KE_D 100
# define KE_Q 113
# define KE_E 101
# define KE_ESC 65307
# define KE_LEFT 65361
# define KE_RIGHT 65363
# define KE_UP 65362
# define KE_DOWN 65364

# define WIN_WIDTH 800
# define WIN_HEIGHT 600

# define TILE_SIZE 64
# define PLAYER_RADIUS 10
# define SPRITE_RADIUS 8
# define MAX_SPRITES 10
# define COLLECT_RADIUS 50

# define MOUSE_SENS 0.002
#endif
