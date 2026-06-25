#include "ThreadPool.h"
#include <iostream>
#include <string>

void ThreadPool::test(std::string say)
{
	std::cout << "You said \'" << say << "\'?" << std::endl;
}

void ThreadPool::start_threads()
{
	for (auto& thread : threads)
	{

	}
}

//initialize threads with this function
void ThreadPool::run()
{
	while (!stop)
	{
		//use lock, check queue, execute task
	}
}
