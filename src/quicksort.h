#ifndef QUICKSORT_H
#define QUICKSORT_H

#include <algorithm>

using std::swap;

//note returns INDEX of median
//does NOT move the median into the pivot position
template<typename T> inline
int medianOf3(T A[], int l, int r){
	T* a = A + l;
	T* b = A + l + (r-l)/2;
	T* c = A + r;

	T* m;
	if(*a < *b){
		if(*b < *c) m = b;
		else if(*c < *a) m = a;
		else m = c;
	} else{
		if(*a < *c) m = a;
		else if(*c < *b) m = b;
		else m = c;
	}
	return m - A;
}

//remember: l and r are INLCUSIVE (just like Lomuto)
//make sure to call medianOf3 on the subarray before partitioning
template<typename T>
int hoarePartition(T A[], int l, int r){
	int pivotIndex = medianOf3(A, l, r);
	swap(A[l], A[pivotIndex]);

	T p = A[l];
	int i = l;
	int j = r + 1;

	while(true){
		do{
			i++;
		} while(i <= r && A[i] < p);

		do{
			j--;
		} while(j >= l && A[j] > p);

		if(i < j){
			swap(A[i], A[j]);
		}else{
			break;
		}
	}

	swap(A[l], A[j]);
	return j;
}

template<typename T>
void quicksort(T A[], int l, int r){
	if(l >= r){
		return;
	}

	int s = hoarePartition(A, l, r);
	quicksort(A, l, s - 1);
	quicksort(A, s + 1, r);
}

#endif
