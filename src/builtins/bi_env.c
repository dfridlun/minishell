/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 16:25:45 by dfridlun          #+#    #+#             */
/*   Updated: 2025/08/10 22:45:29 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	mini_env(t_env **env, t_data *shell, char **args)
{
	t_env	*current;

	if (args[1])
		return (set_error_msg(shell, "env", NULL, TOO_MANY_ARGS));
	current = *env;
	while (current)
	{
		if (current->value)
			printf("%s=%s\n", current->var, current->value);
		current = current->next;
	}
	return (0);
}
