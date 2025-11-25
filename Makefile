CC = cc
NAME = so_long
MLX = ./mlx_linux/libmlx.a
MLX_FLAGS = -Lmlx_linux -lmlx_Linux -L/usr/lib -lXext -lX11 -lm -lz
CFLAGS = -Wall -Wextra -Werror -I. -I ./mlx_linux

SRC = $(addprefix src/, main.c map_parser.c utils.c game_utils.c map_parser_utils.c draw.c close_window.c)
GNL_SRC = $(addprefix gnl/, get_next_line.c get_next_line_utils.c)
PRINTF_SRC = $(addprefix printf/, ft_putnbr_hexa_lower.c ft_putnbr_hexa_upper.c ft_putstr.c \
          ft_putunsigned_int.c ft_putptr.c ft_putnbr.c ft_putchar.c \
          ft_strchr.c ft_printf.c ft_find_args.c ft_print_formats.c \
		  ft_print_string.c)
OBJ = $(SRC:%.c=%.o)
GNL_OBJ := $(GNL_SRC:%.c=%.o)
PRINTF_OBJ := $(PRINTF_SRC:%.c=%.o)

all: ${NAME}

${NAME}: ${OBJ} $(GNL_OBJ) $(PRINTF_OBJ)
	@make -C mlx_linux
	${CC} ${CFLAGS} ${OBJ} $(GNL_OBJ) $(PRINTF_OBJ) -o ${NAME} ${MLX} ${MLX_FLAGS}

%.o: %.c
	${CC} ${CFLAGS} -Iincludes -c $< -o $@

clean:
	rm -f ${OBJ} $(GNL_OBJ) $(PRINTF_OBJ)

fclean: clean
	@make clean -C mlx_linux
	rm -f ${NAME}

re: fclean all

.PHONY: all clean fclean re
