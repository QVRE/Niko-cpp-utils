#pragma once
#include <cstdint>


int unseeded_random_int(int a, int b);
float unseeded_random_float(float a = 0, float b = 1);

uint32_t hash(uint64_t x);
int hash_to_int(int a, int b, uint32_t h);
float hash_to_float(float a, float b, uint32_t h);
int random_int(int a, int b, uint64_t state);
float random_float(float a, float b, uint64_t state);
