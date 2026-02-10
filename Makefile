CC = cc

NAME = push_swap

NAME_BONUS = checker

INC_DIR = ./includes/

INC = ${INC_DIR}push_swap.h		\
	  ${INC_DIR}libft.h

INC_BONUS = ${INC_DIR}get_next_line.h

LIBFT_DIR = libft/

LIBFT = ${LIBFT_DIR}libft.a

SRCS =	src/main.c	\
	src/utils.c \
	src/parsing/parsing_flags.c \
	src/parsing/parsing_numbers.c \
	src/operations/operations_stack_a.c \
	src/operations/operations_stack_b.c \
	src/operations/operations_stack_ab.c \
	src/algo/simple/simple_sort.c \
	src/algo/select_sort.c \
	src/algo/complex/complex_sort.c \
	src/algo/medium/medium_sort.c \
	src/algo/optimized_rotations_a.c \
	src/algo/optimized_rotations_b.c \
	src/bench/display_bench.c 

SRCS_BONUS = 	src_bonus/checker.c \
				src_bonus/get_next_line.c \
				src_bonus/get_next_line_utils.c \
				src/utils.c \
				src/parsing/parsing_flags.c \
				src/parsing/parsing_numbers.c \
				src/operations/operations_stack_a.c \
				src/operations/operations_stack_b.c \
				src/operations/operations_stack_ab.c \
				src/algo/simple/simple_sort.c \
				src/algo/select_sort.c \
				src/algo/complex/complex_sort.c \
				src/algo/medium/medium_sort.c \
				src/algo/optimized_rotations_a.c \
				src/algo/optimized_rotations_b.c \
				src/bench/display_bench.c

OBJS = ${SRCS:.c=.o}

OBJS_BONUS = ${SRCS_BONUS:.c=.o}

CFLAGS = -Wall -Werror -Wextra -g3 -I${INC_DIR}

all: ${NAME}

${NAME}: ${LIBFT} ${OBJS} ${INC}
		${CC} ${CFLAGS} -o ${NAME} ${OBJS} ${LIBFT}

${LIBFT}:
		@make -C ${LIBFT_DIR} --no-print-directory

%.o: %.c ${INC} ${INC_BONUS}
		${CC} ${CFLAGS} -o $@ -c $<

clean:
		@make clean -C ${LIBFT_DIR} --no-print-directory
		@rm -f ${OBJS} ${OBJS_BONUS}

fclean: clean
		@rm -f ${NAME} ${LIBFT} ${NAME_BONUS}

re: fclean all

bonus: ${NAME_BONUS}

${NAME_BONUS}: ${OBJS_BONUS} ${INC} ${INC_BONUS} ${LIBFT}
		${CC} ${CFLAGS} -o ${NAME_BONUS} ${OBJS_BONUS} ${LIBFT}

.PHONY: all clean fclean re bonus