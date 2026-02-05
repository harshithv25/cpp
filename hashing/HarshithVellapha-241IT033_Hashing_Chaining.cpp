#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    const int M = 37;
    vector<int> table[M];
    srand(time(0));
    for (int i = 0; i < 100; i++)
    {
        int key = rand() % 1001;
        int h = (13 * key) % M;
        cout << "Pushing key " << key << " at " << h << endl;
        table[h].push_back(key);
    }
    int totalLength = 0;
    for (int i = 0; i < M; i++)
    {
        totalLength += table[i].size();
    }
    double avg = (double)totalLength / M;
    cout << "Average chain length: " << avg << endl;
    return 0;
}
