/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   record.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmansak <pmansak@student.42bangkok.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 15:59:25 by kboonkos          #+#    #+#             */
/*   Updated: 2026/12/05 18:08:32 by pmansak          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** record_fail: marks the context failed and releases a pending allocation.
** in:  ctx, non-NULL; log_code, the buffer being built, may be NULL.
** out: always false, so record can return it directly.
*/
static bool	record_fail(t_context *ctx, int *log_code)
{
	free(log_code);
	ctx->is_failed = true;
	return (false);
}

// Assume (int op) is a valid op-code.
// By the way, if (!ctx), then DO NOT dereference (ctx) in any possible way,
// please.
bool	record(t_context *ctx, int op)
{
	int		*log_code;
	t_list	*new_log;

	if (!ctx || ctx->is_failed)
		return (false);
	log_code = malloc(sizeof(int));
	if (!log_code)
		return (record_fail(ctx, NULL));
	*log_code = op;
	new_log = ft_lstnew(log_code);
	if (!new_log)
		return (record_fail(ctx, log_code));
	if (!ctx->op_log && !ctx->op_log_tail)
	{
		ctx->op_log = new_log;
		ctx->op_log_tail = new_log;
	}
	else
	{
		ctx->op_log_tail->next = new_log;
		ctx->op_log_tail = new_log;
	}
	return (true);
}
