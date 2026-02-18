/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 16:14:10 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/18 15:43:17 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	setup_pipe_child_fds(t_data *shell, int index)
{
	if (!shell)
		return ;
	if (index > 0 && shell->pipe_fds)
	{
		dup2(shell->pipe_fds[index - 1][0], STDIN_FILENO);
		close(shell->pipe_fds[index - 1][0]);
	}
	if (index < shell->cmd_count - 1 && shell->pipe_fds)
	{
		dup2(shell->pipe_fds[index][1], STDOUT_FILENO);
		close(shell->pipe_fds[index][1]);
	}
	close_child_pipes_unused(shell, index);
}

int	init_pipes(t_data *shell)
{
	int	i;

	if (!shell || shell->cmd_count <= 1)
		return (1);
	shell->pipe_fds = ft_calloc(sizeof(int *), (shell->cmd_count - 1));
	if (!shell->pipe_fds)
		return (NO_MEM);
	i = 0;
	while (i < shell->cmd_count -1)
	{
		shell->pipe_fds[i] = ft_calloc(sizeof(int), 2);
		if (!shell->pipe_fds[i])
			return (NO_MEM);
		if (pipe(shell->pipe_fds[i]) == -1)
		{
			shell->pipe_fds[i][0] = -1;
			shell->pipe_fds[i][1] = -1;
			perror("pipe failed");
			return (0);
		}
		i++;
	}
	return (1);
}

void	close_all_pipes_parent(t_data *shell)
{
	int	i;

	if (!shell || !shell->pipe_fds)
		return ;
	i = 0;
	while (i < shell->cmd_count - 1)
	{
		close(shell->pipe_fds[i][0]);
		close(shell->pipe_fds[i][1]);
		i++;
	}
}

void	close_child_pipes_unused(t_data *shell, int index)
{
	int	i;

	if (!shell || !shell->pipe_fds)
		return ;
	i = 0;
	while (i < shell->cmd_count - 1)
	{
		if (i != index - 1 && i != index)
		{
			close(shell->pipe_fds[i][0]);
			close(shell->pipe_fds[i][1]);
		}
		i++;
	}
	if (index > 0)
		close(shell->pipe_fds[index - 1][1]);
	if (index < shell->cmd_count - 1)
		close(shell->pipe_fds[index][0]);
}
