/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_strjoin.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 19:57:26 by dfridlun          #+#    #+#             */
/*   Updated: 2025/08/10 22:42:11 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*build_path_strjoin(char const *str1, char const *str2)
{
	char		*res;
	size_t		i;
	size_t		j;

	res = ft_calloc(ft_strlen(str1) + ft_strlen(str2) + 2, sizeof(char));
	if (!res)
		return (0);
	i = 0;
	j = 0;
	while (str1[i] != '\0')
	{
		res[i] = str1[i];
		i++;
	}
	res[i] = '/';
	i++;
	while (str2[j] != '\0')
	{
		res[i + j] = str2[j];
		j++;
	}
	res[i + j] = '\0';
	return (res);
}
