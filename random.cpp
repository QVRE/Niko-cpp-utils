#include "random.hpp"
#include <random>


std::random_device rdev;
std::mt19937 rgen(rdev());

//extended name to make it easier to find calls of this
int unseeded_random_int(int a, int b) {
	std::uniform_int_distribution<> distrib(a, b);
	return distrib(rgen);
}

float unseeded_random_float(float a, float b) {
	std::uniform_real_distribution<> distrib(a, b);
	return distrib(rgen);
}

//basically splitmix with little to no modification
uint32_t hash(uint64_t x) {
	x += uint64_t(0x9E3779B97F4A7C15);
	x = (x ^ (x >> 30)) * uint64_t(0xBF58476D1CE4E5B9);
	x = (x ^ (x >> 27)) * uint64_t(0x94D049BB133111EB);
	return x ^ (x >> 32);
}

int hash_to_int(int a, int b, uint32_t h) {
	b = std::max(a, b);
	const uint64_t r = b - a + 1;
	return a + ((r * uint64_t(h)) >> 32);
}

float hash_to_float(float a, float b, uint32_t h) {
	const int acc = 1 << 26;
	const float x = float(hash_to_int(0, acc, h)) / acc;
	return a + x * (b - a);
}

int random_int(int a, int b, uint64_t state) {
	return hash_to_int(a, b, hash(state));
}

float random_float(float a, float b, uint64_t state) {
	return hash_to_float(a, b, hash(state));
}
