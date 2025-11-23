
# NAME = cub3d

# FLAGS = -Wall #-Werror -Wextra

# SRC = parsing/ft_split.c  parsing/get_next_line.c  parsing/get_next_line_utils.c  parsing/parsing.c  parsing/parsing_floor_and_ceiling_color.c \
# 		parsing/parsing_map.c  parsing/parsing_texture.c   parsing/parsing_utiles.c 

# OBJ = $(SRC:.c=.o)

# LIB_MLX = parsing/libmlx42_mac.a

# MLX_FLAG = -L/mnt/homes/ayoakouh/.brew/opt/glfw/lib -I/mnt/homes/ayoakouh/.brew/opt/glfw/include -lglfw -framework Cocoa -framework OpenGL -framework IOKit

# all: ${NAME}

# ${NAME}: ${OBJ} ${LIB_MLX}
# 	cc ${FLAGS} ${MLX_FLAG} -g3 -fsanitize=address  ${OBJ} ${LIB_MLX} -o $@

# %.o: %.c parsing.h
# 	cc ${FLAGS} -g3 -fsanitize=address -c $< -o $@

# clean:
# 	rm -rf ${OBJ}

# fclean: clean
# 	rm -rf ${NAME}

# re: fclean ${NAME}


NAME = cub3d
CC = cc
CFLAGS = -Wall
LDFLAGS = -g3

SRC = parsing/ft_split.c \
      parsing/get_next_line.c \
      parsing/get_next_line_utils.c \
      parsing/parsing.c \
      parsing/parsing_floor_and_ceiling_color.c \
      parsing/parsing_map.c \
      parsing/parsing_texture.c \
      parsing/parsing_utiles.c

OBJ = $(SRC:.c=.o)

# Linux MLX42
LIB_MLX = /usr/local/lib/libmlx42.a
INCS = -I/usr/local/include/MLX42

LIBS = -L/usr/lib/x86_64-linux-gnu -lglfw -lm -ldl -lX11 -lpthread -lbsd

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIB_MLX) $(LIBS) -o $@

%.o: %.c parsing.h
	$(CC) $(CFLAGS) $(INCS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all
