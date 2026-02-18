/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 16:28:11 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/17 17:03:51 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_alnum(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	mini_exit(char **args, t_data *shell)
{
	int	exit_code;

	if (args[1] && args[2])
		return (set_error_msg(shell, "exit", NULL, TOO_MANY_ARGS));
	if (!args[1] || is_alnum(args[1]))
		ft_putstr_fd("exit\n", STDERR_FILENO);
	if (!args[1])
		clean_and_exit(shell, NULL, shell->xstat);
	if (!is_alnum(args[1]))
	{
		ft_putstr_fd("exit: ", STDERR_FILENO);
		ft_putstr_fd(args[1], STDERR_FILENO);
		ft_putstr_fd(": numeric argument required\n", STDERR_FILENO);
		clean_and_exit(shell, NULL, 2);
	}
	exit_code = ft_atoi(args[1]);
	exit_code = exit_code & 255;
	clean_and_exit(shell, NULL, exit_code);
	exit(exit_code);
}
