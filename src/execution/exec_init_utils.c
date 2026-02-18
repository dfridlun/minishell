/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_init_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 16:15:25 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/01 16:18:14 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	init_exec(t_data *shell)
{
	if (!shell)
		return (0);
	shell->pids = malloc(sizeof(pid_t) * shell->cmd_count);
	if (!shell->pids)
		return (NO_MEM);
	if (!init_error_fds(shell))
		return (0);
	return (init_pipes(shell));
}

int	init_cmd_fds(t_list *cmd_list)
{
	t_list	*current;
	t_scmd	*cmd;
	int		len;

	len = ft_lstsize(cmd_list);
	current = cmd_list;
	while (current)
	{
		cmd = (t_scmd *)current->content;
		cmd->in_fd = STDIN_FILENO;
		cmd->out_fd = STDOUT_FILENO;
		current = current->next;
	}
	return (len);
}

void	cleanup_exec(t_data *shell)
{
	int	i;

	if (!shell)
		return ;
	if (shell->pipe_fds)
	{
		i = 0;
		while (i < shell->cmd_count - 1)
		{
			free(shell->pipe_fds[i]);
			i++;
		}
		free(shell->pipe_fds);
		shell->pipe_fds = NULL;
	}
	if (shell->error_fds)
	{
		free(shell->error_fds);
		shell->error_fds = NULL;
	}
}

void	exec_child_builtin(t_data *shell, t_scmd *cmd, char *path)
{
	builtins_redirect(shell, *cmd);
	clean_and_exit(shell, path, shell->xstat);
}
