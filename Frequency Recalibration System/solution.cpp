// Frequency Recalibration System
#include <algorithm>
#include <array>
#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int k;
    if (!(cin >> s >> k)) {
        return 0;
    }
    const int n = static_cast<int>(s.size());

    // The historical maximum frequency is sufficient to find the best length.
    array<int, 26> frequency{};
    int left = 0, maxFrequency = 0, maxLength = 0;
    for (int right = 0; right < n; ++right) {
        maxFrequency = max(maxFrequency, ++frequency[s[right] - 'A']);
        if (right - left + 1 - maxFrequency > k) {
            --frequency[s[left++] - 'A'];
        }
        maxLength = max(maxLength, right - left + 1);
    }

    cout << maxLength << '\n';
    if (k == 0) {
        // Several optimal windows can represent the same unchanged string.
        cout << s << '\n';
        return 0;
    }

    array<int, 26> windowFrequency{};
    for (int i = 0; i < maxLength; ++i) {
        ++windowFrequency[s[i] - 'A'];
    }

    for (int start = 0; start + maxLength <= n; ++start) {
        for (int letter = 0; letter < 26; ++letter) {
            // Every affordable target is valid, including less frequent letters
            // when the optimal window already covers the entire string.
            if (maxLength - windowFrequency[letter] <= k) {
                string corrected = s;
                fill(corrected.begin() + start,
                     corrected.begin() + start + maxLength,
                     static_cast<char>('A' + letter));
                cout << corrected << '\n';
            }
        }

        // With k > 0, distinct optimal windows cannot produce duplicates:
        // overlapping equal results would contain a longer uniform substring.
        if (start + maxLength < n) {
            --windowFrequency[s[start] - 'A'];
            ++windowFrequency[s[start + maxLength] - 'A'];
        }
    }
    return 0;
}
