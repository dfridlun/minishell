/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 14:06:47 by dfridlun          #+#    #+#             */
/*   Updated: 2025/08/25 14:28:36 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_err	set_errtype(void)
{
	t_err	etype;

	if (errno == EACCES)
		etype = PERMISSION_DENIED;
	else if (errno == ENOENT)
		etype = NO_SUCH_FILE;
	else if (errno == EISDIR)
		etype = IS_DIRECTORY;
	else if (errno == ENOTDIR)
		etype = NOT_DIRECTORY;
	else
		etype = UNKNOWN_ERR;
	return (etype);
}
