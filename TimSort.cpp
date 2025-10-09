#include <iostream>
#include <vector>
#include <ctime>
using namespace std;

// ref: https://www.geeksforgeeks.org/dsa/insertion-sort-algorithm/
void insertionSort(vector<int>& vec, int left, int right) {
  for (int i = left + 1; i <= right; ++i) {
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

// ref: https://www.geeksforgeeks.org/cpp/cpp-program-for-merge-sort/
void merge(vector<int>& vec, int left, int mid, int right) {
  int i, j, k;
  int n1 = mid - left + 1;
  int n2 = right - mid;

  // Create temporary vectors
  vector<int> leftVec(n1), rightVec(n2);

  // Copy data to temporary vectors
  for (i = 0; i < n1; i++)
      leftVec[i] = vec[left + i];
  for (j = 0; j < n2; j++)
      rightVec[j] = vec[mid + 1 + j];

  // Merge the temporary vectors back into vec[left..right]
  i = 0;
  j = 0;
  k = left;
  while (i < n1 && j < n2) {
      if (leftVec[i] <= rightVec[j]) {
          vec[k] = leftVec[i];
          i++;
      } else {
          vec[k] = rightVec[j];
          j++;
      }
      k++;
  }

  // Copy the remaining elements of leftVec[], if any
  while (i < n1) {
      vec[k] = leftVec[i];
      i++;
      k++;
  }

  // Copy the remaining elements of rightVec[], if any
  while (j < n2) {
      vec[k] = rightVec[j];
      j++;
      k++;
  }
}

void timSort(vector<int>& vec, int left, int right, int k) {
  if (left < right) {
    if (right - left + 1 <= k) {
        insertionSort(vec, left, right);
    } else {
        // Calculate the midpoint
        int mid = left + (right - left) / 2;

        // Sort first and second halves
        timSort(vec, left, mid, k);
        timSort(vec, mid + 1, right, k);

        // Merge the sorted halves
        merge(vec, left, mid, right);
    }
  }
}

int main()
{
  int size = 2000;
  int trials = 100;
  int k = 64;

  vector<vector<int>> allArrays(trials, vector<int>(size));
  for (int t = 0; t < trials; t++) {
      for (int i = 0; i < size; i++) {
          allArrays[t][i] = rand() % size;
      }
  }

  clock_t start_time = clock();
  for (int t = 0; t < trials; t++) 
    timSort(allArrays[t], 0, size - 1, k);
  clock_t tot_time = clock() - start_time;
  cout << "Time: " << ((double) tot_time) / (double) CLOCKS_PER_SEC << " seconds" << endl;        

  return 0;
}