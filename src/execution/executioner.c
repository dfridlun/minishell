/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executioner.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 19:24:19 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/18 15:37:46 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	execute_bi_cmd(t_data *shell, t_scmd *cmd)
{
	int	status;

	if (cmd->redir || cmd->in_fd != STDIN_FILENO \
|| cmd->out_fd != STDOUT_FILENO)
	{
		if (fork_with_err_pipe(shell) == -1)
			return (1);
		if (shell->pid == 0)
		{
			if (setup_redirects(shell, cmd, 0) == -1)
				clean_and_exit(shell, NULL, FAILURE);
			exec_child_builtin(shell, cmd, NULL);
		}
		else if (shell->pid > 0)
		{
			status = wait_for_child(shell->pid, NULL);
			read_single_cmd_err(shell);
			return (status);
		}
		else
			return (perror("fork"), 1);
	}
	return (builtins_redirect(shell, *cmd));
}

int	execute_ext_cmd(t_data *shell, t_scmd *cmd)
{
	char	*executable;

	executable = find_executable(cmd->full_cmd[0], &shell->env);
	if (!executable)
		return (set_error_msg(shell, cmd->full_cmd[0], NULL, CMD_NOT_FOUND));
	shell->pid = fork();
	if (shell->pid == 0)
		execute_child_p(cmd, executable, shell);
	else if (shell->pid > 0)
		return (wait_for_child(shell->pid, executable));
	return (handle_fork_err(executable));
}

int	execute_command(t_data *shell, t_scmd *cmd)
{
	setup_redirects(shell, cmd, 1);
	if (!cmd || !cmd->full_cmd || !cmd->full_cmd[0])
		return (0);
	if (is_builtin(cmd->full_cmd[0]))
		shell->xstat = execute_bi_cmd(shell, cmd);
	else
		shell->xstat = execute_ext_cmd(shell, cmd);
	if (cmd->in_fd != STDIN_FILENO)
	{
		close(cmd->in_fd);
		cmd->in_fd = STDIN_FILENO;
	}
	if (cmd->out_fd != STDOUT_FILENO)
	{
		close(cmd->out_fd);
		cmd->out_fd = STDOUT_FILENO;
	}
	return (shell->xstat);
}

int	execute_pipeline(t_list *cmd_list, t_data *shell)
{
	t_list	*current;
	t_scmd	*cmd;
	int		index;

	if (!cmd_list || !shell)
		return (shell->xstat);
	shell->cmd_count = init_cmd_fds(cmd_list);
	if (!preproc_heredoc(cmd_list, shell))
		return (1);
	if (shell->cmd_count == 1)
		return (execute_command(shell, cmd_list->content));
	if (init_exec(shell) != 1)
		return (1);
	current = cmd_list;
	index = 0;
	while (current)
	{
		cmd = (t_scmd *)current->content;
		if (!execute_pipeline_cmd(shell, cmd, index))
			return (1);
		current = current->next;
		index++;
	}
	close_all_pipes_parent(shell);
	return (wait_for_pipe_completion(shell, shell->cmd_count - 1));
}

int	execute_pipeline_cmd(t_data *shell, t_scmd *cmd, int index)
{
	if (fork_with_err_pipe_indexed(shell, index) == -1)
		return (0);
	if (shell->pid == 0)
	{
		setup_pipe_child_fds(shell, index);
		exec_pipe_child(shell, cmd);
	}
	else if (shell->pid > 0)
	{
		shell->pids[index] = shell->pid;
	}
	else
	{
		perror("fork error");
		cleanup_exec(shell);
		return (0);
	}
	return (1);
}
