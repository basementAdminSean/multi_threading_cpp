#include "ThreadPool.h"
#include <iostream>
#include <string>
#include <thread>
#include <mutex>

void ThreadPool::test(std::string say)
{
	std::cout << "You said \'" << say << "\'?" << std::endl;
}

void ThreadPool::start_threads()
{
	for (int i = 0; i < thread_count; i++)
	{
		std::thread t(&ThreadPool::run, this);
		threads.emplace_back(std::move(t));
	}
}

void ThreadPool::stop_threads()
{
	stop = true;

	for (std::thread& t : threads)
	{
		t.join();
	}
}

//generic run function for all threads in pool which grabs tasks
void ThreadPool::run()
{
	std::unique_lock<std::mutex> mtx(queue_mutex, std::defer_lock);
	std::move_only_function<void()> task;

	do 
	{
		mtx.lock();

		if (!tasks.empty())
		{
			task = std::move(tasks.front());
			tasks.pop();

			mtx.unlock();

			task();
		}
		else
		{
			mtx.unlock();
		}

	} while (!stop);
}
