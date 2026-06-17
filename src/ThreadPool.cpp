#include "ThreadPool.h"
#include <iostream>
#include <string>

void ThreadPool::test(std::string say)
{
	std::cout << "You said \'" << say << "\'?" << std::endl;
}

void ThreadPool::run()
{
}
