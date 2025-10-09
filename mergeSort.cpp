#include <iostream>
#include <vector>
#include <ctime>
using namespace std;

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

void mergeSort(vector<int>& vec, int left, int right) {
  if (left < right) {
    // Calculate the midpoint
    int mid = left + (right - left) / 2;

    // Sort first and second halves
    mergeSort(vec, left, mid);
    mergeSort(vec, mid + 1, right);

    // Merge the sorted halves
    merge(vec, left, mid, right);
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
    mergeSort(allArrays[t], 0, size - 1);
  clock_t tot_time = clock() - start_time;
  cout << "Time: " << ((double) tot_time) / (double) CLOCKS_PER_SEC << " seconds" << endl;        

  return 0;
}