#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void getUnionAndIntersectionTraverse(vector<int>& s1, vector<int>& s2) {
    sort(s1.begin(), s1.end());
    sort(s2.begin(), s2.end());

    vector<int> unionRes;
    vector<int> intersectionRes;

    int i = 0, j = 0;
    int n = s1.size();
    int m = s2.size();

    while(i<n && j<m){
        if (s1[i] < s2[j]) {
            unionRes.push_back(s1[i]);
            i++;
        } else if(s1[i]>s2[j]){
            unionRes.push_back(s2[j]);
            j++;
        }
        else{
            unionRes.push_back(s1[i]);
            intersectionRes.push_back(s1[i]);
            i++;
            j++;
        }
    }
    while(i<n){
        unionRes.push_back(s1[i]);
        i++;
    }
    while(j<m){
        unionRes.push_back(s2[j]);
        j++;
    }
    cout << "Union:";
    for (int num : unionRes) {
        cout << " " << num;
    }
    cout << endl;
    cout << "Intersection:";
    for (int num : intersectionRes) {
        cout << " " << num;
    }
    cout << endl;
}
int main() {
    vector<int> set1 = {1, 2, 4, 5, 6};
    vector<int> set2 = {2, 3, 5, 7};
    getUnionAndIntersectionTraverse(set1, set2);
    return 0;
}