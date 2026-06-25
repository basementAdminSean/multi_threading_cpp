#pragma once
#include <iostream>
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
	bool stop;
	uint8_t thread_count;
	std::vector<std::thread> threads;
	std::queue<std::move_only_function<void()>> tasks;
	std::mutex queue_mutex;
	std::condition_variable condition;

public:

	void start_threads();
	void run();
	void test(std::string say);

	ThreadPool(uint8_t count = 4, bool stop_val = false) : thread_count(count), stop(stop_val) {};

	template <typename F, typename... Args>
	auto add_task(F&& f, Args&&... args)
	{
		auto func = [f = std::forward<F>(f), ...args = std::forward<Args>(args)](){ return f(args...); };

		std::packaged_task task(std::move(func));
		std::future task_future = task.get_future();

		tasks.emplace(std::move(task));

		return task_future;
	};
};
