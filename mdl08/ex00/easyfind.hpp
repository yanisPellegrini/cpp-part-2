#ifndef EASYFIND__HPP
# define EASYFIND__HPP

template <typename T>
int easyfind(T &list, int to_find)
{
	typename T::iterator it = std::find(list.begin(), list.end(), to_find);
	if (it == end)
	{
		return list.end();
	}
	return it;
}


#endif
