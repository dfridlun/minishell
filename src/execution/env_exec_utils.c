/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_exec_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 16:16:52 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/17 19:03:49 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_env_val_from_list(char	*var_name, t_env *env)
{
	t_env	*current;

	if (!env || !var_name)
		return (NULL);
	current = env;
	while (current)
	{
		if (current->var && ft_strcmp(current->var, var_name) == 0)
			return (current->value);
		current = current->next;
	}
	return (NULL);
}

char	**convert_env_to_array(t_env *env)
{
	t_env	*current;
	char	**env_array;
	int		i;

	i = count_env_vars(env);
	if (i == 0)
		return (NULL);
	env_array = malloc(sizeof(char *) * (i + 1));
	if (!env_array)
		return (NULL);
	current = env;
	i = 0;
	while (current)
	{
		if (current->value)
		{
			env_array[i] = create_env_string(current->var, current->value);
			if (!env_array[i])
				return (free_partial_array(env_array, i), NULL);
			i++;
		}
		current = current->next;
	}
	env_array[i] = NULL;
	return (env_array);
}

int	count_env_vars(t_env *env)
{
	t_env	*current;
	int		count;

	count = 0;
	current = env;
	while (current)
	{
		count++;
		current = current->next;
	}
	return (count);
}

char	*create_env_string(char *var, char *value)
{
	char	*env_string;
	char	*temp;

	if (!var || !value)
		return (NULL);
	temp = ft_strjoin(var, "=");
	if (!temp)
	{
		perror("Failed to create environment string");
		return (NULL);
	}
	env_string = ft_strjoin(temp, value);
	free(temp);
	return (env_string);
}

void	free_partial_array(char **array, int count)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (i < count)
	{
		if (array[i])
			free(array[i]);
		i++;
	}
	free(array);
}
