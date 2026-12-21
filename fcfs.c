
#include <stdio.h>

int main()
{
    int n, i, j;
    int at[20], bt[20];
    int st[20], ct[20];
    int tat[20], wt[20], rt[20];
    int temp;

    float avgWT = 0, avgTAT = 0;

    // Step 1: Read number of processes
    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Step 2: Read Arrival Time and Burst Time
    for(i = 0; i < n; i++)
    {
        printf("Enter AT and BT for P%d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
    }

    // Step 3: Sort processes by Arrival Time
    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(at[i] > at[j])
            {
                temp = at[i];
                at[i] = at[j];
                at[j] = temp;

                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;
            }
        }
    }

    // Step 4: Calculate scheduling times
    for(i = 0; i < n; i++)
    {
        if(i == 0)
        {
            st[i] = at[i];
        }
        else
        {
            if(ct[i - 1] < at[i])
                st[i] = at[i];
            else
                st[i] = ct[i - 1];
        }

        ct[i] = st[i] + bt[i];

        tat[i] = ct[i] - at[i];

        wt[i] = tat[i] - bt[i];

        rt[i] = st[i] - at[i];

        avgWT += wt[i];
        avgTAT += tat[i];
    }

    // Step 5: Display results
    printf("\nP\tAT\tBT\tST\tCT\tTAT\tWT\tRT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        i + 1, at[i], bt[i], st[i], ct[i],
        tat[i], wt[i], rt[i]);
    }

    // Step 6: Calculate averages
    avgWT = avgWT / n;
    avgTAT = avgTAT / n;

    printf("\nAverage Waiting Time = %.2f", avgWT);
    printf("\nAverage Turnaround Time = %.2f", avgTAT);

    return 0;
}

