#ifndef WHATEVER_HPP
# define WHATEVER_HPP

template <typename T>
void iter(T *tabs, long const size, void (*f)(T &))
{
	for(long incr = 0; incr < size; incr++)
	{
		f(tabs[incr]);
	}
}
template <typename T>
void incrementer(T i){ i++ };

#endif
