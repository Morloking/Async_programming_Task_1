#include <iostream>
#include <vector>
#include <future>
#include <thread>
#include <cstddef>
#include <utility>
namespace {
	void Sort(std::vector<int>& vec) {
		for (std::size_t i = 0; i + 1 < vec.size(); ++i) {

			std::promise<std::size_t> promise;
			std::future<std::size_t> future = promise.get_future();

			std::thread t([&vec, &promise, i]()
				{
					std::size_t idx_min_el = i;
					for (std::size_t j = i + 1; j < vec.size(); ++j) {
						if (vec[j] < vec[idx_min_el]) { idx_min_el = j; }
					}
					promise.set_value(idx_min_el);
				});
			
			std::size_t f_idx_min_el = future.get();
			t.join();
			if (f_idx_min_el != i) { std::swap(vec[f_idx_min_el], vec[i]); }
		}
	}

	void Print(const std::vector<int>& vec) { // for test
		for (const auto& el : vec) {
			std::cout << el << " ";
		}
		std::cout << std::endl;
	}
}
int main() {
	std::vector<int> vec{ 5,3, 2,56, 1};
	std::cout << "Before: "; // for test
	Print(vec); // for test
	Sort(vec);
	std::cout << "After sort: "; // for test
	Print(vec); // for test
	return 0;
}