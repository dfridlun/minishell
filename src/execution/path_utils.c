/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 16:03:44 by dfridlun          #+#    #+#             */
/*   Updated: 2025/08/10 22:42:20 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*build_full_path(char *dir, char *cmd)
{
	char	*full_path;

	full_path = build_path_strjoin(dir, cmd);
	if (!full_path)
		return (NULL);
	return (full_path);
}

char	*search_directories(char *cmd, char **paths)
{
	char	*full_path;
	int		i;

	i = 0;
	while (paths[i])
	{
		full_path = build_full_path(paths[i], cmd);
		if (full_path)
		{
			if (access(full_path, X_OK) == 0)
				return (full_path);
			free (full_path);
		}
		i++;
	}
	return (NULL);
}

char	*find_executable(char *cmd, t_env **env)
{
	char	**paths;
	char	*path_env;
	char	*result;

	if (!cmd || !cmd[0])
		return (NULL);
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, X_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	path_env = get_env_val("PATH", env);
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	result = search_directories(cmd, paths);
	free_array(paths);
	return (result);
}
