/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_help.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:19:43 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/18 15:43:10 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	syntax_error_message(t_shell_err xstat)
{
	if (xstat == NO_MEM)
		ft_putstr_fd("Failed to allocate memory\n", STDERR_FILENO);
	else if (xstat == INV_OPERATOR)
		ft_putstr_fd("Invalid operator usage\n", STDERR_FILENO);
	else if (xstat == NO_FILE)
		ft_putstr_fd("No file given\n", STDERR_FILENO);
	else if (xstat == UNQUOTE)
		ft_putstr_fd("No closing quote given\n", STDERR_FILENO);
}

void	print_err_msg(t_data *shell)
{
	if (!shell->xmsg[0])
		return ;
	ft_putstr_fd(shell->xmsg, STDERR_FILENO);
	shell->xmsg[0] = '\0';
}

int	init_error_fds(t_data *shell)
{
	int	i;

	i = 0;
	if (!shell)
		return (0);
	shell->error_fds = malloc(sizeof(int) * shell->cmd_count);
	if (!shell->error_fds)
		return (0);
	while (i < shell->cmd_count)
	{
		shell->error_fds[i] = -1;
		i++;
	}
	return (1);
}
