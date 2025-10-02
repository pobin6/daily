#ifndef __NTHS_ELEMENT__
#define __NTHS_ELEMENT__
#include <algorithm>
#include <stdio.h>
#include <vector>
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

template <typename RandomAccessIterator>
inline void nths_element(RandomAccessIterator first, RandomAccessIterator *nths,
                         size_t num, RandomAccessIterator last) {
  if (first == last)
    return;
  for (size_t i = 0; i < num; i++) {
    if (nths[i] == last)
      return;
  }
  introselect(first, nths, num, last, std::__lg(last - first) * 2,
              __gnu_cxx::__ops::__iter_less_iter());
}

#endif
