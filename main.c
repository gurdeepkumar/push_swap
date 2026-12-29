/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:24:14 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:08:44 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_data(t_data *data)
{
	stack_init(&data->a);
	stack_init(&data->b);
	data->bench.enabled = 0;
	data->bench.total_ops = 0;
	data->bench.sa = 0;
	data->bench.sb = 0;
	data->bench.ss = 0;
	data->bench.pa = 0;
	data->bench.pb = 0;
	data->bench.ra = 0;
	data->bench.rb = 0;
	data->bench.rr = 0;
	data->bench.rra = 0;
	data->bench.rrb = 0;
	data->bench.rrr = 0;
	data->strategy = STRAT_ADAPTIVE;
	data->actual_strategy = STRAT_ADAPTIVE;
	data->disorder = 0.0;
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 2)
		return (0);
	init_data(&data);
	if (!parse_arguments(argc, argv, &data))
		ft_error_exit(&data);
	if (data.a.size == 0)
	{
		stack_clear(&data.a);
		stack_clear(&data.b);
		return (0);
	}
	sort_stack(&data);
	bench_print(&data);
	stack_clear(&data.a);
	stack_clear(&data.b);
	return (0);
}
