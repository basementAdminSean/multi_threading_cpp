#include "ThreadPool.h"
#include <functional>
#include <string>
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>

using std::string;
using std::cout;
using std::endl;

void say_hi(std::string name)
{
	cout << name << " says \"HI!\"" << endl;
}

int main()
{

	using namespace std::chrono_literals;

	ThreadPool T;
	T.start_threads();

	auto func = [&T](auto&... args) { T.test(args...); };

	T.add_task(func, "Hello World!");

	auto func2 = &say_hi;

	T.add_task(func2, "Sean");

	std::this_thread::sleep_for(2000ms);

	return 0;
}
