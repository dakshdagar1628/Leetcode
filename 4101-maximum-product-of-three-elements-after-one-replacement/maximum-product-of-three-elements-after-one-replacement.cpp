class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long largest = 0;
        long long secondLargest = 0;

        for (long long value : nums) {
            long long magnitude = std::abs(value);

            if (magnitude >= largest) {
                secondLargest = largest;
                largest = magnitude;
            } else if (magnitude > secondLargest) {
                secondLargest = magnitude;
            }
        }

        return 100000LL * largest * secondLargest;
    }
};