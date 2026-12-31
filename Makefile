
NAME = push_swap
BONUS = checker

CC = cc

CFLAGS = -Wall -Wextra -Werror

HEADERS = push_swap.h libft.h

BONUS_HEADERS = checker_bonus.h libft.h 

SRC = ft_putchar_fd.c \
		ft_lstdelone.c \
		ft_strlen.c \
		ft_putstr_fd.c \
		ft_lstlast.c \
		ft_isdigit.c \
		ft_lstadd_back.c \
		ft_putnbr_fd.c \
		ft_bzero.c \
		ft_lstclear.c \
		ft_lstnew.c \
		ft_lstsize.c \
		ft_split.c \
		ft_strncmp.c \
		push.c \
		rev_rotate.c \
		rotate.c \
		swap.c \
		check_errors.c \
		parse_args.c \
		flag_parse.c \
		simple_sort.c \
		complex_sort.c \
		medium_sort.c \
		adaptive_sort.c \
		sort_utils.c \
		bench.c \
		stack_utils.c \
		main.c

BONUS_SRC = ft_putchar_fd.c \
		ft_putnbr_fd.c \
		checking_bonus.c \
		ft_lstdelone.c \
		ft_putstr_fd.c \
		ft_lstlast.c \
		ft_isdigit.c \
		ft_lstadd_back.c \
		ft_bzero.c \
		ft_lstclear.c \
		ft_lstnew.c \
		ft_lstsize.c \
		ft_split.c \
		ft_strncmp.c \
		push_bonus.c \
		rev_rotate_bonus.c \
		rotate_bonus.c \
		swap_bonus.c \
		main_bonus.c \
		check_errors.c \
		parse_args.c \
		stack_utils.c \
		get_next_line_bonus.c \
		get_next_line_utils_bonus.c

OBJ = $(SRC:.c=.o)
BONUS_OBJ = $(BONUS_SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

bonus: $(BONUS)

$(BONUS): $(BONUS_OBJ)
	$(CC) $(CFLAGS) $(BONUS_OBJ) -o $(BONUS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.c $(BONUS_HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BONUS_OBJ)

fclean: clean
	rm -f $(NAME) $(BONUS)

re: fclean all

.PHONY: all bonus clean fclean re
