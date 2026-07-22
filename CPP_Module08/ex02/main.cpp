
#include <iostream>
#include <list>
#include <stack>

int main()
{
    std::list<int> mstack;
    mstack.push_back(5);
    mstack.push_back(17);
    std::cout << mstack.back() << std::endl;
    mstack.pop_back();
    std::cout << mstack.size() << std::endl;
    mstack.push_back(3);
    mstack.push_back(5);
    mstack.push_back(737);
    mstack.push_back(0);

    std::list<int>::iterator it = mstack.begin();
    std::list<int>::iterator ite = mstack.end();
    ++it;
    --it;
    while (it != ite)
    {
        std::cout << *it << std::endl;
        ++it;
    }

    std::stack<int, std::list<int> > s(mstack);

    std::cout << "--- Reverse iteration ---" << std::endl;
    for (std::list<int>::reverse_iterator rit = mstack.rbegin(); rit != mstack.rend(); ++rit)
        std::cout << *rit << std::endl;

    std::cout << "--- Const iteration ---" << std::endl;
    const std::list<int> cmstack = mstack;
    for (std::list<int>::const_iterator cit = cmstack.begin(); cit != cmstack.end(); ++cit)
        std::cout << *cit << std::endl;

    return 0;
}

/*
int main()
{
MutantStack<int> mstack;
mstack.push(5);// Stack now contains: 5
mstack.push(17);// Stack now contains: 5 (bottom), 17 (top)
std::cout << mstack.top() << std::endl; // Outputs: 17
mstack.pop();// Stack now contains: 5
std::cout << mstack.size() << std::endl;// Stack size is 1
mstack.push(3); // Stack now contains: 5 (bottom), 3 (top)
mstack.push(5); // Stack now contains: 5 (bottom), 3, 5 (top)
mstack.push(737);// Stack now contains: 5 (bottom), 3, 5, 737 (top)
//[...]
mstack.push(0); // Stack now contains: 5 (bottom), 3, 5, 737, 0 (top)
MutantStack<int>::iterator it = mstack.begin(); // `begin()` points to the bottom of the stack (first element pushed)
MutantStack<int>::iterator ite = mstack.end(); // `end()` points past the top of the stack (one past the last element)
++it; // Move iterator to the second element (3)
--it; // Move iterator back to the first element (5)
while (it != ite)
{
    // Iteration prints elements from bottom to top of the underlying container:
    // After pushes: 5, 3, 5, 737, 0  (5 was pushed first -> appears first here)
    std::cout << *it << std::endl;
++it;
}
std::stack<int> s(mstack);

	// Reverse iteration prints from stack top to bottom (LIFO order):
	// Expected sequence: 0, 737, 5, 3, 5
	std::cout << "--- Reverse iteration ---" << std::endl;
	for (MutantStack<int>::reverse_iterator rit = mstack.rbegin(); rit != mstack.rend(); ++rit)
		std::cout << *rit << std::endl;

	// Const iteration behaves like normal iteration but from a const object (read-only):
	std::cout << "--- Const iteration ---" << std::endl;
	const MutantStack<int> cmstack = mstack; // Create a const copy of the stack
	for (MutantStack<int>::const_iterator cit = cmstack.begin(); cit != cmstack.end(); ++cit) // Iterates from bottom to top, same as non-const iteration
		std::cout << *cit << std::endl;
return 0;
}*/