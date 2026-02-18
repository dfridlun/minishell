/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 16:19:15 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/01 19:41:49 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	fd_redirect(int fd, int target_fd)
{
	if (fd == target_fd)
		return ;
	dup2(fd, target_fd);
	close(fd);
}

int	open_redir_file(t_data *shell, char *filename, int type)
{
	int		fd;
	int		flags;
	t_err	etype;

	if (type == REDIR_IN)
		fd = open(filename, O_RDONLY);
	else
	{
		flags = O_WRONLY | O_CREAT;
		if (type == REDIR_APPEND)
			flags |= O_APPEND;
		else
			flags |= O_TRUNC;
		fd = open(filename, flags, 0644);
	}
	if (fd == -1)
	{
		etype = set_errtype();
		set_error_msg(shell, filename, NULL, etype);
		shell->xstat = 1;
	}
	return (fd);
}

int	process_single_redir(t_data *shell, t_redir *redir, int flag)
{
	int	fd;
	int	target_fd;

	fd = open_redir_file(shell, redir->filename, redir->type);
	if (fd == -1)
		return (-1);
	if (flag)
		return (close(fd), 0);
	if (redir->type == REDIR_IN)
		target_fd = STDIN_FILENO;
	else
		target_fd = STDOUT_FILENO;
	fd_redirect(fd, target_fd);
	return (0);
}

int	handle_redirections(t_data *shell, t_scmd *cmd, int flag)
{
	t_list	*current;
	t_redir	*redir;

	if (!cmd || !cmd->redir)
		return (0);
	current = cmd->redir;
	while (current)
	{
		redir = (t_redir *)current->content;
		if (redir->type == REDIR_HEREDOC)
		{
			current = current->next;
			continue ;
		}
		if (process_single_redir(shell, redir, flag) == -1)
			return (-1);
		current = current->next;
	}
	return (0);
}

int	setup_redirects(t_data *shell, t_scmd *cmd, int flag)
{
	if (!cmd)
		return (0);
	if (cmd->in_fd != STDIN_FILENO && !flag)
	{
		dup2(cmd->in_fd, STDIN_FILENO);
		close(cmd->in_fd);
	}
	if (cmd->out_fd != STDOUT_FILENO && !flag)
	{
		dup2(cmd->out_fd, STDOUT_FILENO);
		close(cmd->out_fd);
	}
	return (handle_redirections(shell, cmd, flag));
}
