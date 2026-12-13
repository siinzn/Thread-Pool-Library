
#include <cmath>
#include <cstddef>
#include "../include/benchmark.h"

double test_work(size_t input) {
	double total = static_cast<double>(input);
	for (size_t i = 1; i <= 30000; ++i) {
		total += std::sin(total) * std::cos(i) + std::sqrt(i);
	}
	return total;
}

void run_benchmarks() {
	// Benchmark 1
	size_t tasks = 1000;
	double ret = 0;
	auto seq_loop_start = std::chrono::steady_clock::now();
	for (size_t i = 0; i < tasks; i++)
	{
		ret += test_work(100 + i);
	}
	auto seq_loop_end = std::chrono::steady_clock::now();
	auto seq_time_taken = std::chrono::duration<double, std::milli>(seq_loop_end - seq_loop_start);
	std::cout << "Result check: " << ret << "\n"; // keeping this forces cpp to actually compute ret otherwise it'd throw it awy,i checked wiht deleting this line time dropped to 0
	std::cout << "Sequential Benchmark: " << seq_time_taken.count() << "\n";


	// Benchmark 2
	std::vector<std::thread> threads_vector;
	std::vector<double> threads_results(tasks);
	threads_vector.reserve(tasks);
	auto thread_per_task_start = std::chrono::steady_clock::now();
	for (size_t i = 0; i < tasks; i++)
	{
		threads_vector.emplace_back([&threads_results, i]() {
			threads_results[i] = test_work(100 + i);
			});
	}
	for (std::thread& t: threads_vector)
	{
		if (t.joinable()) t.join();
	}
	auto thread_per_task_end = std::chrono::steady_clock::now();
	auto thread_per_task_time_taken = std::chrono::duration<double, std::milli>(thread_per_task_end - thread_per_task_start);
	double checksum = 0;
	for (double val : threads_results) {
		checksum += val;
	}
	std::cout << "Result Check: " << checksum << "\n";
	std::cout << "Thread per Task Benchmark: " << thread_per_task_time_taken.count() << "\n";

	// BENCHMARK 3 - THREADPOOL	
	double pool_sum = 0;
	ThreadPool pool(std::thread::hardware_concurrency()); // how many concurrent threads the system supports
	std::vector<std::future<double>> pool_results;
	pool_results.reserve(tasks);
	auto pool_start = std::chrono::steady_clock::now();
	for (size_t i = 0; i < tasks; i++)
	{
		pool_results.push_back(pool.submit(test_work, 100 + i));
	}
	for (auto &r : pool_results)
	{
		pool_sum += r.get();
	}
	auto pool_end = std::chrono::steady_clock::now();
	auto pool_time_taken = std::chrono::duration<double, std::milli>(pool_end - pool_start);
	std::cout << "Result Check: " << pool_sum << "\n";
	std::cout << "Threadpool Benchmark: " << pool_time_taken.count() << "\n";
}

/*
BENCHMARK RESULTS

1. Sequential Benchmark

Result check : 3.46468e+09
Sequential Benchmark : 583.954

2. Thread per Task Benchmark

Result Check : 3.46468e+09
Thread per Task Benchmark : 60.5229

3. ThreadPool Benchmark

Result Check : 3.46468e+09
Threadpool Benchmark : 51.4804

Clearly, threadpool wins here.
*/
