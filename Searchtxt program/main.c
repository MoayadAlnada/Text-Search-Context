#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>

void searchInFiles(const char* folderPath, const char* wordFile, const char* resultFile) {
    DIR* directory = opendir(folderPath);
    if (directory == NULL) {
        printf("Failed to open directory: %s\n", folderPath);
        return;
    }

    FILE* result = fopen(resultFile, "a");
    if (result == NULL) {
        printf("Failed to open results.txt\n");
        closedir(directory);
        return;
    }

    FILE* word = fopen(wordFile, "r");
    if (word == NULL) {
        printf("Failed to open word.txt\n");
        closedir(directory);
        fclose(result);
        return;
    }

    char searchWord[100];
    if (fgets(searchWord, sizeof(searchWord), word) == NULL) {
        printf("Failed to read search word from word.txt\n");
        closedir(directory);
        fclose(result);
        fclose(word);
        return;
    }

    // Remove newline character from search word
    searchWord[strcspn(searchWord, "\n")] = '\0';

    struct dirent* entry;
    int fileCount = 0;
    int filesSearched = 0;
    time_t startTime = time(NULL);

    while ((entry = readdir(directory)) != NULL) {
        char filePath[1000];
        sprintf(filePath, "%s/%s", folderPath, entry->d_name);

        struct stat fileStat;
        if (stat(filePath, &fileStat) == -1) {
            printf("Failed to get file information: %s\n", filePath);
            continue;
        }

        // Check if the entry is a regular file using S_ISREG
        if (S_ISREG(fileStat.st_mode)) {
            fileCount++;
            FILE* file = fopen(filePath, "r");
            if (file == NULL) {
                printf("Failed to open file: %s\n", filePath);
                continue;
            }

            char line[1000];
            int lineNumber = 1;
            while (fgets(line, sizeof(line), file) != NULL) {
                if (strstr(line, searchWord) != NULL) {
                    fprintf(result, "%s", line);
                    fgets(line, sizeof(line), file);
                    fprintf(result, "%s", line);
                    fgets(line, sizeof(line), file);
                    fprintf(result, "%s", line);
                    fprintf(result, "\n");  // Add a line break between results
                }
                lineNumber++;
            }

            fclose(file);
            filesSearched++;

            time_t currentTime = time(NULL);
            double timeSpent = difftime(currentTime, startTime);
            double timePerFile = timeSpent / filesSearched;
            double estimatedTimeRemaining = timePerFile * (fileCount - filesSearched);

            printf("\rFiles Searched: %d / %d", filesSearched, fileCount);
            printf(" - Time Spent: %.2lf seconds", timeSpent);
            printf(" - Estimated Time Remaining: %.2lf seconds", estimatedTimeRemaining);
            fflush(stdout);
        }
    }

    closedir(directory);
    fclose(result);
    fclose(word);

    printf("\nSearch complete. Results have been saved to %s\n", resultFile);
}

int main() {
    const char* folderPath = "textfiles";
    const char* wordFile = "word.txt";
    const char* resultFile = "results.txt";

    searchInFiles(folderPath, wordFile, resultFile);

    return 0;
}

