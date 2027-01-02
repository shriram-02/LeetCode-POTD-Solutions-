class Solution {
  public:
    int countSubarrays(vector<int>& arr, int l, int r) {
        long long count = 0, valid = 0, greater = 0;

        for (int x : arr) {
            valid = (x <= r) ? valid + 1 : 0;
            greater = (x < l) ? greater + 1 : 0;

            count += valid - greater;
        }

        return count;
    }
};