#include <stdio.h>
#include <stdlib.h>

int cmp(const void* a, const void* b) {
    int x = *(int*)a, y = *(int*)b;
    return (x > y) - (x < y);
}

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {

    qsort(nums, numsSize, sizeof(int), cmp);

    int cap = 16, count = 0;

    int** ans = malloc(cap * sizeof(int*));
    *returnColumnSizes = malloc(cap * sizeof(int));

    for (int i = 0; i < numsSize - 2; i++) {

        if (nums[i] > 0) break;

        if (i > 0 && nums[i] == nums[i - 1]) continue;

        int l = i + 1, r = numsSize - 1;

        while (l < r) {

            int sum = nums[i] + nums[l] + nums[r];

            if (sum < 0)
                l++;

            else if (sum > 0)
                r--;

            else {

                if (count == cap) {
                    cap *= 2;
                    ans = realloc(ans, cap * sizeof(int*));
                    *returnColumnSizes = realloc(
                        *returnColumnSizes, cap * sizeof(int)
                    );
                }

                ans[count] = malloc(3 * sizeof(int));

                ans[count][0] = nums[i];
                ans[count][1] = nums[l];
                ans[count][2] = nums[r];

                (*returnColumnSizes)[count] = 3;

                count++;

                l++;
                r--;

                while (l < r && nums[l] == nums[l - 1])
                    l++;

                while (l < r && nums[r] == nums[r + 1])
                    r--;
            }
        }
    }

    *returnSize = count;

    return ans;
}