/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 16:25:02 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/17 17:30:57 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	heredoc_child(int write_fd, t_redir *redir, t_data *shell)
{
	char	*line_array[2];

	setup_signals_heredoc();
	line_array[1] = NULL;
	while (1)
	{
		line_array[0] = readline("> ");
		if (!line_array[0])
			break ;
		if (ft_strcmp(line_array[0], redir->filename) == 0)
		{
			free(line_array[0]);
			break ;
		}
		if (!redir->quotes)
			expander(shell, line_array);
		ft_putstr_fd(line_array[0], write_fd);
		ft_putchar_fd('\n', write_fd);
		free(line_array[0]);
	}
	close(write_fd);
}

static int	create_heredoc_fd(t_data *shell, t_redir *redir)
{
	pid_t	pid;
	int		pipefd[2];
	int		status;

	if (pipe(pipefd) == -1)
		return (-1);
	pid = fork();
	if (pid == -1)
	{
		close(pipefd[0]);
		close(pipefd[1]);
		return (-1);
	}
	if (pid == 0)
	{
		close(pipefd[0]);
		heredoc_child(pipefd[1], redir, shell);
		clean_and_exit(shell, NULL, 0);
	}
	close(pipefd[1]);
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	setup_signals_interactive();
	return (pipefd[0]);
}

static int	process_heredoc_redir(t_scmd *cmd, t_redir *redir, t_data *shell)
{
	int	hd_fd;

	hd_fd = create_heredoc_fd(shell, redir);
	if (hd_fd == -1)
	{
		cleanup_cmd_fds(shell);
		return (0);
	}
	if (cmd->in_fd != STDIN_FILENO)
		close(cmd->in_fd);
	cmd->in_fd = hd_fd;
	return (1);
}

int	preproc_heredoc(t_list *cmd_list, t_data *shell)
{
	t_list	*cmd_current;
	t_list	*rdr_current;
	t_scmd	*cmd;
	t_redir	*redir;

	cmd_current = cmd_list;
	while (cmd_current)
	{
		cmd = (t_scmd *)cmd_current->content;
		rdr_current = cmd->redir;
		while (rdr_current)
		{
			redir = (t_redir *)rdr_current->content;
			if (redir->type == REDIR_HEREDOC)
			{
				if (!process_heredoc_redir(cmd, redir, shell))
					return (0);
			}
			rdr_current = rdr_current->next;
		}
		cmd_current = cmd_current->next;
	}
	return (1);
}
