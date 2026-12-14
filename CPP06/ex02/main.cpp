#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <exception> 

Base *generate()
{
    int choice = std::rand() % 3;

    if (choice == 0)
        return new A();
    if (choice == 1)
        return new B();
    return new C();
}

void identify(Base *p)
{
    if (dynamic_cast<A *>(p) != NULL)
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B *>(p) != NULL)
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C *>(p) != NULL)
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknown type" << std::endl;
}

void identify(Base &p)
{
    try
    {
        (void)dynamic_cast<A &>(p);
        std::cout << "A" << std::endl;
        return;
    }
    catch (const std::exception &) 
    {
        std::cout << "Not a A type" << std::endl;
    }
    try
    {
        (void)dynamic_cast<B &>(p);
        std::cout << "B" << std::endl;
        return;
    }
    catch (const std::exception &) 
    {
        std::cout << "Not a B type" << std::endl;
    }
    try
    {
        (void)dynamic_cast<C &>(p);
        std::cout << "C" << std::endl;
        return;
    }
    catch (const std::exception &) 
    {
        std::cout << "Not a C type" << std::endl;
    }
}

int main()
{
    std::srand(static_cast<unsigned int>(std::time(0)));

    Base *base = generate();
    identify(base);
    identify(*base);
    delete base;
    return 0;
}
