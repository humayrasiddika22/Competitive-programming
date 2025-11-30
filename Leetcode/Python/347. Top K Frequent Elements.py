# 347. Top K Frequent Elements

from collections import Counter
from typing import List
class Solution:
    def topKFrequent(self, nums: List[int], k: int) -> List[int]:
        result = []
        counts = Counter(nums)
        print(counts)
        most_common_elements = counts.most_common(k)
        for num, freq in most_common_elements:
            result.append(num)
        return result

nums=input().split()
k=int(input())
obj=Solution()
print(obj.topKFrequent(nums,k))


"""

nums=input().split()
k=int(input())

result = []
counts = Counter(nums)
print(counts)
most_common_elements = counts.most_common(k)
for num, freq in most_common_elements:
    result.append(num)
print(result)
"""