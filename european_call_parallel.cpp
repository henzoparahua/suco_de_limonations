#include <cmath>
#include <cstdint>
#include <numeric>
#include <random>
#include <thread>
#include <vector>

double european_call_parallel(int n_paths, int n_threads, double S0, double K,
                              double r, double sigma, double T) {
  struct alignas(64) Slot {
    double value = 0.0;
  };
  std::vector<Slot> partial_sums(n_threads);

  std::random_device rd;
  const uint64_t base_seed = rd(); // seed once
  std::vector<std::jthread> threads;
  threads.reserve(n_threads);

  for (int tid = 0; tid < n_threads; ++tid) {
    int paths_per_thread =
        n_paths / n_threads +
        (tid < n_paths % n_threads ? 1 : 0); // handle remainder
    threads.emplace_back([=, &partial_sums]() {
      std::mt19937_64 rng(base_seed + tid); // distinct seed per thread.
      std::normal_distribution<double> norm(0.0, 1.0);
      double sum = 0.0;
      const double drift = (r - 0.5 * sigma * sigma) * T;
      const double vol = sigma * std::sqrt(T);
      for (int i = 0; i < paths_per_thread; ++i) {
        double z = norm(rng);
        double ST = S0 * std::exp(drift + vol * z);
        sum += std::max(ST - K, 0.0); // European call payoff
      }
      partial_sums[tid].value = sum;
    });
  } // std::jthread joins automatically
  double total =
      std::accumulate(partial_sums.begin(), partial_sums.end(), 0.0,
                      [](double s, const Slot &x) { return s + x.value; });
  return std::exp(-r * T) * total / n_paths;
}
