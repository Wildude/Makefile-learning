#pragma once
#include <iostream>
#include <vector>
#include <cmath>
#define BASIC_PI 3.14157
float to_rad(float degrees);
template <typename T>
T clamp(T value, T min, T max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}
std::string read_file(const std::string& filename);
template <typename T>
std::vector<T> flatten (const std::vector<std::vector<T>>& vec) {
	std::vector<T> result;
	for (const auto& subvec : vec) {
		result.insert(result.end(), subvec.begin(), subvec.end());
	}
	return result;
}
template <typename T>
std::vector<std::vector<T>> unflatten (const std::vector<T>& vec, int partition) {
	std::vector<std::vector<T>> result;
	int size = vec.size();
	if(!size || partition <= 0)return result;
	for(int i = 0; i < size; i++){
		if(i % partition == 0)result.push_back(std::vector<T>());
		result.back().push_back(vec[i]);
	}
	return result;
}