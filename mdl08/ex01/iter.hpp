#ifndef ITER_HPP
# define ITER_HPP

template <typename T, typename F>
void iter(T *tabs, long const size, void (*f)(F &))
{
	for(long incr = 0; incr < size; incr++)
	{
		f(tabs[incr]);
	}
}
#endif
