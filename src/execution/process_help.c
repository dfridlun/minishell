/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_help.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 16:33:49 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/17 16:51:14 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_last_cmd(t_data *shell, pid_t pid, int status, int last_cmd)
{
	if (pid != shell->pids[last_cmd])
		return (0);
	if (WIFEXITED(status) && WTERMSIG(status) == SIGINT)
		shell->xstat = WEXITSTATUS(status);
	else if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
		ft_putchar_fd('\n', STDOUT_FILENO);
	else
		shell->xstat = 0;
	return (1);
}

int	wait_for_all(t_data *shell, int last_cmd)
{
	int		status;
	int		remaining;
	pid_t	pid;

	remaining = shell->cmd_count;
	while (remaining > 0)
	{
		pid = wait(&status);
		if (pid == -1)
			break ;
		handle_last_cmd(shell, pid, status, last_cmd);
		remaining--;
	}
	return (shell->xstat);
}

void	cleanup_pipe_resources(t_data *shell)
{
	read_child_err(shell);
	free(shell->pids);
	shell->pids = NULL;
	cleanup_exec(shell);
}
