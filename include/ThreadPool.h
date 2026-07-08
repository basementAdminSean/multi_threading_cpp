#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <functional>
#include <future>

//template <class F, class Args...>
class ThreadPool
{
private:
	std::atomic<bool> stop;
	uint8_t thread_count;
	std::vector<std::thread> threads;
	std::queue<std::move_only_function<void()>> tasks;
	std::mutex queue_mutex;
	std::condition_variable condition;

public:

	bool end() { return stop; };
	void stop_threads();
	void start_threads();
	void run();
	void test(std::string say);

	ThreadPool(uint8_t count = 4, bool stop_val = false) : thread_count(count), stop(stop_val) {};

	template <typename F, typename... Args>
	auto add_task(F&& f, Args&&... args)
	{
		std::unique_lock<std::mutex> mtx(queue_mutex, std::defer_lock);

		//if (class_check(args...[0]))
		//{
			//std::cout << "This is a class..." << std::endl;
			auto func = [f = std::forward<F>(f), ...args = std::forward<Args>(args)]() mutable { return f(std::move(args...)); };
		//}
		//else
		//{
	//		std::cout << "This is not a class..." << std::endl;
		//	auto func = [f = std::forward<F>(f), ...args = std::forward<Args>(args)]() mutable { return f(std::move(args...)); };
		//}

		std::packaged_task task(std::move(func));
		std::future task_future = task.get_future();

		mtx.lock();
		tasks.emplace(std::move(task));
		mtx.unlock();

		return task_future;
	};
};

template <typename T>
bool class_check(T&& arg)
{
	return std::is_class_v<T>;
}
