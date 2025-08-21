#include <iostream>
#include <vector>
using namespace std;

void bubbleSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) 
    {
        for (int j = 0; j < n - i - 1; j++) 
        {
            if (a[j] > a[j + 1]) 
            {
                int Temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = Temp;
            }
        }
    }
}


struct output 
{
    vector <pair<int, int>> gaps;   
    pair <int, int> longest_gap; 
    int missing_count; 
};

output find_missing_ranges(vector<int> frames) 
{
    output res;
    res.longest_gap = { 0, 0 };
    res.missing_count = 0;

    if (frames.empty()) 
    {
        return res;
    }

    bubbleSort(frames);

    int best_len = 0;                          
    int first = frames.front();
    if (first > 1) 
    {
        int start = 1;
        int end = first - 1;
        res.gaps.push_back({ start, end });
        int len = end - start + 1;
        res.missing_count += len;
        if (len > best_len) 
        { 
            best_len = len;
             res.longest_gap = { start, end }; 
        }
    }

    for (int i = 0; i < frames.size() - 1; i++) 
    {
        int cur = frames[i];
        int nxt = frames[i + 1];
        if (nxt - cur > 1) 
        {
            int start = cur + 1;
            int end = nxt - 1;
            res.gaps.push_back({ start, end });
            int len = end - start + 1;
            res.missing_count += len;
            if (len > best_len) 
            { 
                best_len = len; 
                res.longest_gap = { start, end }; 
            }
        }
    }

    return res;
}

int main() 
{
    vector<int> frames = { 1, 2, 3, 5, 6, 10, 11, 16 };

    output out = find_missing_ranges(frames);

    cout << "Gaps: ";
    for (auto p : out.gaps) 
    {
        cout << "[" << p.first << "," << p.second << "] ";
    }
    cout << "\nLongest Gap: [" << out.longest_gap.first << "," << out.longest_gap.second << "]";
    cout << "\nMissing Count: " << out.missing_count << "\n";
    return 0;
}
