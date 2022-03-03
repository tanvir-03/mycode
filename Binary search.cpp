#include<bits/stdc++.h>
using namespace std;

int n = 8; // array size
int a[] = { 2, 3, 3, 5, 5, 5, 6, 6 };

//int binarySearch1(int[] nums, int target) {
//        int n = nums.length;
//        int low = 0;
//        int high = n - 1;
//        while (low <= high) {
//            int mid = low + (high - low) / 2;; //round down
//			if (nums[mid] == target)
//				return mid;
//            else if (nums[mid] < target)
//                low = mid + 1;
//            else
//                high = mid - 1;
//        }
//        return -1;
//}

//int binarySearch2(int[] nums, int target) {
//        int n = nums.length;
//        int low = 0;
//        int high = n - 1;
//        while (low <= high) {
//            int mid = low + (high - low + 1) / 2; // round up
//			if (nums[mid] == target)
//				return mid;
//            else if (nums[mid] < target)
//                low = mid + 1;
//            else
//                high = mid - 1;
//        }
//        return -1;
//}

int lower_bnd(int a){
    int l=-1, r=n, pos;
    while(l+1<r){
        m = l+(r-l)/2;
        if(v[m]>=a){
            r = m;
        }
        else{
            l = m;
        }
    }
    pos = l; // return closest left or biggest smaller than a or (lower_bound(a)-1}
    pos = l+1; // return lower_bound of a
    return pos;
}

int upper_bnd(int a){
    l=-1, r=n, pos;
    while(l+1<r){
        m = l+(r-l)/2;
        if(v[m]<=b){
            l = m;
        }
        else{
            r = m;
        }
    }
    pos = r-1; // return last occurence of a or (upper_bound(a)-1)
    pos = r; // return upper_bound of a or smallest bigger of a
}

bool contains(int low, int high, int key)
{
	bool ans = false;
	while (low <= high) {
		int mid = low + (high - low) / 2;
		int midVal = a[mid];
		if (midVal < key) {
			low = mid + 1;
		}
		else if (midVal > key) {
			high = mid - 1;
		}
		else if (midVal == key) {
			ans = true;
			break;
		}
	}
	return ans;
}

int firstoccur(int low, int high, int key) // index: [lower_bound(n)]
{
	int ans = -1;
	while (low <= high) {
		int mid = low + (high - low + 1) / 2;
		int midVal = a[mid];
		if (midVal < key) {
			low = mid + 1;
		}
		else if (midVal > key) {
			high = mid - 1;
		}
		else if (midVal == key) {
			ans = mid;
			high = mid - 1;
		}
	}
	return ans;
}

int lastoccur(int low, int high, int key) //index: [upper_bound(n)-1]
{
	int ans = -1;
	while (low <= high) {
		int mid = low + (high - low + 1) / 2;
		int midVal = a[mid];
		if (midVal < key) {
			low = mid + 1;
		}
		else if (midVal > key) {
			high = mid - 1;
		}
		else if (midVal == key) {
			ans = mid;
			low = mid + 1;
		}
	}
	return ans;
}

int leastgreater(int low, int high, int key) //index: [upper_bound(n)]
{
	int ans = -1;
	while (low <= high) {
		int mid = low + (high - low + 1) / 2;
		int midVal = a[mid];
		if (midVal < key) {
			low = mid + 1;
		}
		else if (midVal > key) {
			ans = mid;
			high = mid - 1;
		}
		else if (midVal == key) {
			low = mid + 1;
		}
	}
	return ans;
}

int greatestlesser(int low, int high, int key) //index: [lower_bound(n)-1]
{
	int ans = -1;
	while (low <= high) {
		int mid = low + (high - low + 1) / 2;
		int midVal = a[mid];
		if (midVal < key) {
			ans = mid;
			low = mid + 1;
		}
		else if (midVal > key) {
			high = mid - 1;
		}
		else if (midVal == key) {
			high = mid - 1;
		}
	}

	return ans;
}

int main()
{
	printf("Contains\n");
	for (int i = 0; i < 10; i++)
		printf("%d %d\n", i, contains(0, n - 1, i));

	printf("First occurrence of key\n");
	for (int i = 0; i < 10; i++)
		printf("%d %d\n", i, firstoccur(0, n - 1, i));

	printf("Last occurrence of key\n");
	for (int i = 0; i < 10; i++)
		printf("%d %d\n", i, lastoccur(0, n - 1, i));

	printf("Least integer greater than key\n");
	for (int i = 0; i < 10; i++)
		printf("%d %d\n", i, leastgreater(0, n - 1, i));

	printf("Greatest integer lesser than key\n");
	for (int i = 0; i < 10; i++)
		printf("%d %d\n", i, greatestlesser(0, n - 1, i));

	return 0;
}
