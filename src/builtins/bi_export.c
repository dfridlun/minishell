/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 16:23:01 by dfridlun          #+#    #+#             */
/*   Updated: 2025/08/12 14:58:18 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	print_all(t_env **env)
{
	t_env	*current;

	current = *env;
	while (current)
	{
		printf("declare -x %s", current->var);
		if (current->value)
			printf("=\"%s\"", current->value);
		printf("\n");
		current = current->next;
	}
	return (0);
}

int	process_arg(char *arg, t_data *shell)
{
	t_env	*node;

	node = create_envnode(shell, arg);
	if (!node && shell->xstat != NO_MEM)
		return (set_error_msg(shell, "export", arg, INVALID_IDENTIFIER));
	else if (!node)
		return (1);
	if (!shell->env)
		shell->env = node;
	else
		if (!ft_envlstadd_sorted(&shell->env, node))
			return (shell->xstat = NO_MEM, 1);
	return (0);
}

int	mini_export(char **args, t_data *shell)
{
	int	i;
	int	status;

	status = 0;
	if (!args[1])
		return (print_all(&shell->env));
	i = 1;
	while (args[i])
	{
		if (process_arg(args[i], shell))
			status = 1;
		i++;
	}
	return (status);
}
