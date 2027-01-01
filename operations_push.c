/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_push.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/01 16:25:07 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_stack(t_data *data, t_stack *dst, t_stack *src)
{
	int	val;
	int	idx;

	if (!src || src->size == 0)
		return ;
	stack_pop_top(src, &val, &idx);
	if (!stack_push_top(dst, val))
		ft_error_exit(data);
	dst->top->index = idx;
}

void	pa(t_data *data, int print_op)
{
	if (!data->b.top)
		return ;
	push_stack(data, &data->a, &data->b);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.pa++;
	}
	if (print_op)
		write(1, "pa\n", 3);
}

void	pb(t_data *data, int print_op)
{
	if (!data->a.top)
		return ;
	push_stack(data, &data->b, &data->a);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.pb++;
	}
	if (print_op)
		write(1, "pb\n", 3);
}
