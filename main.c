#include <stdio.h>
#include <windows.h>
#include <string.h>

#define BAR_CHAR '|'
#define BAR_WIDTH 30

typedef struct {
    char name[MAX_PATH + 1];
    DWORD size;
    int isDirectory;
} FileInfo;

FileInfo *processFiles(int *outCount) {
    int totalFiles = 10;
    int count = 0;
    FileInfo *files = malloc(sizeof(FileInfo) * totalFiles);
    if (!files) {
        printf("Erro ao alocar memoria\n");
        return NULL;
    }
    WIN32_FIND_DATA findData;
    const HANDLE hFind = FindFirstFile("*.*", &findData);

    if (hFind == INVALID_HANDLE_VALUE) {
        printf("Nenhum arquivo encontrado ou erro ao abrir o diretório.\n");
        free(files);
        return NULL;
    }

    do {
        // Ignorar . e ..
        if (strcmp(findData.cFileName, ".") == 0 || strcmp(findData.cFileName, "..") == 0)
            continue;

        // Realloc se necessário
        if (count >= totalFiles) {
            totalFiles *= 2;
            files = realloc(files, sizeof(FileInfo) * totalFiles);
            if (!files) {
                printf("Erro ao realloc\n");
                FindClose(hFind);
                return NULL;
            }
        }
        //preencher a struct
        strcpy(files[count].name, findData.cFileName);
        files[count].isDirectory = (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 1 : 0;
        files[count].size = findData.nFileSizeLow;
        count++;
    } while (FindNextFile(hFind, &findData));
    FindClose(hFind);

    *outCount = count;
    return files;
}

void printProgressBar(double current, double total, const char *filename) {
    double progress = (double) (current + 1) / total;
    int barsFilled = (int) (progress * BAR_WIDTH);
    putchar('\r');
    putchar('[');
    for (int i = 0; i < barsFilled; i++)putchar(BAR_CHAR);
    for (int i = barsFilled; i < BAR_WIDTH; i++)putchar(' ');
    printf("] %5.1f%% Arquivo: %s", progress * 100, filename);
    fflush(stdout);
}

int main(void) {
    int TotalFiles = 0;
    FileInfo *files = processFiles(&TotalFiles);

    if (!files) {
        return -1;
    }
    for (int i = 0; i < TotalFiles; i++) {
        printProgressBar(i, TotalFiles, files[i].name);
        Sleep(150);
    }
    printf("\nProcessamento concluido! %d arquivos encontrados.\n", TotalFiles);
    free(files);
    return 0;
}
