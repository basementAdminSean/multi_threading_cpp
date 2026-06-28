#include "ThreadPool.h"
#include <iostream>
#include <string>
#include <thread>
#include <mutex>

void ThreadPool::test(std::string say)
{
	std::unique_lock<std::mutex> mtx(cout_mtx);

	std::cout << "You said \'" << say << "\'?" << std::endl;
}

void ThreadPool::start_threads()
{
	for (int i = 0; i < thread_count; i++)
	{
		std::thread t(&ThreadPool::run, this);
		t.detach();
	}
}

//initialize threads with this function
void ThreadPool::run()
{
	std::unique_lock<std::mutex> mtx(queue_mutex, std::defer_lock);
	std::move_only_function<void()> task;

	std::cout << "I am running..." << std::endl;

	while (!stop)
	{
		//use lock, check queue, execute task
		if (!tasks.empty())
		{
			mtx.lock();

			task = std::move(tasks.front());
			tasks.pop();

			mtx.unlock();

			task();
		}
	}
}
