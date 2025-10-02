#include "nths_element.h"
#include <algorithm>
#include <bits/types/struct_timeval.h>
#include <cstdlib>
#include <stdio.h>
#include <sys/time.h>
#include <vector>

int main() {
  size_t n = 1000000; // 1百万
  float *data_0 = (float *)malloc(n * sizeof(float));
  float *data_1 = (float *)malloc(n * sizeof(float));
  float *data_2 = (float *)malloc(n * sizeof(float));
  int num = rand() % 10;
  for (int num = 1000; num <= 1000; num *= 5) {
    printf("num: %d\n", num);
    for (size_t i = 0; i < n; i++) {
      data_1[i] = rand() * 1.0f / 1000;
      data_2[i] = data_1[i];
      data_0[i] = data_1[i];
    }
    // 随机生成n个分为数
    std::vector<float *> nths_0(num);
    std::vector<float *> nths_1(num);
    std::vector<float *> nths_2(num);
    for (size_t i = 0; i < num; i++) {
      int step = rand() % n;
      nths_0[i] = data_0 + step;
      nths_1[i] = data_1 + step;
      nths_2[i] = data_2 + step;
    }
    std::vector<float> res_0(num);
    std::vector<float> res_1(num);
    std::vector<float> res_2(num);
    // 统计时间
    timeval t_s, t_e;
    long timeuse;
    gettimeofday(&t_s, NULL);
    std::sort(data_0, data_0 + n);
    for (size_t i = 0; i < num; i++) {
      res_0[i] = *nths_0[i];
    }
    gettimeofday(&t_e, NULL);
    timeuse = 1000000 * (t_e.tv_sec - t_s.tv_sec) + t_e.tv_usec - t_s.tv_usec;
    printf("std::sort time: %ld us\n", timeuse);
    gettimeofday(&t_s, NULL);
    for (size_t i = 0; i < num; i++) {
      std::nth_element(data_1, nths_1[i], data_1 + n);
      res_1[i] = *nths_1[i];
    }
    gettimeofday(&t_e, NULL);
    timeuse = 1000000 * (t_e.tv_sec - t_s.tv_sec) + t_e.tv_usec - t_s.tv_usec;
    printf("std::nth_element time: %ld us\n", timeuse);
    gettimeofday(&t_s, NULL);
    nths_element(data_2, &nths_2[0], num, data_2 + n);
    for (size_t i = 0; i < num; i++) {
      res_2[i] = *nths_2[i];
    }
    gettimeofday(&t_e, NULL);
    timeuse = 1000000 * (t_e.tv_sec - t_s.tv_sec) + t_e.tv_usec - t_s.tv_usec;
    printf("nths_element time: %ld us\n", timeuse);
    for (size_t i = 0; i < num; i++) {
      if (res_1[i] != res_2[i]) {
        printf("Error at index %zu, step: %zu: std::nth_element = %f, "
               "nths_element = %f\n",
               i, nths_1[i] - data_1, res_1[i], res_2[i]);
        return -1;
      }
      if (res_1[i] != res_0[i]) {
        printf("Error at index %zu, step: %zu: std::nth_element = %f, "
               "nths_element = %f\n",
               i, nths_1[i] - data_1, res_1[i], res_0[i]);
        return -1;
      }
    }
  }
  free(data_1);
  free(data_2);
  free(data_0);
  return 0;
}