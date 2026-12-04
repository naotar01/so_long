#include "so_long.h"

void	*ft_memcpy(void *dest, const void *src, size_t t)
{
	size_t		i;
	char		*d;
	char		*s;

	i = 0;
	d = (char *)dest;
	s = (char *)src;
	if (d == NULL && s == NULL)
		return (NULL);
	while (i < t)
	{
		d[i] = s[i];
		i++;
	}
	return (d);
}

int	size(int n)
{
	int	i;

	i = 1;
	if (n < 0)
	{
		i++;
		n = n * -1;
	}
	while (n >= 10)
	{
		n = n / 10;
		i++;
	}
	return (i);
}

char	*ft_itoa(int n)
{
	char	*str;
	int		i;
	int		sign;

	sign = 0;
	i = size(n);
	if (n == -2147483648)
		return (ft_strdup("-2147483648"));
	str = malloc (sizeof(char) * (i + 1));
	if (str == NULL)
		return (NULL);
	str[i] = 0;
	if (n < 0)
	{
		sign = 1;
		n = n * -1;
		str[0] = '-';
	}
	while (sign < i--)
	{
		str[i] = (n % 10) + '0';
		n = n / 10;
	}
	return (str);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] == s2[i] && s1[i] != '\0' && s2[i] != '\0')
	{
		i++;
	}
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

void	ft_free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i] != NULL)
	{
		free(split[i]);
		split[i] = NULL;
		i++;
	}
	free(split);
	split = NULL;
}
