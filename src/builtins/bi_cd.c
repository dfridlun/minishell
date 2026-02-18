/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 18:52:05 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/17 17:24:10 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <linux/limits.h>

char	*expand_tilde(char *path, t_env **env)
{
	static char	expanded[PATH_MAX];
	char		*home;

	if (path[1] == '\0' || path[1] == '/')
	{
		home = get_env_val("HOME", env);
		if (!home)
			return (NULL);
		ft_strlcpy(expanded, home, PATH_MAX);
		if (path[1] == '/')
			ft_strcat(expanded, path + 1);
	}
	else
		return (path);
	return (expanded);
}

static char	*cd_minus(t_data *shell, t_env **env)
{
	char	*oldpwd;

	if (shell->old_pwd)
		oldpwd = shell->old_pwd;
	else
		oldpwd = get_env_val("OLDPWD", env);
	if (!oldpwd)
	{
		set_error_msg(shell, "cd", NULL, OLDPWD_NOT_SET);
		return (NULL);
	}
	printf("%s\n", oldpwd);
	return (oldpwd);
}

void	change_old_pwd(t_data *shell, char *cwd)
{
	if (cwd)
	{
		if (shell->old_pwd)
			free(shell->old_pwd);
		shell->old_pwd = ft_strdup(cwd);
	}
}

int	change_dir(char *path, t_data *shell, t_env **env)
{
	char	newpwd[PATH_MAX];
	char	cwd[PATH_MAX];

	getcwd(cwd, sizeof(cwd));
	if (!path)
		return (1);
	if (chdir(path) == -1)
	{
		if (errno == ENOENT)
			set_error_msg(shell, "cd", path, NO_SUCH_FILE);
		else if (errno == ENOTDIR)
			set_error_msg(shell, "cd", path, NOT_DIRECTORY);
		else if (errno == EACCES)
			set_error_msg(shell, "cd", path, PERMISSION_DENIED);
		else
			set_error_msg(shell, "cd", path, 25);
		return (1);
	}
	if (shell->old_pwd)
		set_env_var("OLDPWD", shell->old_pwd, env);
	if (getcwd(newpwd, sizeof(newpwd)))
		set_env_var("PWD", newpwd, env);
	shell->xstat = 0;
	change_old_pwd(shell, cwd);
	return (0);
}

int	mini_cd(char **args, t_env **env, t_data *shell)
{
	char	*path;

	if (args[1] && args[2])
		return (set_error_msg(shell, "cd", NULL, TOO_MANY_ARGS));
	if (!args[1])
	{
		path = get_env_val("HOME", env);
		if (!path)
			return (set_error_msg(shell, "cd", NULL, HOME_NOT_SET));
	}
	else if (ft_strcmp(args[1], "-") == 0)
		path = cd_minus(shell, env);
	else if (args[1][0] == '~')
		path = expand_tilde(args[1], env);
	else
		path = args[1];
	return (change_dir(path, shell, env));
}
