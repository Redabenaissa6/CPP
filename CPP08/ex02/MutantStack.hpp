#ifndef MUTANTSTACK_HPP
# define MUTANTSTACK_HPP

# include <stack>

// std::stack is only an "adapter": it hides a real container (a deque by
// default) in a PROTECTED attribute called "c". Since we inherit from
// stack, we can reach that "c" and give its iterators to the outside.
template <typename T>
class MutantStack : public std::stack<T>
{
	public:
		// Shortcut names: "MutantStack<int>::iterator" will work
		// "typename" is needed because the type depends on the template.
		typedef typename std::stack<T>::container_type::iterator				iterator;
		typedef typename std::stack<T>::container_type::const_iterator			const_iterator;
		typedef typename std::stack<T>::container_type::reverse_iterator		reverse_iterator;
		typedef typename std::stack<T>::container_type::const_reverse_iterator	const_reverse_iterator;

		// Orthodox Canonical Form: we just forward to std::stack
		MutantStack(void) : std::stack<T>() {}
		MutantStack(MutantStack const &other) : std::stack<T>(other) {}
		MutantStack	&operator=(MutantStack const &other)
		{
			std::stack<T>::operator=(other);
			return (*this);
		}
		~MutantStack(void) {}

		// The new feature: iterators on the underlying container.
		// bottom of the stack -> top of the stack
		iterator		begin(void) { return (this->c.begin()); }
		iterator		end(void) { return (this->c.end()); }
		const_iterator	begin(void) const { return (this->c.begin()); }
		const_iterator	end(void) const { return (this->c.end()); }

		// top of the stack -> bottom of the stack
		reverse_iterator		rbegin(void) { return (this->c.rbegin()); }
		reverse_iterator		rend(void) { return (this->c.rend()); }
		const_reverse_iterator	rbegin(void) const { return (this->c.rbegin()); }
		const_reverse_iterator	rend(void) const { return (this->c.rend()); }
};

#endif
