#include <stdio.h>
//Q1
int main() {
    int arr[100], n=0, choice, i, pos, item;

    while(1) {
        printf("\n--- MENU ---\n");
        printf("1. CREATE\n2. DISPLAY\n3. INSERT\n4. DELETE\n5. LINEAR SEARCH\n6. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                printf("Enter number of elements: ");
                scanf("%d", &n);
                printf("Enter elements: ");
                for(i=0; i<n; i++) scanf("%d",&arr[i]);
                break;

            case 2:
                printf("Array elements: ");
                for(i=0; i<n; i++) printf("%d ", arr[i]);
                break;

            case 3:
                printf("Enter position and value to insert: ");
                scanf("%d %d", &pos, &item);
                for(i=n-1; i>=pos; i--) arr[i+1]=arr[i];
                arr[pos]=item;
                n++;
                break;

            case 4:
                printf("Enter position to delete: ");
                scanf("%d",&pos);
                for(i=pos;i<n;i++) arr[i]=arr[i+1];
                n--;
                break;

            case 5:
                printf("Enter element to search: ");
                scanf("%d",&item);
                for(i=0;i<n;i++){
                    if(arr[i]==item){
                        printf("Element found at position %d\n",i);
                        break;
                    }
                }
                if(i==n) printf("Element not found\n");
                break;

            case 6:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
//Q2
for(i=0;i<n;i++){
    for(j=i+1;j<n;j++){
        if(arr[i]==arr[j]){
            for(k=j;k<n;k++){
                arr[k]=arr[k+1];
            }
            n--;
            j--;
        }
    }
}
//Q3
int main()
{
 int i;
 int arr[5] = {1};
 for (i = 0; i < 5; i++)
   printf("%d",arr[i]);
 return 0;
}
//Answer : 10000

///Q4
//a Reverse elemets of an array
for(i=0;i<n/2;i++){
    temp = arr[i];
    arr[i] = arr[n-i-1];
    arr[n-i-1] = temp;
}
//bmatrix mul
for(i=0;i<r1;i++){
    for(j=0;j<c2;j++){
        sum=0;
        for(k=0;k<c1;k++){
            sum += a[i][k]*b[k][j];
        }
        c[i][j] = sum;
    }
}
//c Transpose
for(i=0;i<r;i++)
    for(j=0;j<c;j++)
        t[j][i]=a[i][j];
//Q5 Sum of rowws and columns
#include<stdio.h>
int main(){
    int a[10][10], r, c, i, j, sum;

    printf("Enter rows and columns: ");
    scanf("%d %d",&r,&c);

    printf("Enter elements:\n");
    for(i=0;i<r;i++)
        for(j=0;j<c;j++)
            scanf("%d",&a[i][j]);

    for(i=0;i<r;i++){
        sum=0;
        for(j=0;j<c;j++) sum+=a[i][j];
        printf("Sum of row %d = %d\n",i,sum);
    }

    for(j=0;j<c;j++){
        sum=0;
        for(i=0;i<r;i++) sum+=a[i][j];
        printf("Sum of column %d = %d\n",j,sum);
    }
}
