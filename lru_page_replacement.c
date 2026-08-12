#include <stdio.h>

#define MAX_PAGES 100
#define MAX_FRAMES 20

void displayFrames(int frames[], int frameCount)
{
    printf("Frames: ");

    for (int i = 0; i < frameCount; i++)
    {
        if (frames[i] == -1)
            printf("- ");
        else
            printf("%d ", frames[i]);
    }

    printf("\n");
}

int findPage(int frames[], int frameCount, int page)
{
    for (int i = 0; i < frameCount; i++)
    {
        if (frames[i] == page)
            return i;
    }

    return -1;
}

int findLRU(int recent[], int frameCount)
{
    int lruIndex = 0;

    for (int i = 1; i < frameCount; i++)
    {
        if (recent[i] < recent[lruIndex])
            lruIndex = i;
    }

    return lruIndex;
}

int main()
{
    int pages[MAX_PAGES];
    int frames[MAX_FRAMES];
    int recent[MAX_FRAMES];

    int n;
    int frameCount;

    int pageFaults = 0;
    int pageHits = 0;

    printf("Enter number of page references: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX_PAGES)
    {
        printf("Invalid number of page references.\n");
        return 1;
    }

    printf("Enter page reference string:\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &frameCount);

    if (frameCount <= 0 || frameCount > MAX_FRAMES)
    {
        printf("Invalid number of frames.\n");
        return 1;
    }

    for (int i = 0; i < frameCount; i++)
    {
        frames[i] = -1;
        recent[i] = -1;
    }

    printf("\n========== LRU PAGE REPLACEMENT ==========\n");

    for (int i = 0; i < n; i++)
    {
        int page = pages[i];

        printf("\nReference %d: %d\n", i + 1, page);

        int index = findPage(frames, frameCount, page);

        if (index != -1)
        {
            /* Page Hit */

            pageHits++;

            recent[index] = i;

            printf("Page Hit\n");
        }
        else
        {
            /* Page Fault */

            pageFaults++;

            printf("Page Fault\n");

            int emptyIndex = -1;

            for (int j = 0; j < frameCount; j++)
            {
                if (frames[j] == -1)
                {
                    emptyIndex = j;
                    break;
                }
            }

            if (emptyIndex != -1)
            {
                frames[emptyIndex] = page;
                recent[emptyIndex] = i;
            }
            else
            {
                int lruIndex = findLRU(recent, frameCount);

                printf("Replacing page %d\n",
                       frames[lruIndex]);

                frames[lruIndex] = page;
                recent[lruIndex] = i;
            }
        }

        displayFrames(frames, frameCount);
    }

    double faultRatio = (double)pageFaults / n;

    printf("\n========== RESULTS ==========\n");

    printf("Total References : %d\n", n);
    printf("Page Hits        : %d\n", pageHits);
    printf("Page Faults      : %d\n", pageFaults);
    printf("Page Fault Ratio : %.2f\n", faultRatio);

    return 0;
}
