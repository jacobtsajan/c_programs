#include <stdio.h>

void main()
{
    int setU[10], setA[10], setB[10], flag, j, unionAB[10], intersectionAB[10], diffAB[10], diffBA[10];
    int u[10], a[10], b[10];
    int i, sizeU, sizeA, sizeB, choice;

    printf("Enter the size of the Universal Set (max 10): ");
    scanf("%d", &sizeU);
    if (sizeU < 1 || sizeU > 10)
    {
        printf("Invalid size for the Universal Set. Program will exit.\n");
        return;
    }

    printf("Enter the elements of the Universal Set (no duplicates):\n");
    for (i = 0; i < sizeU; ++i)
        scanf("%d", &u[i]);

    printf("Enter the size of Set A (max 10): ");
    scanf("%d", &sizeA);
    if (sizeA < 0 || sizeA > 10)
    {
        printf("Invalid size for Set A. Program will exit.\n");
        return;
    }

    printf("Enter the elements of Set A:\n");
    for (i = 0; i < sizeA; ++i)
        scanf("%d", &a[i]);

    printf("Enter the size of Set B (max 10): ");
    scanf("%d", &sizeB);
    if (sizeB < 0 || sizeB > 10)
    {
        printf("Invalid size for Set B. Program will exit.\n");
        return;
    }

    printf("Enter the elements of Set B:\n");
    for (i = 0; i < sizeB; ++i)
        scanf("%d", &b[i]);

    // Generate bitstrings for A and B
    for (i = 0; i < sizeU; ++i)
    {
        flag = 0;
        for (j = 0; j < sizeA; ++j)
        {
            if (u[i] == a[j])
            {
                flag = 1;
                break;
            }
        }
        setA[i] = flag;

        flag = 0;
        for (j = 0; j < sizeB; ++j)
        {
            if (u[i] == b[j])
            {
                flag = 1;
                break;
            }
        }
        setB[i] = flag;
    }

    do
    {
        printf("\nMenu:");
        printf("\n1. Display Universal Set");
        printf("\n2. Display Set A and its Bitstring");
        printf("\n3. Display Set B and its Bitstring");
        printf("\n4. Union of A and B");
        printf("\n5. Intersection of A and B");
        printf("\n6. Difference A-B");
        printf("\n7. Difference B-A");
        printf("\n8. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Universal Set: ");
            for (i = 0; i < sizeU; ++i)
                printf("%d ", u[i]);
            printf("\n");
            break;

        case 2:
            printf("Set A: ");
            for (i = 0; i < sizeA; ++i)
                printf("%d ", a[i]);
            printf("\nBitstring for Set A: ");
            for (i = 0; i < sizeU; ++i)
                printf("%d ", setA[i]);
            printf("\n");
            break;

        case 3:
            printf("Set B: ");
            for (i = 0; i < sizeB; ++i)
                printf("%d ", b[i]);
            printf("\nBitstring for Set B: ");
            for (i = 0; i < sizeU; ++i)
                printf("%d ", setB[i]);
            printf("\n");
            break;

        case 4:
            printf("Union of A and B: ");
            for (i = 0; i < sizeU; ++i)
            {
                unionAB[i] = setA[i] | setB[i];
                if (unionAB[i])
                    printf("%d ", u[i]);
            }
            printf("\n");
            break;

        case 5:
            printf("Intersection of A and B: ");
            for (i = 0; i < sizeU; ++i)
            {
                intersectionAB[i] = setA[i] & setB[i];
                if (intersectionAB[i])
                    printf("%d ", u[i]);
            }
            printf("\n");
            break;

        case 6:
            printf("Difference A-B: ");
            for (i = 0; i < sizeU; ++i)
            {
                diffAB[i] = (setA[i] == 1 && setB[i] == 0) ? 1 : 0;
                if (diffAB[i])
                    printf("%d ", u[i]);
            }
            printf("\n");
            break;

        case 7:
            printf("Difference B-A: ");
            for (i = 0; i < sizeU; ++i)
            {
                diffBA[i] = (setA[i] == 0 && setB[i] == 1) ? 1 : 0;
                if (diffBA[i])
                    printf("%d ", u[i]);
            }
            printf("\n");
            break;

        case 8:
            printf("Exiting the program.\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 8);
}
