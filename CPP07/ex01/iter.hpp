#ifndef ITER_HPP
# define ITER_HPP

# include <cstddef>

// T = type of the elements. For a const array, T becomes "const something",
//     so const and non-const arrays both work with this single template.
// F = type of the function. It can take T& or T const&.
template <typename T, typename F>
void	iter(T *array, std::size_t const length, F function)
{
	if (array == NULL)
		return ;
	for (std::size_t i = 0; i < length; i++)
		function(array[i]);
}

#endif
