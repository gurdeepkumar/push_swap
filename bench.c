/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/01 15:43:00 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_disorder_percent(double d)
{
	long	val;
	long	int_part;
	long	dec_part;

	val = (long)(d * 10000.0 + 0.5);
	int_part = val / 100;
	dec_part = val % 100;
	ft_putstr_fd("[bench] Disorder: ", 2);
	ft_putnbr_fd((int)int_part, 2);
	ft_putstr_fd(".", 2);
	if (dec_part < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd((int)dec_part, 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_strategy(t_strategy strat)
{
	if (strat == STRAT_SIMPLE)
		ft_putstr_fd("[bench] Strategy: Simple (O(n^2))\n", 2);
	else if (strat == STRAT_MEDIUM)
		ft_putstr_fd("[bench] Strategy: Medium (O(n*sqrt(n)))\n", 2);
	else if (strat == STRAT_COMPLEX)
		ft_putstr_fd("[bench] Strategy: Complex (O(n log n))\n", 2);
}

static void	print_op_line(const char *op, int count)
{
	ft_putstr_fd("[bench]   ", 2);
	ft_putstr_fd(op, 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(count, 2);
	ft_putstr_fd("\n", 2);
}

void	bench_print(t_data *data)
{
	if (!data->bench.enabled)
		return ;
	print_disorder_percent(data->disorder);
	print_strategy(data->actual_strategy);
	ft_putstr_fd("[bench] Total operations: ", 2);
	ft_putnbr_fd(data->bench.total_ops, 2);
	ft_putstr_fd("\n[bench] Operations breakdown:\n", 2);
	print_op_line("sa", data->bench.sa);
	print_op_line("sb", data->bench.sb);
	print_op_line("ss", data->bench.ss);
	print_op_line("pa", data->bench.pa);
	print_op_line("pb", data->bench.pb);
	print_op_line("ra", data->bench.ra);
	print_op_line("rb", data->bench.rb);
	print_op_line("rr", data->bench.rr);
	print_op_line("rra", data->bench.rra);
	print_op_line("rrb", data->bench.rrb);
	print_op_line("rrr", data->bench.rrr);
}
