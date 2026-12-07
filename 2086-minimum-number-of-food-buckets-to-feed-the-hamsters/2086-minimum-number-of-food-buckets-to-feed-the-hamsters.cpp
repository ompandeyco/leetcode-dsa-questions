class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int count = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] == 'H') {

                // Already fed by left bucket
                if (i > 0 && hamsters[i - 1] == 'B') {
                    continue;
                }

                // Place bucket on right if possible
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    hamsters[i + 1] = 'B';
                    count++;
                }

                // Otherwise, place bucket on left
                else if (i > 0 && hamsters[i - 1] == '.') {
                    hamsters[i - 1] = 'B';
                    count++;
                }

                // No possible position
                else {
                    return -1;
                }
            }
        }

        return count;
    }
};