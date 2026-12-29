/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:01:15 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_is_sorted(t_stack *stack)
{
	t_node	*cur;

	if (!stack || stack->size <= 1)
		return (1);
	cur = stack->top;
	while (cur && cur->next)
	{
		if (cur->value > cur->next->value)
			return (0);
		cur = cur->next;
	}
	return (1);
}

int	get_node_pos(t_stack *stack, int target_index)
{
	t_node	*cur;
	int		pos;

	if (!stack)
		return (-1);
	cur = stack->top;
	pos = 0;
	while (cur)
	{
		if (cur->index == target_index)
			return (pos);
		pos++;
		cur = cur->next;
	}
	return (-1);
}

int	get_min_index(t_stack *stack)
{
	t_node	*cur;
	int		min_idx;

	if (!stack || !stack->top)
		return (-1);
	cur = stack->top;
	min_idx = cur->index;
	while (cur)
	{
		if (cur->index < min_idx)
			min_idx = cur->index;
		cur = cur->next;
	}
	return (min_idx);
}

int	get_max_index(t_stack *stack)
{
	t_node	*cur;
	int		max_idx;

	if (!stack || !stack->top)
		return (-1);
	cur = stack->top;
	max_idx = cur->index;
	while (cur)
	{
		if (cur->index > max_idx)
			max_idx = cur->index;
		cur = cur->next;
	}
	return (max_idx);
}

int	*stack_to_array(t_stack *stack)
{
	int		*arr;
	t_node	*cur;
	int		i;

	if (!stack || stack->size == 0)
		return (NULL);
	arr = (int *)malloc(sizeof(int) * stack->size);
	if (!arr)
		return (NULL);
	cur = stack->top;
	i = 0;
	while (cur)
	{
		arr[i] = cur->value;
		i++;
		cur = cur->next;
	}
	return (arr);
}
