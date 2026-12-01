#ifndef ARRAY_HPP
# define ARRAY_HPP

template <typename T> class Array
{
	private:
		T *array;
		int size;
	public:
		Array();
		Array(unsigned int n);
		Array(Array const & other);
		Array & operator=(Array const & other);
		~Array();
		T &	operrator=(Array const & other);

}
#endif
