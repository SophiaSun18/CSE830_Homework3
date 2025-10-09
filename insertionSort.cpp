#include <iostream>
#include <vector>
#include <ctime>
using namespace std;

// ref: https://www.geeksforgeeks.org/dsa/insertion-sort-algorithm/
void insertionSort(vector<int>& vec, int n) {
  for (int i = 1; i < n; ++i) {
    int key = vec[i];
    int j = i - 1;

    /* Move elements of arr[0..i-1], that are
        greater than key, to one position ahead
        of their current position */
    while (j >= 0 && vec[j] > key) {
        vec[j + 1] = vec[j];
        j = j - 1;
    }
    vec[j + 1] = key;
  }
}

int main()
{
  int size = 400;
  int trials = 1000;

  vector<vector<int>> allArrays(trials, vector<int>(size));
  for (int t = 0; t < trials; t++) {
      for (int i = 0; i < size; i++) {
          allArrays[t][i] = rand() % size;
      }
  }

  clock_t start_time = clock();
  for (int t = 0; t < trials; t++) 
    insertionSort(allArrays[t], size);
  clock_t tot_time = clock() - start_time;
  cout << "Time: " << ((double) tot_time) / (double) CLOCKS_PER_SEC << " seconds" << endl;        

  return 0;
}