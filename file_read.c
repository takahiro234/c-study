#include <stdio.h>
#include <string.h>
#include "mesh.h"

int file_read(Mesh *mesh) {
    FILE *fp;
    char fname[4096];
    char line[1024];

    int nPoints;
    int nCells;
    int nFaces;
    int nInternalFaces;
    int found = 0;

    printf("ファイルパスを入力してください\n");

    if (scanf("%4095s", fname) != 1)
    {
        return -1;
    }

    fp = fopen(fname, "r");

    if (fp == NULL)
    {
        perror("fopen");
        return -1;
    }

    // ヘッダー情報の取得
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        char *p = strstr(line, "nPoints:");

        if (p != NULL)
        {
            if (sscanf(p,
                "nPoints: %d nCells: %d nFaces: %d nInternalFaces: %d",
                &nPoints,
                &nCells,
                &nFaces,
                &nInternalFaces) == 4)
            {
                found = 1;
                break;
            }
        }
    }

    fclose(fp);

    if (!found)
    {
        printf("ヘッダー情報を取得できませんでした\n");
        return -1;
    }

        mesh->nPoints = nPoints;
    mesh->nCells = nCells;
    mesh->nFaces = nFaces;
    mesh->nInternalFaces = nInternalFaces;

    return 0;
}