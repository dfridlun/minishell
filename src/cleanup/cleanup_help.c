/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_help.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:52:53 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/02 17:19:35 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	cleanup_cmd_fds(t_data *shell)
{
	t_list	*current;
	t_scmd	*cmd;

	current = shell->cmds;
	while (current)
	{
		cmd = (t_scmd *)current->content;
		if (cmd->in_fd != STDIN_FILENO)
			close(cmd->in_fd);
		if (cmd->out_fd != STDOUT_FILENO)
			close(cmd->out_fd);
		current = current->next;
	}
}

void	cleanup_pipe_fds(t_data *shell)
{
	int	i;

	if (shell->pipe_fds)
	{
		i = 0;
		while (i < shell->cmd_count - 1)
		{
			if (shell->pipe_fds[i])
			{
				if (shell->pipe_fds[i][0] != -1)
					close(shell->pipe_fds[i][0]);
				if (shell->pipe_fds[i][1] != -1)
					close(shell->pipe_fds[i][1]);
			}
			i++;
		}
	}
}

void	cleanup_error_fds(t_data *shell)
{
	int	i;

	if (!shell || !shell->error_fds)
		return ;
	i = 0;
	while (i < shell->cmd_count)
	{
		if (shell->error_fds[i] != -1)
		{
			close(shell->error_fds[i]);
			shell->error_fds[i] = -1;
		}
		i++;
	}
	free(shell->error_fds);
	shell->error_fds = NULL;
}
