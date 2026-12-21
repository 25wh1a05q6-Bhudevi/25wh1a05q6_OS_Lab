
#include <stdio.h>

int main()
{
    int n, i, time = 0, completed = 0;
    int at[20], bt[20], done[20] = {0};
    int st[20], ct[20], tat[20], wt[20], rt[20];
    int idx;

    float avgWT = 0, avgTAT = 0;

    // Step 1: Read number of processes
    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Step 2: Read AT and BT
    for(i = 0; i < n; i++)
    {
        printf("Enter AT and BT for P%d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
    }

    // Step 3: Execute processes using SJF
    while(completed < n)
    {
        idx = -1;

        // Find the available process with smallest BT
        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && done[i] == 0)
            {
                if(idx == -1 || bt[i] < bt[idx])
                {
                    idx = i;
                }
            }
        }

        // If no process is available
        if(idx == -1)
        {
            time++;
        }
        else
        {
            // Calculate scheduling times
            st[idx] = time;

            time = time + bt[idx];

            ct[idx] = time;

            tat[idx] = ct[idx] - at[idx];

            wt[idx] = tat[idx] - bt[idx];

            rt[idx] = st[idx] - at[idx];

            // Mark process as completed
            done[idx] = 1;
            completed++;

            avgWT += wt[idx];
            avgTAT += tat[idx];
        }
    }

    // Step 4: Display results
    printf("\nP\tAT\tBT\tST\tCT\tTAT\tWT\tRT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        i + 1, at[i], bt[i], st[i], ct[i],
        tat[i], wt[i], rt[i]);
    }

    // Step 5: Calculate averages
    avgWT = avgWT / n;
    avgTAT = avgTAT / n;

    printf("\nAverage Waiting Time = %.2f", avgWT);
    printf("\nAverage Turnaround Time = %.2f", avgTAT);

    return 0;
}

