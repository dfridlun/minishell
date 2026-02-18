/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 16:20:27 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/02 16:27:29 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	close_all_pipes(t_data *shell)
{
	int	i;

	if (!shell || shell->pipe_fds)
		return ;
	i = 0;
	while (i < shell->cmd_count - 1)
	{
		if (shell->pipe_fds[i][0] != -1)
		{
			close(shell->pipe_fds[i][0]);
			shell->pipe_fds[i][0] = -1;
		}
		if (shell->pipe_fds[i][1] != -1)
		{
			close(shell->pipe_fds[i][1]);
			shell->pipe_fds[i][1] = -1;
		}
		i++;
	}
}

int	fork_with_err_pipe(t_data *shell)
{
	int	err_pipe[2];

	if (pipe(err_pipe) == -1)
		return (-1);
	shell->pid = fork();
	if (shell->pid == 0)
	{
		close(err_pipe[0]);
		shell->error_fd = err_pipe[1];
	}
	else if (shell->pid > 0)
	{
		close(err_pipe[1]);
		shell->error_fd = err_pipe[0];
	}
	else
	{
		close(err_pipe[0]);
		close(err_pipe[1]);
	}
	return (shell->pid);
}

int	fork_with_err_pipe_indexed(t_data *shell, int index)
{
	int	err_pipe[2];

	if (pipe(err_pipe) == -1)
		return (-1);
	shell->pid = fork();
	if (shell->pid == 0)
	{
		close(err_pipe[0]);
		shell->error_fd = err_pipe[1];
	}
	else if (shell->pid > 0)
	{
		close(err_pipe[1]);
		shell->error_fds[index] = err_pipe[0];
	}
	else
	{
		close(err_pipe[0]);
		close(err_pipe[1]);
	}
	return (shell->pid);
}

void	read_single_cmd_err(t_data *shell)
{
	int	bytes;

	bytes = 0;
	if (shell->error_fd != -1)
	{
		bytes = read(shell->error_fd, shell->xmsg, sizeof(shell->xmsg) - 1);
		if (bytes > 0)
			shell->xmsg[bytes] = '\0';
		close(shell->error_fd);
		shell->error_fd = -1;
	}
}

void	read_child_err(t_data *shell)
{
	int	bytes;
	int	i;

	i = 0;
	bytes = 0;
	while (i < shell->cmd_count)
	{
		if (shell->error_fds[i] != -1)
		{
			bytes = read(shell->error_fds[i], \
shell->xmsg, sizeof(shell->xmsg) - 1);
			if (bytes > 0)
				shell->xmsg[bytes] = '\0';
			close(shell->error_fds[i]);
		}
		i++;
	}
}
