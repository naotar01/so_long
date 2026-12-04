#include "so_long.h"

static int	words(char *m, char c)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (m[i] != '\0')
	{
		while (m[i] == c && m[i] != '\0')
			i++;
		if (m[i] != c && m[i] != '\0')
		{
			count++;
			while (m[i] != c && m[i] != '\0')
				i++;
		}
	}
	return (count);
}

static char	*copy(char *str, char c)
{
	int		i;
	int		j;
	char	*mot;

	i = 0;
	j = 0;
	while (str[j] != '\0' && str[j] != c)
		j++;
	mot = (char *)malloc(sizeof(char) * (j + 1));
	if (mot == NULL)
		return (NULL);
	while (i < j)
	{
		mot[i] = str[i];
		i++;
	}
	mot[i] = '\0';
	return (mot);
}

int	ft_fill_split(char **s, char const *str, char c)
{
	int	i;

	i = 0;
	while (*str != '\0')
	{
		while (*str == c && *str != '\0')
			str++;
		if (*str != '\0')
		{
			s[i] = copy((char *)str, c);
			if (!s[i])
				return (-1);
			i++;
			while (*str != c && *str != '\0')
				str++;
		}
	}
	s[i] = NULL;
	return (0);
}

char	**ft_split(char const *str, char c)
{
	char	**s;
	int		words_count;

	if (!str)
		return (NULL);
	words_count = words((char *)str, c);
	s = (char **)malloc(sizeof(char *) * (words_count + 1));
	if (!s)
		return (NULL);
	if (ft_fill_split(s, str, c) == -1)
	{
		ft_free_split(s);
		return (NULL);
	}
	return (s);
}
