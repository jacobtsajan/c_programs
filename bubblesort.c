#include <stdio.h>
/*void bubbleSort(int arr[], int n) {
    int i,j,temp;

    for (i=0;i<n-1;i++) {
        for(j=0;j<n-1;j++)
        if (arr[j] > arr[j+1]) {
            temp = arr[j];
            arr[j] = arr[j+1];
            arr[j+1] = temp;

        }
    }
}*/

int main() {
    int n;
    int arr[n];
    printf("Enter size :");
    scanf("%d", &n);
    for (int i=0;i<n;i++)
{
    printf("Elements%d\t",i+1);
    scanf("%d",&arr[i]);
}    


//bubbleSort(arr,n);

printf("Sorted array : \n");
for (int i=0;i<n;i++) {
    printf("\t%d", arr[i]);
}
return 0;
}

