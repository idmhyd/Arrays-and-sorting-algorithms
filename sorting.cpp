#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <chrono> 
#include <algorithm> 
#include <string>
#include <iomanip>
using namespace std;


vector<int> generateArray(int size)
{
	vector<int> arr(size);
	for (int i = 0; i < size; ++i) {
		arr[i] = rand() % 1000;
	}
	return arr;
}

void printAndWriteArray(const vector<int>& arr, const string& context)
{

	int size = arr.size();
	cout << "\n---" << context << " (size: " << size << ") ---" << endl;
	if (size > 1000) {
		cout << "Array is large (>1000). First and last 200 elements:" << endl;
		for (int i = 0; i < 200; ++i) {
			cout << arr[i] << " ";
		}
		cout << "..." << size - 400 << " elements omitted...";

		for (int i = size - 200; i < size; ++i) {
			cout << arr[i] << " ";
		}

		cout << endl;

		ofstream outFile(context + "_array.txt");
		for (int val : arr) {
			outFile << val << " ";
		}
		outFile.close();
		cout << "Array was written into a file " << context << "_array.txt" << endl;

	}
	else {
		cout << "All elements in array:" << endl;
		for (int val : arr) {
			cout << val << " ";
		}
		cout << endl;
	}
}
//BRICK SORT
void brickSort(vector<int>& arr) {
	int n = arr.size();
	bool isSorted = false;
	while (!isSorted) {
		isSorted = true;
		for (int i = 1; i < n - 1; i += 2) {
			if (arr[i] > arr[i + 1]) {
				swap(arr[i], arr[i + 1]);
				isSorted = false;
			}
		}

		for (int i = 0; i < n - 1; i += 2) {
			if (arr[i] > arr[i + 1]) {
				swap(arr[i], arr[i + 1]);
				isSorted = false;
			}

		}

	}

	ofstream outFile("Brick_Sort.txt");
	for (int val : arr) {
		outFile << val << " ";
	}
	outFile.close();
}


//COUNTING SORT

void countingSort(vector<int>& arr) {
	if (arr.empty()) return;

	int maxVal = *max_element(arr.begin(), arr.end());
	vector<int> count(maxVal + 1, 0);
	for (int num : arr) {
		count[num]++;
	}

	int currentIndex = 0;
	for (int val = 0; val <= maxVal; ++val) {
		while (count[val] > 0) {
			arr[currentIndex++] = val;
			count[val]--;
		}
	}
	ofstream outFile("Counting_Sort.txt");
	for (int val : arr) {
		outFile << val << " ";
	}
	outFile.close();

}


//INSERTION SORT

void insertionSort(vector<int>& arr) {
	int n = arr.size();
	for (int i = 1; i < n; ++i) {
		int key = arr[i];
		int j = i - 1;
		while (j >= 0 && arr[j] > key) {
			arr[j + 1] = arr[j];
			j = j - 1;
		}
		arr[j + 1] = key;

	}
	ofstream outFile("Insertion_Sort.txt");
	for (int val : arr) {
		outFile << val << " ";
	}
	outFile.close();
}




int main()
{
	int n = 88063;
	cout << n % 4;


	//Brick Sort, Counting Sort, any other algorithm

	srand(time(0));
	vector<int> sizes = { 100, 500, 1000, 5000, 10000, 50000 };

	//table for results
	vector<string> algorithmNames = { "BrickSort", "CountingSort", "InsertionSort" };
	vector<long long> resultsBrickSort;
	vector<long long> resultsCountingSort;
	vector<long long> resultsInsertionSort;

	//speed


	for (int size : sizes) {
		cout << "\nPerformance Evaluation\n" << endl;
		cout << setw(15) << "Size" << setw(15) << "BrickSort (ms)" << setw(20) << "CountingSort (ms)"
			<< setw(20) << "InsertionSort (ms)" << endl;

		vector<int> originalArray = generateArray(size);

		vector<int> arrayBrickSort = originalArray;
		auto startBrick = chrono::high_resolution_clock::now();
		brickSort(arrayBrickSort);
		auto endBrick = chrono::high_resolution_clock::now();
		long long timeBrickSort = chrono::duration_cast<chrono::milliseconds>(endBrick - startBrick).count();
		resultsBrickSort.push_back(timeBrickSort);


		vector<int> arrayCountingSort = originalArray;
		auto startCounting = chrono::high_resolution_clock::now();
		countingSort(arrayCountingSort);
		auto endCounting = chrono::high_resolution_clock::now();
		long long timeCountingSort = chrono::duration_cast<chrono::milliseconds>(endCounting - startCounting).count();
		resultsCountingSort.push_back(timeCountingSort);


		vector<int> arrayInsertionSort = originalArray;
		auto startInsertion = chrono::high_resolution_clock::now();
		insertionSort(arrayInsertionSort);
		auto endInsertion = chrono::high_resolution_clock::now();
		long long timeInsertionSort = chrono::duration_cast<chrono::milliseconds>(endInsertion - startInsertion).count();
		resultsInsertionSort.push_back(timeInsertionSort);


		cout << setw(15) << size << setw(15) << timeBrickSort << setw(20) << timeCountingSort
			<< setw(20) << timeInsertionSort << endl;

		printAndWriteArray(originalArray, "Original_Array_" + to_string(size));
		printAndWriteArray(arrayBrickSort, "Brick_Sort_Array_" + to_string(size));
		printAndWriteArray(arrayCountingSort, "Counting_Sort_Array_" + to_string(size));
		printAndWriteArray(arrayInsertionSort, "Insertion_Sort_Array_" + to_string(size));



	}


	return 0;
}