/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 15:20:19 by dfridlun          #+#    #+#             */
/*   Updated: 2025/08/27 15:28:13 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

# include "../libft/head/libft.h"

typedef enum e_shell_err
{
	SUCCESS,
	FAILURE,
	UNQUOTE,
	NO_MEM,
	INV_OPERATOR,
	NO_PERM = 126,
	NO_FILE = 127
}	t_shell_err;

typedef enum e_redir_type
{
	REDIR_IN,		// <
	REDIR_HEREDOC,	// <<
	REDIR_OUT,		// >
	REDIR_APPEND,	// >>
}	t_redir_type;

typedef enum e_redir_flag
{
	RF_NONE,
	RF_APPEND,
	RF_HEREDOC,
	RF_APPEND_HDOC,
}	t_redir_flag;

typedef enum e_error_type
{
	CMD_NOT_FOUND,
	PERMISSION_DENIED,
	NO_SUCH_FILE,
	IS_DIRECTORY,
	NOT_DIRECTORY,
	FORK_FAILED,
	PIPE_FAILED,
	TOO_MANY_ARGS,
	NUMERIC_ARG_REQ,
	HOME_NOT_SET,
	OLDPWD_NOT_SET,
	INVALID_IDENTIFIER,
	UNKNOWN_ERR
}	t_err;

typedef struct s_env
{
	struct s_env	*next;
	char			*var;
	char			*value;
}	t_env;

typedef struct s_redir
{
	t_redir_type	type;
	int				quotes;
	char			*filename;
}	t_redir;

typedef struct s_scmd
{
	char			**full_cmd;
	char			*path;
	int				in_fd;
	int				out_fd;
	t_redir_flag	final_flag;
	t_list			*redir;
}	t_scmd;

typedef struct s_data
{
	t_list	*cmds;
	t_list	*history;
	t_env	*env;
	int		**pipe_fds;
	int		*error_fds;
	pid_t	pid;
	pid_t	*pids;
	char	*old_pwd;
	int		cmd_count;
	int		xstat;
	char	xmsg[256];
	int		error_fd;
}	t_data;

#endif
