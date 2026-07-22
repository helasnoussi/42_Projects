/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 12:03:10 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/14 11:14:43 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "../minilibx-linux/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define ERROR_MESSAGE "Usage: ./fractol <mandelbrot|julia|burning_ship>\n"
# define WIN_WIDTH 800
# define WIN_HEIGHT 600
# define STDERR_FILENO 2

// Color definitions (RGB format: 0xRRGGBB)
# define BLACK 0x000000      // (0, 0, 0)
# define WHITE 0xFFFFFF      // (255, 255, 255)
# define RED 0xFF0000        // (255, 0, 0)
# define GREEN 0x00FF00      // (0, 255, 0)
# define BLUE 0x0000FF       // (0, 0, 255)
# define YELLOW 0xFFFF00     // (255, 255, 0)
# define CYAN 0x00FFFF       // (0, 255, 255)
# define MAGENTA 0xFF00FF    // (255, 0, 255)
# define ORANGE 0xFF8000     // (255, 128, 0)
# define PURPLE 0x8000FF     // (128, 0, 255)
# define PINK 0xFF80C0       // (255, 128, 192)
# define LIME 0x80FF00       // (128, 255, 0)
# define TURQUOISE 0x40E0D0  // (64, 224, 208)
# define GOLD 0xFFD700       // (255, 215, 0)
# define SILVER 0xC0C0C0     // (192, 192, 192)
# define DARK_BLUE 0x000080  // (0, 0, 128)
# define DARK_GREEN 0x008000 // (0, 128, 0)
# define DARK_RED 0x800000   // (128, 0, 0)
# define BROWN 0x8B4513      // (139, 69, 19)
# define NAVY 0x000080       // (0, 0, 128)
# define TEAL 0x008080       // (0, 128, 128)
# define MAROON 0x800000     // (128, 0, 0)
# define OLIVE 0x808000      // (128, 128, 0)
# define INDIGO 0x4B0082     // (75, 0, 130)
# define VIOLET 0xEE82EE     // (238, 130, 238)

// Gradient colors for fractals
# define DEEP_BLUE 0x001133   // (0, 17, 51)
# define OCEAN_BLUE 0x003366  // (0, 51, 102)
# define SKY_BLUE 0x87CEEB    // (135, 206, 235)
# define SUNSET_RED 0xFF4500  // (255, 69, 0)
# define SUNSET_PINK 0xFF69B4 // (255, 105, 180)
# define FIRE_RED 0xDC143C    // (220, 20, 60)
# define FIRE_ORANGE 0xFF6347 // (255, 99, 71)

// Psychedelic colors for trippy fractals
# define NEON_GREEN 0x39FF14     // (57, 255, 20)
# define NEON_PINK 0xFF10F0      // (255, 16, 240)
# define NEON_BLUE 0x0080FF      // (0, 128, 255)
# define NEON_YELLOW 0xFFFF00    // (255, 255, 0)
# define NEON_ORANGE 0xFF4500    // (255, 69, 0)
# define ELECTRIC_BLUE 0x0033FF  // (0, 51, 255)
# define ELECTRIC_PINK 0xFF0080  // (255, 0, 128)
# define ELECTRIC_GREEN 0x00FF33 // (0, 255, 51)
# define LASER_LEMON 0xFFFF66    // (255, 255, 102)
# define HOT_MAGENTA 0xFF1493    // (255, 20, 147)
# define ACID_GREEN 0xB0FF00     // (176, 255, 0)
# define COSMIC_PURPLE 0x663399  // (102, 51, 153)
# define CYBER_YELLOW 0xFFD300   // (255, 211, 0)
# define TOXIC_GREEN 0x52FF00    // (82, 255, 0)
# define PLASMA_PINK 0xFF0066    // (255, 0, 102)
# define GLOW_ORANGE 0xFF6600    // (255, 102, 0)
# define RADIOACTIVE 0x00FF00    // (0, 255, 0)
# define VAPORWAVE_PINK 0xFF00FF // (255, 0, 255)
# define VAPORWAVE_CYAN 0x00FFFF // (0, 255, 255)
# define RETRO_PURPLE 0x8A2BE2   // (138, 43, 226)
# define SYNTHWAVE_BLUE 0x0080FF // (0, 128, 255)
# define DREAM_VIOLET 0x9933FF   // (153, 51, 255)
# define TRIPPY_LIME 0x99FF00    // (153, 255, 0)
# define PSYCHO_RED 0xFF0033     // (255, 0, 51)
# define ULTRA_VIOLET 0x6600FF   // (102, 0, 255)
# define SPACE_CADET 0x1D2951    // (29, 41, 81)
# define GALAXY_PURPLE 0x4B0082  // (75, 0, 130)
# define ALIEN_GREEN 0x33FF33    // (51, 255, 51)
# define MATRIX_GREEN 0x00FF41   // (0, 255, 65)

typedef struct s_complex
{
	double	x;
	double	y;
}			t_complex;

typedef struct s_img
{
	void	*img_ptr;
	char	*pixels_ptr;
	int		bpp;
	int		size_line;
	int		endian;
}			t_img;

typedef struct s_fractal
{
	char	*name;
	void	*mlx_connection;
	void	*mlx_window;
	void	*mlx_image;
	t_img	img;
	int		width;
	int		height;
	int		iterations_definition;
	double	escape_value;
	double	shift_x;
	double	shift_y;
	int		color_scheme;
	int		mouse_x;
	int		mouse_y;
	int		mouse_pressed;
	double	zoom;
	double	julia_x;
	double	julia_y;
}			t_fractal;

int			ft_strncmp(char *s1, const char *s2, int n);
int			julia_track(int x, int y, t_fractal *fractal);
int			mouse_move(int x, int y, t_fractal *fractal);
int			mouse_release(int button, int x, int y, t_fractal *fractal);
void		zoom_at_point(t_fractal *fractal, int x, int y, double zoom_factor);
void		handle_mouse_click(int button, int x, int y, t_fractal *fractal);
void		handle_mouse_scroll(int button, int x, int y, t_fractal *fractal);
int			key_handler(int keysym, t_fractal *fractal);
int			close_handler(t_fractal *fractal);
void		putstr_fd(char *s, int fd);
void		fractal_init(t_fractal *fractal);
void		fractal_render(t_fractal *fractal);
void		init_fractal_params(t_fractal *fractal);
void		init_mlx_connection(t_fractal *fractal);
void		init_mlx_window(t_fractal *fractal);
void		init_mlx_image(t_fractal *fractal);
void		data_init(t_fractal *fractal);
void		malloc_error(void);
double		map(int value, double min, double max, int screen_size);
double		ft_atod(char *s);
t_complex	sum_complex(t_complex z1, t_complex z2);
t_complex	square_complex(t_complex z);
t_complex	burning_ship_complex(t_complex z);
void		set_pixel_put(int x, int y, t_img *img, int color);
void		handle_pixel(int x, int y, t_fractal *fractal);
int			get_color(int iteration, int max_iter, int color_scheme);
int			get_color_advanced(double t, int scheme);
int			mouse_handler(int button, int x, int y, t_fractal *fractal);

#endif
