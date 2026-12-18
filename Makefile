NAME = push_swap

CC = cc

CFLAGS = -Wall -Wextra -Werror -Iincludes -Ilibft

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

SRC = srcs/algorithm/sort_utils.c \
		srcs/operations/push.c \
		srcs/operations/rev_rotate.c \
		srcs/operations/rotate.c \
		srcs/operations/swap.c \
		srcs/parsing/check_errors.c \
		srcs/parsing/parse_args.c \
		srcs/parsing/flag_parse.c\
		srcs/utils/stack_utils.c \
		srcs/algorithm/simple_sort.c \
		srcs/algorithm/complex_sort.c\
		srcs/algorithm/medium_sort.c\
		srcs/algorithm/adaptive_sort.c\
		srcs/benchmark/bench.c\
		srcs/main.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(LIBFT):
	${MAKE} -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -o $(NAME)

%.o: %.c includes/push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
	${MAKE} -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	${MAKE} -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re