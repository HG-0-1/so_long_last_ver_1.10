NAME = so_long
CC = cc
CFLAGS = -Wall -Wextra -Werror -g

INCLUDES = -I. -I./libft
LDFLAGS = -lmlx -lXext -lX11 -lm
LIBFT = libft/libft.a

SRCS = so_long.c move.c wall.c map.c img.c move_my_man.c free_all.c movep.c
OBJS = $(SRCS:.c=.o)

all: $(NAME) $(LIBFT)

$(NAME): $(OBJS) $(LIBFT) 
	$(CC) $(CFLAGS) $(OBJS) $(INCLUDES) $(LDFLAGS) $(LIBFT) -o $(NAME)

$(LIBFT):
	make -C libft

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)
	make -C libft clean


fclean: clean
	rm -f $(NAME)
	make -C libft fclean


re: fclean all

.PHONY: all clean fclean re
