/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 19:57:36 by dfridlun          #+#    #+#             */
/*   Updated: 2025/08/10 22:46:48 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_env_val(const char *name, t_env **env)
{
	t_env	*current;

	if (!name || !env)
		return (NULL);
	current = *env;
	while (current)
	{
		if (!ft_strcmp(current->var, name))
			return (current->value);
		current = current->next;
	}
	return (NULL);
}

size_t	ft_strcat(char *dst, const char *src)
{
	const char	*odst;
	const char	*osrc;
	size_t		dlen;

	odst = dst;
	osrc = src;
	while (*dst != '\0')
		dst++;
	dlen = dst - odst;
	while (*src != '\0' )
	{
		*dst++ = *src;
		src++;
	}
	*dst = '\0';
	return (dlen + (src - osrc));
}

void	set_env_var(const char *name, const char *val, t_env **env)
{
	t_env	*current;
	t_env	*new_node;

	current = *env;
	while (current)
	{
		if (strcmp(current->var, name) == 0)
		{
			free(current->value);
			current->value = ft_strdup(val);
			return ;
		}
		current = current->next;
	}
	new_node = malloc(sizeof(t_env));
	if (!new_node)
		return ;
	new_node->var = ft_strdup(name);
	new_node->value = ft_strdup(val);
	new_node->next = NULL;
	ft_envlstadd_back(env, new_node);
}
