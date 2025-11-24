
NAME = cub3d

FLAGS = -Wall #-Werror -Wextra

SRC = parsing/ft_split.c  parsing/get_next_line.c  parsing/get_next_line_utils.c  parsing/parsing.c  parsing/parsing_floor_and_ceiling_color.c \
		parsing/parsing_map.c  parsing/parsing_texture.c   parsing/parsing_utiles.c 

OBJ = $(SRC:.c=.o)

LIB_MLX = parsing/libmlx42_mac.a

MLX_FLAG = -L/mnt/homes/ayoakouh/.brew/opt/glfw/lib -I/mnt/homes/ayoakouh/.brew/opt/glfw/include -lglfw -framework Cocoa -framework OpenGL -framework IOKit

all: ${NAME}

${NAME}: ${OBJ} ${LIB_MLX}
	cc ${FLAGS} ${MLX_FLAG} -g3 -fsanitize=address  ${OBJ} ${LIB_MLX} -o $@

%.o: %.c parsing.h
	cc ${FLAGS} -g3 -fsanitize=address -c $< -o $@

clean:
	rm -rf ${OBJ}

fclean: clean
	rm -rf ${NAME}

re: fclean ${NAME}









# NAME := cub3d
# CC := cc
# CFLAGS := -fsanitize=address -g
# LDFLAGS := -fsanitize=address  # ← ADD THIS

# # Where MLX42 headers are installed
# INCS := -I. -I/usr/local/include/MLX42

# SRC := parsing/ft_split.c parsing/get_next_line.c parsing/get_next_line_utils.c \
#        parsing/parsing.c parsing/parsing_floor_and_ceiling_color.c \
#        parsing/parsing_map.c parsing/parsing_texture.c parsing/parsing_utiles.c
# OBJ := $(SRC:.c=.o)

# # MLX42 library path
# LIB_MLX := /usr/local/lib/libmlx42.a

# # Linux link libs (GLFW static needs X11 libs + BSD for strnstr)
# LIBS := $(LIB_MLX) -L/usr/local/lib -lglfw3 -lGL -ldl -lpthread -lm \
#         -lX11 -lXrandr -lXinerama -lXcursor -lXi -lXxf86vm -lbsd

# all: $(NAME)

# $(NAME): $(OBJ)
# 	$(CC) $(LDFLAGS) $(OBJ) $(LIBS) -o $@  # ← ADD $(LDFLAGS) HERE

# %.o: %.c parsing.h  # ← Changed from cub3d.h to parsing.h (check your header name)
# 	$(CC) $(CFLAGS) $(INCS) -c $< -o $@

# clean:
# 	rm -f $(OBJ)

# fclean: clean
# 	rm -f $(NAME)

# re: fclean all

# .PHONY: all clean fclean re