NAME = push_swap

BONUS = checker

CC = cc

CFLAGS = -Wall -Wextra -Werror -Iincludes -Ilibft -Ibonus/includes_bonus -Ibonus/get_next_line

LIBFT_DIR = libft

LIBFT = $(LIBFT_DIR)/libft.a

SRC = srcs/operations/push.c\
		srcs/operations/rev_rotate.c\
		srcs/operations/rotate.c\
		srcs/operations/swap.c\
		srcs/parsing/check_errors.c\
		srcs/parsing/parse_args.c\
		srcs/parsing/flag_parse.c\
		srcs/algorithm/simple_sort.c\
		srcs/algorithm/complex_sort.c\
		srcs/algorithm/medium_sort.c\
		srcs/algorithm/adaptive_sort.c\
		srcs/algorithm/sort_utils.c\
		srcs/benchmark/bench.c\
		srcs/utils/stack_utils.c\
		srcs/main.c

BONUS_SRC = bonus/srcs_bonus/operations_bonus/push_bonus.c\
		bonus/srcs_bonus/operations_bonus/rev_rotate_bonus.c\
		bonus/srcs_bonus/operations_bonus/rotate_bonus.c\
		bonus/srcs_bonus/operations_bonus/swap_bonus.c\
		bonus/srcs_bonus/parsing_bonus/check_errors_bonus.c\
		bonus/srcs_bonus/parsing_bonus/parse_args_bonus.c\
		bonus/srcs_bonus/utils_bonus/stack_utils_bonus.c\
		bonus/srcs_bonus/checker_bonus/checking_bonus.c\
		bonus/srcs_bonus/main_bonus.c\
		bonus/get_next_line/get_next_line_bonus.c\
		bonus/get_next_line/get_next_line_utils_bonus.c

OBJ = $(SRC:.c=.o)

BONUS_OBJ = $(BONUS_SRC:.c=.o)

all: $(NAME)

bonus: $(BONUS)

$(LIBFT):
	${MAKE} -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -o $(NAME)

$(BONUS): $(LIBFT) $(BONUS_OBJ)
	$(CC) $(CFLAGS) $(BONUS_OBJ) $(LIBFT) -o $(BONUS)

srcs/%.o: srcs/%.c includes/push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

bonus/%.o: bonus/%.c bonus/includes_bonus/checker_bonus.h bonus/get_next_line/get_next_line_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BONUS_OBJ)
	${MAKE} -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(BONUS)
	${MAKE} -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re bonus
