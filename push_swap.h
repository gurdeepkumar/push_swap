/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:24:14 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/01 14:21:43 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>

# define INT_MAX_VAL 2147483647
# define INT_MIN_VAL -2147483648

typedef enum e_strategy
{
	STRAT_ADAPTIVE = 0,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
}	t_strategy;

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*prev;
	struct s_node	*next;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
}	t_stack;

typedef struct s_bench
{
	int	enabled;
	int	total_ops;
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_bench;

typedef struct s_data
{
	t_stack		a;
	t_stack		b;
	t_bench		bench;
	t_strategy	strategy;
	t_strategy	actual_strategy;
	double		disorder;
}	t_data;

/* Stack manipulation */
void	stack_init(t_stack *stack);
int		stack_push_top(t_stack *stack, int value);
int		stack_push_bottom(t_stack *stack, int value);
int		stack_pop_top(t_stack *stack, int *out_val, int *out_idx);
void	stack_clear(t_stack *stack);
int		stack_is_sorted(t_stack *stack);

/* Stack utilities */
int		get_node_pos(t_stack *stack, int target_index);
int		get_min_index(t_stack *stack);
int		get_max_index(t_stack *stack);
int		*stack_to_array(t_stack *stack);

/* Elementary operations */
void	sa(t_data *data, int print_op);
void	sb(t_data *data, int print_op);
void	ss(t_data *data, int print_op);
void	pa(t_data *data, int print_op);
void	pb(t_data *data, int print_op);
void	ra(t_data *data, int print_op);
void	rb(t_data *data, int print_op);
void	rr(t_data *data, int print_op);
void	rra(t_data *data, int print_op);
void	rrb(t_data *data, int print_op);
void	rrr(t_data *data, int print_op);

/* Analysis */
double	compute_disorder(t_stack *stack);
void	assign_indices(t_stack *stack);
void	bench_print(t_data *data);

/* Parsing */
int		parse_arguments(int argc, char **argv, t_data *data);
int		parse_string(const char *str, t_data *data);
int		has_duplicates(t_stack *stack);
int		parse_number(const char *str, int *out_val, int *idx);

/* Utils */
int		ft_strlen(const char *s);
int		ft_strcmp(const char *s1, const char *s2);
void	ft_putstr_fd(const char *s, int fd);
void	ft_putnbr_fd(int n, int fd);
void	ft_error_exit(t_data *data);

/* Sorting algorithms */
void	sort_stack(t_data *data);
void	sort_three(t_data *data);
void	sort_five(t_data *data);
void	sort_simple(t_data *data);
void	sort_adaptive_low(t_data *data);
void	sort_medium(t_data *data);
void	sort_complex(t_data *data);

#endif
