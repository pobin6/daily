#include "nths_element.h"
#include <algorithm>
#include <cstdlib>
#include <stdio.h>
#include <vector>

int main() {
  size_t n = 1000000; // 1百万
  float *data_1 = (float *)malloc(n * sizeof(float));
  float *data_2 = (float *)malloc(n * sizeof(float));
  for (size_t i = 0; i < n; i++) {
    data_1[i] = rand() * 1.0f / 1000;
    data_2[i] = data_1[i];
  }
  // 随机生成n个分为数
  int num = rand() % 1000;
  std::vector<float *> nths_1(num);
  std::vector<float *> nths_2(num);
  for (size_t i = 0; i < num; i++) {
    int step = rand() % n;
    nths_1[i] = data_1 + step;
    nths_2[i] = data_2 + step;
  }
  // num = 4;
  std::vector<float> res_1(num);
  std::vector<float> res_2(num);
  for (size_t i = 0; i < num; i++) {
    std::nth_element(data_1, nths_1[i], data_1 + n);
    res_1[i] = *nths_1[i];
  }
  nths_element(data_2, &nths_2[0], num, data_2 + n);
  for (size_t i = 0; i < num; i++) {
    res_2[i] = *nths_2[i];
  }
  for (size_t i = 0; i < num; i++) {
    if (res_1[i] != res_2[i]) {
      printf("Error at index %zu, step: %zu: std::nth_element = %f, "
             "nths_element = %f\n",
             i, nths_1[i] - data_1, res_1[i], res_2[i]);
      return -1;
    }
  }
  free(data_1);
  free(data_2);
  return 0;
}