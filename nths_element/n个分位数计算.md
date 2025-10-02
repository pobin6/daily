# 分位数计算
## 问题描述
在一维数组中，给定n个分位，如：10%, 20%,50%, %80.....，期望计算数组中从小到大排序后，对应位置的值。

## 实现
1. 利用`std::sort`方法对数组进行排序。
2. 高一级的方法利用`std::nth_element`方法，每次计算一组分位数，总共进行n次计算。
3. 更高级的实现，修改`std::nth_element`方法一次性完成n个分位数的计算。

方法1与2只是简单的接口调用，这里对方法3的实现进行说明。
```c++
template <typename RandomAccessIterator, typename Size, typename Compare>
void introselect(RandomAccessIterator orig_first, RandomAccessIterator *nths,
                 size_t num, RandomAccessIterator orig_last,
                 Size orig_depth_limit, Compare comp) {
  std::vector<RandomAccessIterator> max_it(num, orig_last);
  std::vector<RandomAccessIterator> min_it(num, orig_first);
  for (size_t i = 0; i < num; i++) {
    RandomAccessIterator nth = nths[i];
    RandomAccessIterator first = min_it[i];
    RandomAccessIterator last = max_it[i];
    Size depth_limit = orig_depth_limit;
    // printf("first: %d, nth: %d, last: %d\n", first - orig_first,
    //  nth - orig_first, last - orig_first);
    while (last - first > 3) {
      if (depth_limit == 0) {
        std::__heap_select(first, nth + 1, last, comp);
        // Place the nth largest element in its final position.
        std::iter_swap(first, nth);
        break;
      }
      --depth_limit;
      RandomAccessIterator cut =
          std::__unguarded_partition_pivot(first, last, comp);
      for (size_t j = i + 1; j < num; j++) {
        max_it[j] = max_it[j] > cut && nths[j] < cut ? cut : max_it[j];
        min_it[j] = min_it[j] < cut && nths[j] > cut ? cut : min_it[j];
      }
      if (cut <= nth)
        first = cut;
      else
        last = cut;
    }
    if (depth_limit == 0)
      continue;
    std::__insertion_sort(first, last, comp);
  }
}
```
标准接口`std::nth_element`的实现在头文件stl_algo.h中，本机路径`/usr/include/c++/9/bits`，将其核心代码提取后，增加了num参数用于同时计算n组数据。原理是每次`partition`操作后得到的cut位置，与其他待计算nth的计算范围比较，则缩小计算范围。

数组长度为100万时，三种方法性能测试结果：
方法|n=10| n=50| n=250| n=1000
-- | -- | -- | -- | --
std::sort | 283ms | 283ms | 283ms | 283ms
std::nth_element|123ms|427ms|1782ms|7100ms
nths_element|69ms|100ms|141ms|273ms
