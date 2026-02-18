/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_shell.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 16:44:03 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/18 15:54:59 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	cleanup_scmd(void *content)
{
	t_scmd	*cmd;
	int		i;

	cmd = (t_scmd *)content;
	if (!cmd)
		return ;
	i = 0;
	if (cmd->full_cmd)
	{
		while (cmd->full_cmd[i])
		{
			free(cmd->full_cmd[i]);
			i++;
		}
		free(cmd->full_cmd);
	}
	if (cmd->path)
		free(cmd->path);
	if (cmd->redir)
		ft_lstclear(&cmd->redir, free_redir_node);
	free(cmd);
}

void	cleanup_exec_data(t_data *shell)
{
	int	i;

	if (!shell)
		return ;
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
				free(shell->pipe_fds[i]);
			}
			i++;
		}
	}
	if (shell->pids)
	{
		free(shell->pids);
		shell->pids = NULL;
	}
}

void	cleanup_shell(t_data *shell)
{
	if (!shell)
		return ;
	if (shell->cmds)
		ft_lstclear(&shell->cmds, cleanup_scmd);
	if (shell->history)
		ft_lstclear(&shell->history, free);
	if (shell->env)
		free_envlist(shell->env);
	if (shell->old_pwd)
		free(shell->old_pwd);
	cleanup_exec_data(shell);
}

void	cleanup_child_process(t_data *shell)
{
	cleanup_cmd_fds(shell);
	cleanup_pipe_fds(shell);
	cleanup_error_fds(shell);
	cleanup_shell(shell);
}

void	clean_and_exit(t_data *shell, char *cmd_path, int status)
{
	if (status >= 300)
	{
		ft_putstr_fd("exit\n", STDOUT_FILENO);
		status -= 300;
	}
	print_err_msg(shell);
	cleanup_child_process(shell);
	if (cmd_path)
		free(cmd_path);
	if (shell->error_fd != -1)
		close(shell->error_fd);
	exit(status);
}
