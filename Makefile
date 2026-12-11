NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror 
INCLUDES = -Iincludes -Ilibft

SRCS = src/operations/push.c\
		src/operations/reverse_retate.c\
		src/operations/swap.c\
		src/operations/rotate.c\
		src/parsing/parsing_args.c\
		src/utils/disorder.c\
		src/parsing/parsing_check.c\
		main.c

OBJS = ${SRCS:.c=.o}

all: ${NAME}

${NAME}: libft/libft.a ${OBJS}
	${CC} ${CFLAGS} ${OBJS} libft/libft.a -o ${NAME}

libft/libft.a:
	${MAKE} -C libft

%.o: %.c includes/push_swap.h
	${CC} ${CFLAGS} ${INCLUDES} -c $< -o $@

clean:
	rm -f ${OBJS}
	${MAKE} -C libft clean

fclean: clean
	rm -f ${NAME}
	${MAKE} -C libft fclean

re:	fclean all

.PHONY: all re fclean clean