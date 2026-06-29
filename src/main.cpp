#include "ThreadPool.h"
#include <functional>
#include <string>
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>

using std::string;
using std::cout;
using std::cin;
using std::endl;

void say_hi(string name)
{
	cout << name << " says \"HI!\"" << endl;
}

void add_tasks_continuous(ThreadPool& T)
{
	using namespace std::chrono_literals;
	//string test = "Sean";

	while (!T.end())
	{
		auto func = [&T](auto args) { T.test(args); };

		T.add_task(func, "Hello World!");

		auto func2 = &say_hi;

		T.add_task(func2, "Sean");

		//std::this_thread::sleep_for(123ms);
	}
}

int main()
{
	ThreadPool T;
	T.start_threads();

	std::thread t(add_tasks_continuous, std::ref(T));

	//auto func = [&T](auto&... args) { T.test(args...); };

	//T.add_task(func, "Hello World!");

	//auto func2 = &say_hi;

	//T.add_task(func2, "Sean");

	string answer = "";
	cout << "Kill thread pool? (y/N)" << endl;
	cin >> answer;

	if (answer == "y")
	{
		T.stop_threads();
	}

	t.join();

	return 0;
}
