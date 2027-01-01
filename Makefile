NAME		= push_swap
BONUS		= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

HEADERS		= push_swap.h libft.h
B_HEADERS	= checker_bonus.h get_next_line_bonus.h

COMMON_SRC	= ft_bzero.c \
			ft_isdigit.c \
			ft_lstadd_back.c \
			ft_lstclear.c \
			ft_lstdelone.c \
			ft_lstlast.c \
			ft_lstnew.c \
			ft_lstsize.c \
			ft_putchar_fd.c \
			ft_putnbr_fd.c \
			ft_putstr_fd.c \
			ft_split.c \
			ft_strlen.c \
			ft_strncmp.c \
			check_errors.c \
			parse_args.c \
			stack_utils.c

SRC			= $(COMMON_SRC) \
			adaptive_sort.c \
			bench.c \
			complex_sort.c \
			flag_parse.c \
			main.c \
			medium_sort.c \
			push.c \
			rev_rotate.c \
			rotate.c \
			simple_sort.c \
			sort_utils.c \
			swap.c

BONUS_SRC	= $(COMMON_SRC) \
			checking_bonus.c \
			get_next_line_bonus.c \
			get_next_line_utils_bonus.c \
			main_bonus.c \
			push_bonus.c \
			rev_rotate_bonus.c \
			rotate_bonus.c \
			swap_bonus.c

OBJ				= $(SRC:.c=.o)
BONUS_OBJ		= $(BONUS_SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

bonus: $(BONUS)

$(BONUS): $(BONUS_OBJ)
	$(CC) $(CFLAGS) $(BONUS_OBJ) -o $(BONUS)

$(BONUS_OBJ): $(HEADERS) $(B_HEADERS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BONUS_OBJ)

fclean: clean
	rm -f $(NAME) $(BONUS)

re: fclean all

.PHONY: all bonus clean fclean re