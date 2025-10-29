#include <stdio.h>

int main() {
    int i, sum = 0, gt[100], qt, n, bt[20], tt[20], wt[20], bt_cp[20], p[20];
    int temp, count = 0, l = 0, k = 1, time[100] = {0};
    float wt_avg = 0, tt_avg = 0;

    printf("Enter the number of processes (max 20): ");
    scanf("%d", &n);

    printf("Enter the burst time of each process:\n");
    for (int j = 0; j < n; j++) {
        p[j] = j + 1;
        printf("P%d: ", j + 1);
        scanf("%d", &bt[j]);
        bt_cp[j] = bt[j];
    }

    printf("\nEnter the time slice (quantum): ");
    scanf("%d", &qt);

    while (count != n) {
        count = 0; 

        for (i = 0; i < n; i++) {
            if (bt_cp[i] == 0) {
                count++;
                continue;
            }

            if (bt_cp[i] > qt) {
                bt_cp[i] -= qt;
                temp = qt;
            } else {
                temp = bt_cp[i];
                bt_cp[i] = 0;
            }

            sum += temp;
            if (bt_cp[i] == 0) {
                tt[i] = sum;
            }

            gt[l++] = p[i];         
            time[k] = time[k - 1] + temp; 
            k++;
        }
    }


    for (i = 0; i < n; i++) {
        wt[i] = tt[i] - bt[i];
        wt_avg += wt[i];
        tt_avg += tt[i];
    }

    wt_avg /= n;
    tt_avg /= n;

   
    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\n", p[i], bt[i], wt[i], tt[i]);
    }

    printf("\nAverage Waiting Time: %.2f ms\n", wt_avg);
    printf("Average Turnaround Time: %.2f ms\n", tt_avg);

    
    printf("\n\t\t\tGANTT CHART\n");
    printf("--------------------------------------------------------------------------------\n");
    for (i = 0; i < l; i++) {
        printf("|  P%d  ", gt[i]);
    }
    printf("|\n");
    printf("--------------------------------------------------------------------------------\n");
    for (i = 0; i < k; i++) {
        printf("%-6d", time[i]);
    }
    printf("\n--------------------------------------------------------------------------------\n");

    return 0;
}

