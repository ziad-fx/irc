#include "../includes/utils.hpp"
static int check_overflow(size_t result, int c)
{
    if (result > ((2147483647ULL - c) / 10))
        return (-1);
    return (1);
}

int	ft_atoi(const char *str)
{
	int				i;
	size_t			result;

	i = 0;
	result = 0;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
    if (str[i] == '-')
        return (-1);
    while (str[i] == '0')
    i++;
	while (str[i] == '0')
		i++;
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (check_overflow(result, (str[i] - '0')) < 0)
			return (-1);
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return ((int)result);
}

std::vector<std::string> split(const std::string& input)
{
    std::vector<std::string> result;
    std::string word;
    int i = 0;

    while(input[i])
    {
        if (std::isspace(input[i]))
        {
            if (!word.empty())
            {
                result.push_back(word);
                word.clear();
            }
        }
        else
        {
            word += input[i];
        }
        i++;
    }
    
    if (!word.empty())
        result.push_back(word);
    
    return result;
}


std::vector<std::string> split_users(const std::string& input)
{
    std::vector<std::string> result;
    std::string word;
    int i = 0;

    while(input[i])
    {
        if (input[i] == ',')
        {
            if (!word.empty())
            {
                result.push_back(word);
                word.clear();
            }
        }
        else
        {
            word += input[i];
        }
        i++;
    }
    
    if (!word.empty())
        result.push_back(word);
    
    return result;
}
