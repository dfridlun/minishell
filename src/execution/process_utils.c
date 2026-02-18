/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 16:10:28 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/17 18:44:31 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute_child_p(t_scmd *cmd, char *cmd_path, t_data *shell)
{
	char	**envp_array;

	setup_signals_exec();
	if (shell->error_fd != -1)
	{
		close(shell->error_fd);
		shell->error_fd = -1;
	}
	if (setup_redirects(shell, cmd, 0) == -1)
		clean_and_exit(shell, cmd_path, FAILURE);
	if (is_builtin(cmd->full_cmd[0]))
		exec_child_builtin(shell, cmd, cmd_path);
	envp_array = convert_env_to_array(shell->env);
	if (!envp_array)
		clean_and_exit(shell, cmd_path, FAILURE);
	execve(cmd_path, cmd->full_cmd, envp_array);
	free_array(envp_array);
	perror("execve");
	clean_and_exit(shell, cmd_path, NO_PERM);
}

void	exec_pipe_child(t_data *shell, t_scmd *cmd)
{
	char	*cmd_path;
	char	**envp_array;

	signal(SIGINT, SIG_IGN);
	if (setup_redirects(shell, cmd, 0) == -1)
		clean_and_exit(shell, NULL, FAILURE);
	if (is_builtin(cmd->full_cmd[0]))
		exec_child_builtin(shell, cmd, NULL);
	cmd_path = find_executable(cmd->full_cmd[0], &shell->env);
	if (!cmd_path)
	{
		set_error_msg(shell, cmd->full_cmd[0], NULL, CMD_NOT_FOUND);
		clean_and_exit(shell, NULL, shell->xstat);
	}
	setup_signals_exec();
	envp_array = convert_env_to_array(shell->env);
	if (!envp_array)
		clean_and_exit(shell, cmd_path, FAILURE);
	execve(cmd_path, cmd->full_cmd, envp_array);
	free_array(envp_array);
	perror("execve");
	set_error_msg(shell, cmd->full_cmd[0], NULL, PERMISSION_DENIED);
	clean_and_exit(shell, cmd_path, shell->xstat);
}

int	wait_for_child(pid_t pid, char *cmd_path)
{
	int	status;
	int	exit_code;
	int	sig;

	setup_signal_exec_parent();
	waitpid(pid, &status, 0);
	if (cmd_path)
		free(cmd_path);
	if (WIFEXITED(status))
		exit_code = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		sig = WTERMSIG(status);
		if (sig == SIGINT)
			ft_putchar_fd('\n', STDOUT_FILENO);
		else if (sig == SIGQUIT)
			ft_putstr_fd("Quit: (core dumped)\n", STDOUT_FILENO);
		exit_code = 128 + sig;
	}
	else
		exit_code = 0;
	return (exit_code);
}

int	handle_fork_err(char *cmd_path)
{
	perror("fork failed");
	free(cmd_path);
	return (1);
}

int	wait_for_pipe_completion(t_data *shell, int last_cmd)
{
	setup_signal_pipe();
	wait_for_all(shell, last_cmd);
	cleanup_pipe_resources(shell);
	return (shell->xstat);
}
