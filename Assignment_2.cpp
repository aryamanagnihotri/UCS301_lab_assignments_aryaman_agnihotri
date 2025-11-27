#include <iostream>
using namespace std;
//Q1
int binarySearch(int arr[], int n, int key){
    int low = 0, high = n-1;
    while(low <= high){
        int mid = (low + high) / 2;
        if(arr[mid] == key) return mid;
        else if(arr[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}
//Q2
void bubblesort(int arr[],int n){
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            if(arr[j] > arr[j+1]){
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}
//Q3
int findMissingLinear(int arr[], int n){
    for(int i=0;i<n-1;i++){
        if(arr[i+1] != arr[i] + 1)
            return arr[i] + 1;
    }
    return -1;
}
int findMissingBinary(int arr[], int n){
    int low = 0, high = n-1;
    while(low <= high){
        int mid = (low + high) / 2;
        if(arr[mid] == mid + 1) low = mid + 1;
        else high = mid - 1;
    }
    return low + 1;
}
///Q4
//a
int main(){
    char s1[50] = "Hello ";
    char s2[20] = "World";
    strcat(s1, s2);
    cout<<"Concatenated: "<<s1;
}
//b
char str[] = "program";
int n = strlen(str);
for(int i=0;i<n/2;i++){
    char t = str[i];
    str[i] = str[n-1-i];
    str[n-1-i] = t;
}
//c
string s="beautiful day", res="";
for(char c:s){
    if(!(c=='a'||c=='e'||c=='i'||c=='o'||c=='u'||c=='A'||c=='E'||c=='I'||c=='O'||c=='U'))
        res+=c;
}
cout<<res;
//d
string arr[]={"delta","alpha","charlie","bravo"};
int n=4;
for(int i=0;i<n-1;i++)
    for(int j=0;j<n-i-1;j++)
        if(arr[j] > arr[j+1]) swap(arr[j],arr[j+1]);
//e
char c='A';
c = c + 32;
cout<<c;

//Q5
//a
int getDiagonal(int D[], int n, int i, int j) {
    if (i == j)
        return D[i];
    return 0;
}
//b
int getTriDiagonal(int T[], int n, int i, int j) {
    if (i == j)
        return T[n - 1 + i];
    else if (i == j + 1)
        return T[j];
    else if (i + 1 == j)
        return T[2*n - 1 + i];
    return 0;
}
//c
int getLower(int L[], int n, int i, int j) {
    if (i >= j) {
        int k = i*(i+1)/2 + j;
        return L[k];
    }
    return 0;
}
//d
int getUpper(int U[], int n, int i, int j) {
    if (i <= j) {
        int k = i*n - (i*(i-1))/2 + (j - i);
        return U[k];
    }
    return 0;
}
//e
int getSymmetric(int S[], int n, int i, int j) {
    int k;
    if (i >= j) {
        k = i*(i+1)/2 + j;
    } else {
        k = j*(j+1)/2 + i;
    }
    return S[k];
}
///Q6
//transpose
void transpose(int A[][3], int tA[][3])
{
    int rows = A[0][0];
    int cols = A[0][1];
    int n = A[0][2];

    tA[0][0] = cols;
    tA[0][1] = rows;
    tA[0][2] = n;

    int k = 1;
    for(int c = 0; c < cols; c++) {
        for(int i = 1; i <= n; i++) {
            if(A[i][1] == c) {
                tA[k][0] = A[i][1];
                tA[k][1] = A[i][0];
                tA[k][2] = A[i][2];
                k++;
            }
        }
    }
}
//Addition
void add(int A[][3], int B[][3], int C[][3])
{
    int n1 = A[0][2], n2 = B[0][2];
    int i = 1, j = 1, k = 1;

    C[0][0] = A[0][0];
    C[0][1] = A[0][1];

    while(i <= n1 && j <= n2) {
        if(A[i][0] < B[j][0] ||
          (A[i][0] == B[j][0] && A[i][1] < B[j][1]))
            C[k++] = {A[i][0], A[i][1], A[i++][2]};
        else if(B[j][0] < A[i][0] ||
               (B[j][0] == A[i][0] && B[j][1] < A[i][1]))
            C[k++] = {B[j][0], B[j][1], B[j++][2]};
        else {
            int sum = A[i][2] + B[j][2];
            if(sum != 0)
                C[k++] = {A[i][0], A[i][1], sum};
            i++; j++;
        }
    }

    while(i <= n1) C[k++] = {A[i][0], A[i][1], A[i++][2]};
    while(j <= n2) C[k++] = {B[j][0], B[j][1], B[j++][2]};

    C[0][2] = k - 1;
}
//Multiplication
void multiply(int A[][3], int B[][3], int C[][3])
{
    int r1 = A[0][0], c1 = A[0][1];
    int r2 = B[0][0], c2 = B[0][1];
    if(c1 != r2) return;

    int Bt[100][3];
    transpose(B, Bt);

    int k = 1;
    C[0][0] = r1;
    C[0][1] = c2;

    for(int i = 1; i <= A[0][2]; i++) {
        int row = A[i][0];
        for(int j = 1; j <= Bt[0][2]; j++) {
            if(A[i][1] == Bt[j][0]) { 
                int col = Bt[j][1];
                int value = A[i][2] * Bt[j][2];

               
                bool found = false;
                for(int x = 1; x < k; x++) {
                    if(C[x][0] == row && C[x][1] == col) {
                        C[x][2] += value;
                        found = true;
                        break;
                    }
                }
                if(!found) {
                    C[k][0] = row;
                    C[k][1] = col;
                    C[k][2] = value;
                    k++;
                }
            }
        }
    }

    C[0][2] = k - 1;
}

//Q7
int main(){
    int arr[]={2,4,1,3,5}, n=5, inv=0;
    for(int i=0;i<n;i++)
        for(int j=i+1;j<n;j++)
            if(arr[i] > arr[j]) inv++;

    cout<<"Total inversions: "<<inv;
}
//Q8
int main(){
    int arr[]={1,2,2,1,3,4,3};
    int n=7, count=0;

    for(int i=0;i<n;i++){
        bool flag=false;
        for(int j=0;j<i;j++){
            if(arr[i]==arr[j]){ flag=true; break; }
        }
        if(!flag) count++;
    }

    cout<<"Distinct elements: "<<count;
}