#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <vector>

std::vector<std::string> split(const std::string& input);
std::vector<std::string> split_users(const std::string& input);
int	ft_atoi(const char *str);
std::string trim(std::string &input);
#endif
