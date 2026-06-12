#include "ThreadPool.h"
#include <functional>
#include <string>
#include <iostream>
#include <iomanip>

using std::string;
using std::cout;
using std::endl;

void say_hi(std::string name)
{
	cout << name << " says \"HI!\"" << endl;
}

int main()
{
	ThreadPool T;

	auto func = [&T](auto&... args) { T.test(args...); };

	T.add_task(func, "Hello World!");

	auto func2 = &say_hi;

	T.add_task(func2, "Sean");

	return 0;
}
