#include <bits/stdc++.h>
using namespace std;

int Fifo(int pages[], int n, int frames)
{
    bool inFrames[frames] = {false};
    queue<int> indexes;
    int countPageFaults = 0;

    for (int i = 0; i < n; i++)
    {
        if (indexes.size() < frames)
        {
            if (!inFrames[pages[i]])
            {
                inFrames[pages[i]] = true;
                countPageFaults++;
                indexes.push(pages[i]);

                cout << "Page " << pages[i] << " is coming in." << endl;
            }
        }

        else
        {
            if (!inFrames[pages[i]])
            {
                int val = indexes.front();
                indexes.pop();
                inFrames[val] = false;
                inFrames[pages[i]] = true;
                indexes.push(pages[i]);
                countPageFaults++;

                cout << "Page " << pages[i] << " is coming in. Page " << val << " is going out." << endl;
            }
        }
    }

    cout << "Total Page Faults: " << countPageFaults << endl;

    return countPageFaults;
}

void lruPageReplacement(int pages[], int n, int capacity)
{
    int pageFaults = 0;
    int pageArray[capacity];
    int pageTimestamp[capacity];

    for (int i = 0; i < capacity; ++i)
    {
        pageArray[i] = -1;
        pageTimestamp[i] = INT_MAX;
    }

    int timestamp = 0;

    for (int i = 0; i < n; ++i)
    {
        int pageIndex = -1;
        for (int j = 0; j < capacity; ++j)
        {
            if (pageArray[j] == pages[i])
            {
                pageIndex = j;
                break;
            }
        }

        if (pageIndex == -1)
        {
            pageFaults++;

            if (pageFaults <= capacity)
            {
                pageIndex = pageFaults - 1;
            }
            else
            {
                int lruPageIndex = 0;
                for (int j = 1; j < capacity; ++j)
                {
                    if (pageTimestamp[j] < pageTimestamp[lruPageIndex])
                    {
                        lruPageIndex = j;
                    }
                }
                pageIndex = lruPageIndex;

                cout << "Page " << pageArray[pageIndex] << " removed from memory.\n";
            }
        }
        pageArray[pageIndex] = pages[i];
        pageTimestamp[pageIndex] = timestamp++;

        cout << "Page " << pages[i] << " added to memory.\n";
    }

    cout << "Total Page Faults: " << pageFaults << endl;
}

int main()
{
    int pages[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    int n = sizeof(pages) / sizeof(pages[0]);
    int capacity = 3;

    cout << "LRU Page Replacement Algorithm:\n";
    lruPageReplacement(pages, n, capacity);
    cout << "FIFO Page Replacement Algorithm:\n";
    Fifo(pages, n, capacity);
    return 0;
}