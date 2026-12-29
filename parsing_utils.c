/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:05:16 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_space(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

int	parse_number(const char *str, int *out_val, int *idx)
{
	long long	res;
	int			sign;
	int			digits;

	res = 0;
	sign = 1;
	digits = 0;
	if (str[*idx] == '+' || str[*idx] == '-')
	{
		if (str[(*idx)++] == '-')
			sign = -1;
	}
	while (str[*idx] >= '0' && str[*idx] <= '9')
	{
		res = res * 10 + (str[(*idx)++] - '0');
		digits++;
		if ((sign == 1 && res > INT_MAX_VAL)
			|| (sign == -1 && (-res) < INT_MIN_VAL))
			return (0);
	}
	if (digits == 0)
		return (0);
	*out_val = (int)(res * sign);
	return (1);
}

int	has_duplicates(t_stack *stack)
{
	t_node	*cur;
	t_node	*runner;

	if (!stack)
		return (0);
	cur = stack->top;
	while (cur)
	{
		runner = cur->next;
		while (runner)
		{
			if (cur->value == runner->value)
				return (1);
			runner = runner->next;
		}
		cur = cur->next;
	}
	return (0);
}

int	parse_string(const char *str, t_data *data)
{
	int	idx;
	int	val;
	int	count;

	idx = 0;
	count = 0;
	while (str[idx] && is_space(str[idx]))
		idx++;
	if (!str[idx])
		return (0);
	while (str[idx])
	{
		if (!parse_number(str, &val, &idx))
			return (0);
		if (str[idx] && !is_space(str[idx]))
			return (0);
		if (!stack_push_bottom(&data->a, val))
			return (0);
		count++;
		while (str[idx] && is_space(str[idx]))
			idx++;
	}
	return (count > 0);
}
