/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmansak <pmansak@student.42bangkok.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 01:06:57 by kboonkos          #+#    #+#             */
/*   Updated: 2026/12/05 17:44:06 by pmansak          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Note that only the code allocated the struct should free it.
// main() is responsible for this.
void	context_clear(t_context *ctx)
{
	if (!ctx)
		return ;
	ft_lstclear(&ctx->a, free);
	ft_lstclear(&ctx->b, free);
	ft_lstclear(&ctx->op_log, free);
	ctx->op_log_tail = NULL;
}
