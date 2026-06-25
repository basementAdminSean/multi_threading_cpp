#include "ThreadPool.h"
#include <iostream>
#include <string>
#include <thread>

void ThreadPool::test(std::string say)
{
	std::cout << "You said \'" << say << "\'?" << std::endl;
}

void ThreadPool::start_threads()
{
	for (int i = 0; i < thread_count; i++)
	{
		std::thread t(run());
		threads.push_back()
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
